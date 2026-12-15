#include "vise.h"
#define TEST
#include "base.h"
#include "lyrics.h"
#include "bridge.h"
#define VIEW(s) (vise_str_view_t){s,sizeof(s)-1}
enum { W=1024,H=112 };
static Bridge b;
static vise_host_api_v1 saved;
static vise_handle_t token;
static SRWLOCK lock=SRWLOCK_INIT;
static HANDLE quit,worker;
static WCHAR path[MAX_PATH];
static DWORD frame[W*H];
static volatile LONG visible,firstDraw,failed,cutoff;
static unsigned revision,uploaded; static float frameAlpha=1,uploadedAlpha=1;
static uint32_t canvas;
static void publish(Caption *c,int *last){
    if(!c->visible || c->paused || !*c->title) InterlockedExchange(&visible,0);
    if(*c->title && c->revision!=*last){
        DWORD *p;
        HBITMAP image=paint(c,W,H,&p);
        if(!image){InterlockedExchange(&visible,0);return;}
        // GDI produced premultiplied grayscale. ImGui expects straight RGBA.
        for(int i=0;i<W*H;i++){
            unsigned a=p[i]>>24;
            if(a)p[i]=(a<<24)|(((p[i]&255)*255+a/2)/a)*0x010101u;
        }
        AcquireSRWLockExclusive(&lock);
        frameAlpha=c->dimStatus?.35f:1.f; memcpy(frame,p,sizeof(frame));revision++;
        InterlockedExchange(&cutoff,0);
        ReleaseSRWLockExclusive(&lock);
        DeleteObject(image);*last=c->revision;
    }
    InterlockedExchange(&visible,c->visible && !c->paused && *c->title);
}
#include "sync.h"
#include "resume.h"
#include "car.h"

static DWORD WINAPI read_events(void *arg){
    menuLocale=launcher_lang();
    setup_cache();
    WCHAR ini[MAX_PATH];wcscpy(ini,path);wcscpy(wcsrchr(ini,L'\\')+1,L"lyrics.ini");
    delay=(int)GetPrivateProfileIntW(L"lyrics",L"delay_ms",800,ini);
    if(delay < -2000||delay>4000)delay=800;
    Caption c={0};int last=-1;
    int fresh=1;
    HANDLE file=INVALID_HANDLE_VALUE;
    while(WaitForSingleObject(quit,25)==WAIT_TIMEOUT){
        if(file==INVALID_HANDLE_VALUE){
            file=CreateFileW(path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,0,NULL);
            if(file==INVALID_HANDLE_VALUE){if(WaitForSingleObject(quit,400)!=WAIT_TIMEOUT)break;continue;}
        }
        LARGE_INTEGER pos={0},size,zero={0};
        int ok=GetFileSizeEx(file,&size)&&SetFilePointerEx(file,zero,&pos,FILE_CURRENT)&&size.QuadPart>=pos.QuadPart;
        char buf[8192]; DWORD n;
        while(ok && pos.QuadPart<size.QuadPart){
            if(!ReadFile(file,buf,sizeof(buf),&n,NULL)||!n){ok=0;break;}
            consume(&c,buf,n);pos.QuadPart+=n;
        }
        if(!ok || GetFileAttributesW(path)==INVALID_FILE_ATTRIBUTES){
            CloseHandle(file);file=INVALID_HANDLE_VALUE;c=(Caption){0};last=-1;
            hand=(Transfer){0};fresh=1;station=radioOn=qq=0;personalRadio=0;continue;
        }
        sync_line(&c,&last);
        if(fresh){hand=(Transfer){0};fresh=0;} // never act on historical events
        else check_transfer(&c);
    }
    stop_clock();if(file!=INVALID_HANDLE_VALUE)CloseHandle(file);
    return 0;
}
static void VISE_CALL draw(void *user,const vise_draw_api_v1 *api){
    const vise_host_api_v1 *host=user;
    if(!InterlockedCompareExchange(&visible,0,0))return;
    int lyric=lyricMode;
    static LONG lastLayout=-1;
    int layout=lyric?2:0;
    float w=0,h=0;b.get_viewport_size(b.ctx,&w,&h);
    if(w<320||h<180)return;
    if(!canvas)canvas=b.create_canvas(b.ctx,W,H);
    if(!canvas)goto error;
    if(TryAcquireSRWLockShared(&lock)){
        if(uploaded!=revision && b.update_canvas(b.ctx,canvas,(uint8_t*)frame,sizeof(frame),W*4)){uploaded=revision;uploadedAlpha=frameAlpha;}
        int ready=uploaded==revision;
        ReleaseSRWLockShared(&lock);
        if(!ready)goto error;
    }else if(!uploaded)return;
    if(lyric!=lyricMode||!visible)return;
    float height=h*(lyric?.049f:.068f),width=height*W/H;
    float x=(w-width)*.5f,y=h*(lyric?.12f:.221f);
    if(!b.draw_canvas(b.ctx,canvas,x,y,width,height,1,1,1,uploadedAlpha))goto error;
    if(lyric&&lastLayout!=layout&&host->log)
        host->log(host->ctx,VISE_LOG_INFO,layout==2?VIEW("QQ lyrics: upper canvas submitted"):VIEW("QQ lyrics: normal canvas submitted"));
    lastLayout=lyric?layout:-1;
    LONG edge=cutoff;
    if(lyric&&edge>0&&b.push_clip_rect&&b.pop_clip_rect){
        b.push_clip_rect(b.ctx,x,y,width*edge/W,height*.51f);
        b.draw_canvas(b.ctx,canvas,x,y,width,height,1,.42f,.65f,1);
        b.pop_clip_rect(b.ctx);
    }
    if(!InterlockedExchange(&firstDraw,1)&&host->log)host->log(host->ctx,VISE_LOG_INFO,VIEW("QQ captions: first canvas submitted"));return;
error:
    if(!InterlockedExchange(&failed,1)&&host->log)host->log(host->ctx,VISE_LOG_WARN,VIEW("QQ captions: canvas not ready, retrying"));
}
static void cleanup(void){
    if(worker){SetEvent(quit);WaitForSingleObject(worker,INFINITE);CloseHandle(worker);worker=NULL;}
    if(quit){CloseHandle(quit);quit=NULL;}
    if(canvas){b.destroy_canvas(b.ctx,canvas);canvas=0;}
    visible=firstDraw=failed=0;revision=uploaded=0;
}
typedef int (VISE_CALL *GetBridge)(void*,uint32_t);
VISE_PLUGIN_ENTRY(const vise_host_api_v1 *host,vise_plugin_info_v1 *info){
    if(!vise_host_compatible(host)||!host->register_hud||!host->unregister_hud)return VISE_ERR_ABI_MISMATCH;
    if(!info)return VISE_ERR_INVALID_ARG;
    if(worker)return VISE_ERR_ALREADY_REGISTERED;
    *info=(vise_plugin_info_v1){sizeof(*info),1,VISE_ABI_MINOR,VIEW("qqradio-titles"),VIEW("3.7"),VIEW("Local")};
    HMODULE core=GetModuleHandleW(L"vise_core.dll");
    GetBridge get=core?(GetBridge)GetProcAddress(core,"vise_core_get_ui_bridge"):NULL;
    b=(Bridge){0};
    if(!get||!get(&b,sizeof b)||b.size<offsetof(Bridge,push_clip_rect)||!b.create_canvas||
       !b.update_canvas||!b.draw_canvas||!b.destroy_canvas||!b.get_viewport_size)return VISE_ERR_NOT_SUPPORTED;
    DWORD n=GetModuleFileNameW(NULL,path,MAX_PATH);
    if(!n||n>=MAX_PATH-44)return VISE_ERR_INVALID_ARG;
    WCHAR *tail=wcsrchr(path,L'\\');if(!tail)return VISE_ERR_INVALID_ARG;
    wcscpy(tail,L"\\plugins\\gta6-custom-radio\\radio.log");
    quit=CreateEventW(NULL,TRUE,FALSE,NULL);
    if(!quit)return VISE_ERR_INTERNAL;
    saved=*host;
    worker=CreateThread(NULL,0,read_events,NULL,0,NULL);
    if(!worker){cleanup();return VISE_ERR_INTERNAL;}
    vise_status_t ret=host->register_hud(host->ctx,draw,&saved,&token);
    if(ret!=VISE_OK){cleanup();return ret;}
    if(host->register_tick && host->unregister_tick && host->invoke_native)
        carTick=host->register_tick(host->ctx,check_car,NULL,&carToken)==VISE_OK;
    if(host->log)host->log(host->ctx,VISE_LOG_INFO,VIEW("QQ captions 3.7: DX12 HUD + lyrics registered"));
    return VISE_OK;
}
VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1 *host){
    if(!worker)return;
    if(carTick)host->unregister_tick(host->ctx,carToken);
    carTick=0;
    host->unregister_hud(host->ctx,token);
    cleanup();
}






