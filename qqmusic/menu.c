#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "hud/vise.h"
#define VIEW(s) (vise_str_view_t){s,sizeof(s)-1}
static HMODULE instance;
static vise_plugin_shutdown_fn stop_radio;
#include "lang.h"
static int paths(wchar_t *dir,wchar_t *cfg){
    extern IMAGE_DOS_HEADER __ImageBase;
    DWORD d=GetModuleFileNameW((HMODULE)&__ImageBase,dir,900);
    DWORD c=GetModuleFileNameW(NULL,cfg,900);
    if(!d||d>=900||!c||c>=900)return 0;
    wchar_t *x=wcsrchr(dir,L'\\'), *y=wcsrchr(cfg,L'\\');
    if(!x||!y)return 0;
    *x=0;wcscpy(y+1,L"launcher-config.json");
    return 1;
}
static HMODULE load_radio(const wchar_t *dir,int lang,DWORD mode){
    wchar_t path[1024];
    if(swprintf(path,1024,L"%ls\\%ls",dir,lang==TW?L"qqradio-tw37.dll":lang==CN?L"qqradio-cn37.dll":L"qqradio-en37.dll")<0)return NULL;
    return LoadLibraryExW(path,NULL,mode);
}
VISE_PLUGIN_ENTRY(const vise_host_api_v1 *host,vise_plugin_info_v1 *info){
    if(!vise_host_compatible(host)||!info)return VISE_ERR_ABI_MISMATCH;
    if(instance)return VISE_ERR_ALREADY_REGISTERED;
    wchar_t dir[1024],cfg[1024];
    if(!paths(dir,cfg))return VISE_ERR_NOT_FOUND;
    int lang=read_lang(cfg);
    if(host->log)host->log(host->ctx,VISE_LOG_INFO,lang==TW?VIEW("QQ radio 3.7 menu zh-TW"):lang==CN?VIEW("QQ radio 3.7 menu zh-CN"):VIEW("QQ radio 3.7 menu English"));
    HMODULE mod=load_radio(dir,lang,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
    if(!mod)return VISE_ERR_NOT_FOUND;
    vise_plugin_entry_fn start=(vise_plugin_entry_fn)GetProcAddress(mod,"vise_plugin_init");
    vise_plugin_shutdown_fn stop=(vise_plugin_shutdown_fn)GetProcAddress(mod,"vise_plugin_shutdown");
    if(!start||!stop){FreeLibrary(mod);return VISE_ERR_ABI_MISMATCH;}
    vise_status_t status=start(host,info);
    if(status!=VISE_OK){FreeLibrary(mod);return status;}
    stop_radio=stop;instance=mod;return status;
}
VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1 *host){
    if(instance){stop_radio(host);stop_radio=NULL;FreeLibrary(instance);instance=NULL;}
}

