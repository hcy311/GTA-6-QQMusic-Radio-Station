// VISE script thread only. Keep the normal subtitle area clear even for unvoiced text.
static vise_handle_t tickToken;
static volatile LONG64 checkedAt,blockedUntil;
static LONG64 retryAfter;
static int tickActive;
static int speech(uint64_t hash){
 vise_native_ctx_v1 ctx={0};ctx.size=sizeof(ctx);ctx.arg_count=1;ctx.args[0]=0;
 if(saved.invoke_native(saved.ctx,hash,&ctx)!=VISE_OK||ctx.return_count<1)return -1;
 return !!(uint8_t)ctx.returns[0];
}
static void VISE_CALL tick(void *arg,double dt){
 LONG64 now=GetTickCount64();
 if(!lyricMode||now<retryAfter)return;
 int talking=speech(0x0FE6A1905D353621ULL);
 int scripted=speech(0x6BB86CE0A5ECA795ULL);
 if(talking==1||scripted==1){
    if(now>=blockedUntil){
        if(saved.log)saved.log(saved.ctx,VISE_LOG_INFO,scripted==1?VIEW("QQ lyrics: scripted dialogue"):VIEW("QQ lyrics: speech signal"));
    }
    InterlockedExchange64(&blockedUntil,now+1250);
 }
 if(talking<0&&scripted<0){
    if(!retryAfter&&saved.log)saved.log(saved.ctx,VISE_LOG_WARN,VIEW("QQ lyrics: speech state unavailable, using upper position"));
    retryAfter=now+3000;InterlockedExchange64(&checkedAt,0);return;
 }
 InterlockedExchange64(&checkedAt,now);
}
// Keep singing throughout speech, away from the subtitle area.
static int dialogue_layout(void){
 LONG64 now=GetTickCount64(),t=InterlockedCompareExchange64(&checkedAt,0,0);
 if(now<InterlockedCompareExchange64(&blockedUntil,0,0))return 2;
 return (!t||now-t>300)?2:0;
}
