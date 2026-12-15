// VISE 0.5.0 handle ABI. Only touch the player's current vehicle once per entry.
static vise_handle_t carToken;
static int carTick;
static uint64_t carLo,carHi;
static uint32_t sinceEntry,nextSample;
static int checked;
static int query(uint64_t hash,int count,uint64_t lo,uint64_t hi,int flag,uint64_t *out,int n){
    vise_native_ctx_v1 c={0};c.size=sizeof c;c.arg_count=count;
    c.args[0]=lo;c.args[1]=hi;c.args[2]=flag;
    if(saved.invoke_native(saved.ctx,hash,&c)!=VISE_OK||c.return_count<n)return 0;
    memcpy(out,c.returns,n*sizeof(uint64_t));return 1;
}
static void VISE_CALL check_car(void *unused,double dt){
    uint64_t timer,ped[2],veh[2],on;
    if(!query(0x582C0998B0981713ULL,0,0,0,0,&timer,1))return;
    uint32_t now=(uint32_t)timer;
    if(nextSample && (int32_t)(now-nextSample)<0 && nextSample-now<=150)return;
    nextSample=now+125;
    if(!query(0x6471F11FF69D8A77ULL,0,0,0,0,ped,2)||!(ped[0]|ped[1]))return;
    if(!query(0xE5D157829F6B52FEULL,3,ped[0],ped[1],0,veh,2))return;
    if(veh[0]!=carLo||veh[1]!=carHi||now<sinceEntry){
        carLo=veh[0];carHi=veh[1];sinceEntry=now;checked=0;
    }
    if(!(carLo|carHi)||checked)return;
    if(!query(0x2D6C7D8A73506B74ULL,2,carLo,carHi,0,&on,1))return;
    if((unsigned char)on){checked=1;return;}
    if(now-sinceEntry<1200)return;
    checked=1;
    int ok=query(0x31B01D2DA84EFE7BULL,3,carLo,carHi,1,&on,1)&&(unsigned char)on;
    if(saved.log)saved.log(saved.ctx,VISE_LOG_INFO,ok?VIEW("QQ radio: car powered on"):VIEW("QQ radio: car power unavailable"));
}
