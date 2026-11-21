//! SWIFT SYSTEMS REFERENCE | POSIX IPC OWNERSHIP FIXTURE
//! cc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra ipc.c -o ipc
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>

static int transfer(int fd, void* buffer, size_t count, int writing) {
    size_t offset=0;
    while(offset<count) {
        ssize_t n=writing?write(fd,(char*)buffer+offset,count-offset):read(fd,(char*)buffer+offset,count-offset);
        if(n>0)offset+=(size_t)n;
        else if(n<0&&errno==EINTR)continue;
        else return -1;
    }
    return 0;
}
int main(void) {
    int sockets[2]={-1,-1}, fifoReader=-1, fifoWriter=-1, shared=-1, status=1;
    void* mapping=MAP_FAILED; char directory[]="/tmp/swift-ipc-XXXXXX";
    char fifo[256]={0}, name[64]={0}; int directoryOwned=0, fifoOwned=0, sharedOwned=0;
    char output[3]={0}; char message[2]={'O','K'};
    if(socketpair(AF_UNIX,SOCK_STREAM,0,sockets)!=0)goto cleanup;
    if(transfer(sockets[0],message,2,1)!=0||transfer(sockets[1],output,2,0)!=0)goto cleanup;
    if(memcmp(output,message,2)!=0)goto cleanup;
    if(!mkdtemp(directory))goto cleanup;
    directoryOwned=1;
    if(snprintf(fifo,sizeof(fifo),"%s/events",directory)<0)goto cleanup;
    if(mkfifo(fifo,0600)!=0)goto cleanup;
    fifoOwned=1;
    fifoReader=open(fifo,O_RDONLY|O_NONBLOCK);
    if(fifoReader<0)goto cleanup;
    fifoWriter=open(fifo,O_WRONLY|O_NONBLOCK);
    if(fifoWriter<0)goto cleanup;
    if(transfer(fifoWriter,message,2,1)!=0||transfer(fifoReader,output,2,0)!=0)goto cleanup;
    if(memcmp(output,message,2)!=0)goto cleanup;
    if(snprintf(name,sizeof(name),"/swift-reference-%ld",(long)getpid())<0)goto cleanup;
    shared=shm_open(name,O_CREAT|O_EXCL|O_RDWR,0600);
    if(shared<0)goto cleanup;
    sharedOwned=1;
    if(ftruncate(shared,4096)!=0)goto cleanup;
    mapping=mmap(NULL,4096,PROT_READ|PROT_WRITE,MAP_SHARED,shared,0);
    if(mapping==MAP_FAILED)goto cleanup;
    // Wire header: magic bytes, version, then a fixed big-endian payload count.
    memcpy(mapping,"SREF\x01\x00\x00\x00\x02OK",11);
    if(memcmp(mapping,"SREF",4)!=0)goto cleanup;
    status=0;puts("socketpair FIFO and shared-memory ownership passed");
cleanup:
    if(status)perror("IPC fixture");
    if(mapping!=MAP_FAILED)munmap(mapping,4096);
    if(shared>=0)close(shared);
    if(sharedOwned)shm_unlink(name);
    if(fifoWriter>=0)close(fifoWriter);
    if(fifoReader>=0)close(fifoReader);
    if(fifoOwned)unlink(fifo);
    if(directoryOwned)rmdir(directory);
    for(int i=0;i<2;++i)if(sockets[i]>=0)close(sockets[i]);
    return status;
}
