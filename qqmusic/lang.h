#pragma once
#include <windows.h>
#include <wchar.h>
#include <stdio.h>
#include <string.h>
enum MenuLang {EN, CN, TW};
static int parse_lang(const char *s){
    const char *p=strstr(s,"\"gameLanguage\"");
    if(!p||!strchr(s,'{')||!strchr(p,'}'))return EN;
    p+=strlen("\"gameLanguage\"");
    p+=strspn(p," \t\r\n");if(*p++!=':')return EN;
    p+=strspn(p," \t\r\n");if(*p++!='"')return EN;
    if(!_strnicmp(p,"zh-CN\"",6))return CN;
    if(!_strnicmp(p,"zh-TW\"",6))return TW;
    return EN;
}
static int read_lang(const wchar_t *launcher){
    FILE *f=_wfopen(launcher,L"rb");
    if(!f)return EN;
    char data[65537];size_t n=fread(data,1,sizeof(data)-1,f);
    int complete=!ferror(f)&&feof(f);fclose(f);data[n]=0;
    return complete?parse_lang(data):EN;
}
static int launcher_lang(void){
    wchar_t cfg[1024];
    DWORD c=GetModuleFileNameW(NULL,cfg,900);
    if(!c||c>=900)return EN;
    wchar_t *y=wcsrchr(cfg,L'\\');
    if(!y)return EN;
    wcscpy(y+1,L"launcher-config.json");
    return read_lang(cfg);
}
