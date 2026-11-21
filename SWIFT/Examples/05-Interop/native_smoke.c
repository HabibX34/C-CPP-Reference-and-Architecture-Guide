//! SWIFT SYSTEMS REFERENCE | REAL C17 CONSUMER OF THE C++ IMPLEMENTATION
#include "guide.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
static int check(int condition, const char* message) {
    if(!condition){fprintf(stderr,"C ABI: %s\n",message);return 0;}return 1;
}
int main(void) {
    guide_api_v1 api={0};guide_error error={0};guide_bytes bytes={0};
    if(!check(guide_get_api(1,sizeof(api),&api)==0&&api.abi_version==1,"version"))return 1;
    if(!check(guide_get_api(2,sizeof(api),&api)!=0,"unknown version"))return 1;
    if(!check(guide_get_api(1,1,&api)!=0,"short output"))return 1;
    guide_engine* engine=guide_engine_create(&error);
    if(!check(engine!=NULL,"create"))return 1;
    double values[3]={1,2,3},output=0;
    if(!check(guide_engine_sum(engine,values,3,&output,&error)==0&&output==6,"sum"))return 1;
    values[0]=NAN;
    if(!check(guide_engine_sum(engine,values,3,&output,&error)!=0&&error.message[0],"nonfinite rejection"))return 1;
    if(!check(guide_copy_label(engine,&bytes,&error)==0&&bytes.count==18,"owned bytes"))return 1;
    if(!check(memcmp(bytes.data,"native-owned bytes",18)==0,"owned content"))return 1;
    guide_bytes_release(&bytes);guide_bytes_release(&bytes);
    if(!check(bytes.data==NULL&&bytes.count==0,"release reset"))return 1;
    guide_engine_retain(engine);guide_engine_release(engine);guide_engine_release(engine);
    puts("C17 ABI version ownership and error contracts passed");return 0;
}
