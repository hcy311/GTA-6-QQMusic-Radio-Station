#include "../lang.h"
static int menuLocale;
static const WCHAR *status_text(int lang,int loading){
    if(lang==CN)return loading?L"正在加载歌词…":L"暂无歌词";
    if(lang==TW)return loading?L"正在載入歌詞…":L"暫無歌詞";
    return loading?L"Loading lyrics...":L"No lyrics available";
}
static volatile LONG lyricMode;
static int seen=-1,row=-1,clockMs,clockLen,playing;
static ULONGLONG pollAt,scanAt;
static ULONGLONG started;
static WCHAR currentFile[1400];
static int priorLength;
enum { LOADING=-2, UNAVAILABLE=-3 };
static void status_line(ULONGLONG now){
 int target=now-started<3000?LOADING:UNAVAILABLE;
 if(target!=row){
    Caption msg={0};int last=0;msg.visible=msg.revision=1;
    wcscpy(msg.title,status_text(menuLocale,target==LOADING));
    msg.dimStatus=target==UNAVAILABLE;publish(&msg,&last);if(!last)return;row=target;
 }
 InterlockedExchange(&cutoff,0);InterlockedExchange(&visible,1);
}
static void refresh_track(Caption *c,ULONGLONG now){
 if(!started)started=now;
 if(clockLen!=priorLength){
   if(count&&abs(clockLen-priorLength)>2500){count=translations=0;row=-1;}
   priorLength=clockLen;scanAt=0;
 }
 if(now<scanAt||translations)return;
 if(!count){
    if(lookup(c,clockLen,currentFile)){
       load_track(currentFile);
       if(count){
          row=-1;
          if(saved.log)saved.log(saved.ctx,VISE_LOG_INFO,translations?VIEW("QQ lyrics: bilingual QRC ready"):VIEW("QQ lyrics: original QRC ready"));
       }
    }
 }else{
    load_translation(currentFile);
    if(translations)row=-1;
 }
 scanAt=now+(now-started<8000?200:1500);
}
static void sync_line(Caption *c,int *last){
 ULONGLONG now=GetTickCount64();
 if(c->revision!=seen){
    InterlockedExchange(&visible,0);seen=c->revision;count=translations=0;
    started=scanAt=pollAt=0;priorLength=0;row=-1;*last=-1;
 }
 int eligible=!c->paused&&qq&&*c->title&&((station&&radioOn)||(!radioOn&&personalRadio));
 if(eligible&&now>=pollAt){
    playing=timeline(&clockMs,&clockLen);
    pollAt=now+(playing==1?75:125);
 }
 if(eligible&&playing==1&&clockLen>0)refresh_track(c,now);
 if(c->visible||!eligible){
    if(c->visible&&!c->paused){
       if(lyricMode){InterlockedExchange(&visible,0);row=-1;*last=-1;lyricMode=0;}
       publish(c,last);
    }else InterlockedExchange(&visible,0);
    if(!eligible)pollAt=0;
    return;
 }
 if(!lyricMode){InterlockedExchange(&visible,0);lyricMode=1;row=-1;}
 if(playing!=1){InterlockedExchange(&visible,0);return;}
 if(!started)started=now;
 if(!count||clockLen<=0){status_line(now);return;}
 int ms=clockMs-delay+(int)(now+75-pollAt);
 int i=line_at(ms);
 if(i<0){InterlockedExchange(&visible,0);return;}
 Row *r=&rows[i];
 if(i!=row){
    Caption text={0};text.revision=1;text.visible=1;int prior=0;
    wcscpy(text.title,r->text);wcscpy(text.artist,r->trans);
    publish(&text,&prior);if(!prior)return;row=i;
 }
 InterlockedExchange(&cutoff,highlight(r,ms));
 InterlockedExchange(&visible,1);
}


