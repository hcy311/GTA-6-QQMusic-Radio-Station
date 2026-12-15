#include "radio3.c"
#include <assert.h>
static int calls,on,car;
static uint32_t ms;
static vise_status_t mock(void*ignored,uint64_t hash,vise_native_ctx_v1*c){
 c->return_count=1;
 switch(hash){
 case 0x582C0998B0981713ULL:c->returns[0]=ms;break;
 case 0x6471F11FF69D8A77ULL:c->return_count=2;c->returns[1]=12;break;
 case 0xE5D157829F6B52FEULL:assert(c->args[1]==12&&c->arg_count==3);c->return_count=2;c->returns[1]=car;break;
 case 0x2D6C7D8A73506B74ULL:assert(car&&c->args[1]==car);c->returns[0]=on;break;
 case 0x31B01D2DA84EFE7BULL:assert(car&&!on&&c->args[1]==car&&c->args[2]==1);calls++;c->returns[0]=1;break;
 default:abort();
 }
 return VISE_OK;
}
static void run(int ticks){while(ticks--){ms+=125;check_car(NULL,0);}}
int main(){
 saved.invoke_native=mock;run(20);assert(calls==0);
 car=1;run(10);assert(!calls);run(1);assert(calls==1);
 on=1;run(4);on=0;run(20);assert(calls==1);
 car=2;on=1;run(15);on=0;run(14);assert(calls==1);
 car=0;run(4);car=2;run(16);assert(calls==2);
 puts("PASS: on foot, delay, on once, manual off, change vehicles, re-entry");
}
