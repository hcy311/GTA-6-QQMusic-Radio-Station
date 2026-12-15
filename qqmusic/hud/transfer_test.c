#include "radio3.c"
#define CHECK(x) do{if(!(x)){printf("FAIL %d\n",__LINE__);return 1;}}while(0)
#define E(s) do{char line[]="[21:55:39] " s;parse(&c,line);}while(0)
static int state,played;
static ULONG WINAPI release_mock(void *o){return 1;}
static HRESULT WINAPI get_info(void *o,Obj *info){*info=o;return S_OK;}
static HRESULT WINAPI status_mock(void *o,int *v){*v=state;return S_OK;}
static HRESULT WINAPI play_mock(void *o,Obj *op){*op=o;played++;return S_OK;}
int main(void){
 CHECK(!wcscmp(status_text(EN,0),L"No lyrics available"));
 CHECK(!wcscmp(status_text(TW,0),L"暫無歌詞"));
 CHECK(!wcscmp(status_text(CN,0),L"暂无歌词"));
 void *vt[12]={0};void *v=vt;
 vt[2]=release_mock;vt[7]=status_mock;vt[9]=get_info;vt[10]=play_mock;
 for(int i=0;i<13;i++){
    Caption c={0};played=0;state=i==1?4:i==8?3:5;
    E("custom-radio: session started");
    if(i!=2){E("radio HUD: speaker enter, quick-select shown, last query 31 ms ago");}
    E("radios: radio object 000200036B214663: on, on Custom (station F60CF1EA)");
    E("custom-radio: [QQMusic] Test - Song");
    ULONGLONG now=GetTickCount64();
    CHECK(!transfer_step(now,0,i==6?0:1,1));
    if(i==3){E("custom-radio: paused");}
    if(i==9){E("custom-radio: [Local] Test - Song");}
    if(i==10) hand.heardAt-=121000;
    E("custom-radio: game paused (timer 1)");E("custom-radio: game resumed (timer 2)");
    E("custom-radio: game radio station F60CF1EA = Custom (wheel current=clone: 1)");
    E("custom-radio: car radio off");
    E("custom-radio: game radio station 00000000 (wheel current=clone: 1)");
    E("custom-radio: game radio station F60CF1EA = Custom (wheel current=clone: 0)");
    E("radios: radio object 000200036B214663: off, on Custom (station F60CF1EA)");
    E("custom-radio: car radio on");
    if(i==4){E("custom-radio: car radio off");}
    if(i==5){E("custom-radio: game radio station A1234567 (wheel current=clone: 0)");}
    if(i==11){E("custom-radio: game paused (timer 3)");}
    if(i==12){E("custom-radio: paused");}
    now=GetTickCount64();
    CHECK(!transfer_step(now,c.paused,0,1));
    if(transfer_step(now+700,c.paused,0,i!=7))resume_if_paused(&v);
    CHECK(!transfer_step(now+900,c.paused,0,i!=7));
    CHECK(!transfer_step(now+3000,c.paused,0,1));
    CHECK(played==(i==0));
 }
 puts("PASS: 13 transfer scenarios, one Play for stalled Custom; no desktop player touched");
 return 0;
}

