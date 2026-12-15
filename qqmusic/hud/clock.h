// Windows.Media.Control ABI, x64, read only. All objects owned by the worker.
#include <roapi.h>
#include <winstring.h>
typedef void *Obj;
typedef HRESULT (WINAPI *Method)(Obj,...);
#define CALL(x,n,...) ((*(Method**)(x))[n]((x),__VA_ARGS__))
static void drop(Obj o){if(o)((*(ULONG(WINAPI***)(Obj))o)[2])(o);}
static Obj manager,session;
static int ro;
static void stop_clock(void){
 drop(session);drop(manager);session=manager=NULL;
 if(ro)RoUninitialize();ro=0;
}
static Obj request_manager(void){
 static const GUID id={0x2050c4ee,0x11a0,0x57de,{0xae,0xd7,0xc9,0x7c,0x70,0x33,0x82,0x45}};
 static const GUID async={0x00000036,0,0,{0xc0,0,0,0,0,0,0,0x46}};
 const wchar_t *name=L"Windows.Media.Control.GlobalSystemMediaTransportControlsSessionManager";
 Obj f=NULL,op=NULL,a=NULL,m=NULL;HSTRING s=NULL;
 if(!ro){if(FAILED(RoInitialize(RO_INIT_MULTITHREADED)))return NULL;ro=1;}
 if(SUCCEEDED(WindowsCreateString(name,wcslen(name),&s)) &&
    SUCCEEDED(RoGetActivationFactory(s,&id,&f))&&SUCCEEDED(CALL(f,6,&op))&&op&&
    SUCCEEDED(CALL(op,0,&async,&a))&&a){
   for(int i=0;i<80;i++){int status=0;if(FAILED(CALL(a,7,&status)))break;
     if(status){if(status==1)CALL(op,8,&m);break;} Sleep(10);}
 }
 WindowsDeleteString(s);drop(a);drop(op);drop(f);return m;
}
static Obj pick(void){
 if(!manager)manager=request_manager();if(!manager)return NULL;
 Obj list=NULL,match=NULL;UINT n=0;
 if(FAILED(CALL(manager,7,&list))||!list){drop(manager);manager=NULL;return NULL;}
 CALL(list,7,&n);
 for(UINT i=0;i<n&&!match;i++){Obj item=NULL;HSTRING s=NULL;
   if(FAILED(CALL(list,6,i,&item))||!item)continue;
   if(SUCCEEDED(CALL(item,6,&s))&&s&&!_wcsicmp(WindowsGetStringRawBuffer(s,NULL),L"QQMusic.exe"))match=item;
   else drop(item);WindowsDeleteString(s);
 }
 drop(list);return match;
}
static int timeline(int *ms,int *len){
 if(!session)session=pick();if(!session)return -1;
 Obj tl=NULL,pb=NULL;int state=0;LONGLONG pos=0,end=0,updated=0;
 int ok=SUCCEEDED(CALL(session,8,&tl))&&tl&&SUCCEEDED(CALL(session,9,&pb))&&pb&&
    SUCCEEDED(CALL(pb,7,&state))&&SUCCEEDED(CALL(tl,10,&pos))&&SUCCEEDED(CALL(tl,7,&end));
 if(ok)CALL(tl,11,&updated);drop(tl);drop(pb);
 if(!ok||state<3){drop(session);session=NULL;return -1;}
 FILETIME now;GetSystemTimeAsFileTime(&now);LONGLONG t;memcpy(&t,&now,8);
 if(state==4&&updated>0&&t>updated&&t-updated<7000000)pos+=t-updated;
 *ms=(int)(pos/10000);*len=(int)(end/10000);
 return state==4;
}
