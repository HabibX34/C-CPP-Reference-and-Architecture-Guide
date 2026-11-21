#!/usr/bin/env python3
"""Compile and exercise native contracts; report Swift/Apple availability honestly."""
from pathlib import Path
import argparse, base64, hashlib, json, os, platform, shutil, socket, struct, subprocess, tempfile, time
ROOT=Path(__file__).resolve().parents[1]
RESULTS=[]
def run(label, command, cwd=None):
    result=subprocess.run(command,cwd=cwd,check=True,text=True,capture_output=True,timeout=90)
    RESULTS.append({'check':label,'status':'passed','output':result.stdout.strip()})
    return result

def recv_until(s, marker):
    data=b''
    while marker not in data:
        part=s.recv(4096)
        if not part:raise AssertionError('early EOF')
        data+=part
        assert len(data)<2_100_000
    return data

def ws_send(s, opcode, data=b'', final=True, masked=True):
    first=(0x80 if final else 0)|opcode
    length=len(data); flag=0x80 if masked else 0
    if length<126:header=bytes([first,flag|length])
    elif length<=65535:header=bytes([first,flag|126])+struct.pack('!H',length)
    else:header=bytes([first,flag|127])+struct.pack('!Q',length)
    key=b'\x01\x02\x03\x04'
    s.sendall(header+(key+bytes(c^key[i%4] for i,c in enumerate(data)) if masked else data))
def exact(s,n):
    data=b''
    while len(data)<n:
        block=s.recv(n-len(data))
        if not block:raise AssertionError('frame EOF')
        data+=block
    return data
def ws_receive(s):
    first,second=exact(s,2);assert not second&128
    count=second&127
    if count==126:count=struct.unpack('!H',exact(s,2))[0]
    elif count==127:count=struct.unpack('!Q',exact(s,8))[0]
    return first&15,exact(s,count)
def connect(port):
    s=socket.create_connection(('127.0.0.1',port),timeout=3);s.settimeout(3);return s

def server_contract(binary):
    p=subprocess.Popen([str(binary)],stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True)
    try:
        ready=json.loads(p.stdout.readline());port=ready['port'];token=ready['token']
        def request(extra=b'', auth=True, path=b'/health'):
            with connect(port) as s:
                body=b'GET '+path+b' HTTP/1.1\r\nHost: 127.0.0.1:'+str(port).encode()+b'\r\n'
                if auth:body+=b'Authorization: Bearer '+token.encode()+b'\r\n'
                payload=body+extra+b'\r\n'
                # Exercise fragmentation independent of recv boundaries.
                for i in range(0,len(payload),3):s.sendall(payload[i:i+3])
                return recv_until(s,b'\r\n\r\n')
        assert request(auth=False).startswith(b'HTTP/1.1 401')
        assert request().startswith(b'HTTP/1.1 200')
        assert request(b'Content-Length: 0\r\nContent-Length: 0\r\n').startswith(b'HTTP/1.1 400')
        assert request(b'Transfer-Encoding: chunked\r\n').startswith(b'HTTP/1.1 400')
        assert request(b'Origin: https://untrusted.invalid\r\n').startswith(b'HTTP/1.1 403')
        key='dGhlIHNhbXBsZSBub25jZQ=='
        def websocket():
            s=connect(port)
            s.sendall((f'GET /ws HTTP/1.1\r\nHost: 127.0.0.1:{port}\r\nAuthorization: Bearer {token}\r\n'
                       f'Upgrade: websocket\r\nConnection: keep-alive, Upgrade\r\nSec-WebSocket-Version: 13\r\nSec-WebSocket-Key: {key}\r\n\r\n').encode())
            response=recv_until(s,b'\r\n\r\n')
            expected=base64.b64encode(hashlib.sha1((key+'258EAFA5-E914-47DA-95CA-C5AB0DC85B11').encode()).digest())
            assert response.startswith(b'HTTP/1.1 101') and expected in response
            return s
        with websocket() as s:
            ws_send(s,9,b'ping');assert ws_receive(s)==(10,b'ping')
            text='هلا🙂'.encode();ws_send(s,1,text[:3],False);ws_send(s,9,b'mid');assert ws_receive(s)==(10,b'mid')
            ws_send(s,0,text[3:],True);assert ws_receive(s)==(1,text)
            for count in [0,125,126,65535,65536]:
                value=bytes(i%251 for i in range(count));ws_send(s,2,value);assert ws_receive(s)==(2,value)
            ws_send(s,8,struct.pack('!H',1000));assert ws_receive(s)==(8,struct.pack('!H',1000))
        with websocket() as s:
            ws_send(s,2,b'bad',masked=False);assert s.recv(1)==b''
        with websocket() as s:
            ws_send(s,1,b'\xff');assert s.recv(1)==b''
        with websocket() as s:
            s.sendall(b'\x82\xff'+struct.pack('!Q',2**32));assert s.recv(1)==b''
        RESULTS.append({'check':'loopback HTTP/WebSocket wire contracts','status':'passed',
                        'cases':['auth','fragmented headers','duplicate length','transfer encoding','origin','RFC handshake','ping',
                                 'fragmented UTF8','control interleave','canonical lengths','binary echo','close','mask rejection','invalid UTF8','oversize']})
    finally:
        p.terminate()
        try:p.wait(timeout=5)
        except subprocess.TimeoutExpired:p.kill();p.wait();raise
        assert p.returncode==0,(p.returncode,p.stderr.read())

def main():
    parser=argparse.ArgumentParser();parser.add_argument('--sanitizer',choices=['address']);args=parser.parse_args()
    compiler=shutil.which('c++');c=shutil.which('cc')
    if not compiler or not c:raise SystemExit('C17/C++20 compilers required')
    with tempfile.TemporaryDirectory(prefix='swift-native-check-') as directory:
        build=Path(directory);native=ROOT/'Examples/04-Native';ffi=ROOT/'Examples/05-Interop'
        sanitizer=['-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer'] if args.sanitizer else []
        flags=['-std=c++20','-O2','-Wall','-Wextra','-Wpedantic','-pthread',*sanitizer]
        run('server C++20 compile',[compiler,*flags,str(native/'server.cpp'),'-o',str(build/'server')])
        server_contract(build/'server')
        run('ring C++20 compile',[compiler,*flags,str(native/'ring.cpp'),'-o',str(build/'ring')]);run('ring ordering',[str(build/'ring')])
        run('IPC C17 compile',[c,*sanitizer,'-std=c17','-D_POSIX_C_SOURCE=200809L','-Wall','-Wextra','-Wpedantic',str(native/'ipc.c'),'-o',str(build/'ipc')]);run('IPC lifecycle',[str(build/'ipc')])
        include=ffi/'NativePackage/Native/include';impl=ffi/'NativePackage/Native/guide.cpp'
        run('public header C17 consumer',[c,*sanitizer,'-std=c17','-Wall','-Wextra','-Wpedantic','-I',str(include),'-c',str(ffi/'native_smoke.c'),'-o',str(build/'smoke.o')])
        run('C ABI C++20 link',[compiler,*flags,'-I',str(include),str(impl),str(build/'smoke.o'),'-o',str(build/'smoke')]);run('C ABI ownership/errors',[str(build/'smoke')])
        run('worker C++20 compile',[compiler,*flags,'-I',str(include),str(impl),str(ffi/'worker_smoke.cpp'),'-o',str(build/'worker')]);run('worker quiescence',[str(build/'worker')])
        cpp=ffi/'CppPackage/Native'
        run('C++ interop header compile',[compiler,*flags,'-I',str(cpp/'include'),'-c',str(cpp/'Samples.cpp'),'-o',str(build/'samples.o')])
    swift=shutil.which('swiftc')
    RESULTS.append({'check':'Swift/Apple execution','status':'not_run' if not swift else 'available_requires_platform_script',
                    'reason':'Swift compiler and Apple SDK are not installed in this Linux execution host' if not swift else 'Use CI/validate_apple.sh'})
    report={'schema':1,'host':{'os':platform.system(),'architecture':platform.machine(),
             'cxx':subprocess.check_output([compiler,'--version'],text=True).splitlines()[0]},
            'sanitizer':args.sanitizer,
            'leak_detection':'disabled_host_ptrace' if 'detect_leaks=0' in os.environ.get('ASAN_OPTIONS','') else 'default',
            'checks':RESULTS,'native_failures':0}
    target=ROOT/('Validation_Report_ASan.json' if args.sanitizer else 'Validation_Report.json');target.write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2))
if __name__=='__main__':main()
