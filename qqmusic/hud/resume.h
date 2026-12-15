// Windows.Media.Control IGlobalSystemMediaTransportControlsSession slots 9,10.
// Use Play, never Toggle or Seek. A stale timeline handle is not used for control.
static int resume_if_paused(Obj target){
    Obj pb=NULL,op=NULL;
    int state=0;
    int ok=target&&SUCCEEDED(CALL(target,9,&pb))&&pb&&SUCCEEDED(CALL(pb,7,&state));
    drop(pb);
    if(!ok||state!=5)return 0;
    HRESULT hr=CALL(target,10,&op);
    int sent=SUCCEEDED(hr)&&op;drop(op);
    return sent?1:-1;
}
static void check_transfer(Caption *c){
    DWORD pid=0;
    if(hand.due)GetWindowThreadProcessId(GetForegroundWindow(),&pid);
    if(!transfer_step(GetTickCount64(),c->paused,playing,pid==GetCurrentProcessId()))return;
    Obj live=pick();
    int sent=resume_if_paused(live);
    if(live){drop(session);session=live;pollAt=0;}
    if(saved.log)saved.log(saved.ctx,VISE_LOG_INFO,sent==1?VIEW("QQ handoff: paused session, requested play once"):
        sent<0?VIEW("QQ handoff: play request failed"):VIEW("QQ handoff: no paused session, skipped"));
}
