// Custom Radio 1.7.3 companion. Consume only the public radio.log event stream.
#define WIN32_LEAN_AND_MEAN
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <string.h>
#include <math.h>
#include "vise.h"
static unsigned long long personalRadio;
static int edges[520],station,radioOn,qq;
#include "handoff.h"

typedef struct {
    WCHAR title[520], artist[520];
    int visible, paused, revision, dimStatus;
    char partial[1024];
    unsigned used;
} Caption;

static void decode(WCHAR *out,const char *s) {
    if(!MultiByteToWideChar(CP_UTF8,0,s,-1,out,520)) out[0]=0;
    for(;*out;out++) if(*out<32)*out=' ';
}
static void parse(Caption *c,char *line) {
    if(strlen(line)<11 || line[0]!='[' || line[9]!=']') return;
    char *s=line+11;
    unsigned long long id=0;
    int used=0;
    if(sscanf(s,"radios: radio object %16llx: %n",&id,&used)==1 && used){
        if(strstr(s+used,"on, on Custom (station ")==s+used)personalRadio=id;
        else if(personalRadio==id)personalRadio=0;
    }
    if(!strcmp(s,"custom-radio: session started")){station=radioOn=qq=0;personalRadio=0;}
    if(strstr(s,"custom-radio: game radio station ")==s)station=strstr(s," = Custom")!=NULL;
    if(!strcmp(s,"custom-radio: car radio on"))radioOn=1;
    if(!strcmp(s,"custom-radio: car radio off"))radioOn=0;
    if(strstr(s,"custom-radio: [")==s)qq=strstr(s,"[QQMusic] ")!=NULL;
    transfer_event(s,GetTickCount64());
    if(!strcmp(s,"custom-radio: session started")){c->visible=0;c->title[0]=c->artist[0]=0;c->revision++;return;}
    if(!strcmp(s,"bar: shown")){c->visible=1;return;}
    if(!strcmp(s,"bar: hidden")){c->visible=0;return;}
    if(!strncmp(s,"custom-radio: game paused",25)){c->paused=1;return;}
    if(!strncmp(s,"custom-radio: game resumed",26)){c->paused=0;return;}
    if(strncmp(s,"custom-radio: [",15))return;
    char *text=strstr(s+15,"] ");
    if(!text)return;
    text+=2;
    char *sep=strstr(text," - ");
    if(sep){*sep=0;decode(c->artist,text);text=sep+3;}else c->artist[0]=0;
    decode(c->title,text);
    c->revision++;
}
static void consume(Caption *c,const char *buf,DWORD n) {
    for(DWORD i=0;i<n;i++) {
        if(buf[i]=='\n'){
            c->partial[c->used]=0;parse(c,c->partial);c->used=0;
        }else if(buf[i]!='\r' && c->used<sizeof(c->partial)-1)c->partial[c->used++]=buf[i];
    }
}
static int missing;
static int choose_face(HDC dc, HFONT *fonts,WCHAR ch) {
    int order[]={0,1,2,3};
    if(ch<128){order[0]=2;order[2]=0;}
    for(int i=0;i<4;i++){
        SelectObject(dc,fonts[order[i]]);
        WORD glyph=0xffff;
        if(GetGlyphIndicesW(dc,&ch,1,&glyph,GGI_MARK_NONEXISTING_GLYPHS)!=GDI_ERROR && glyph!=0xffff)
            return order[i];
    }
    ++missing;return 0;
}
// Japanese glyphs first, Simplified Chinese fallback for characters such as 咏.
static void draw_line(HDC dc,const WCHAR *str,int width,int cy,int size){
    if(!*str)return;
    const WCHAR *faces[]={L"Meiryo",L"Microsoft YaHei",L"Segoe UI",L"Yu Gothic"};
    int len=(int)wcslen(str);
    for(int pass=0;pass<3;pass++){
        HFONT fonts[4]; int widths[520],ids[520],total=0;
        HGDIOBJ save=GetCurrentObject(dc,OBJ_FONT);
        for(int j=0;j<4;j++)fonts[j]=CreateFontW(-size,0,0,0,FW_BOLD,0,0,0,DEFAULT_CHARSET,
            OUT_TT_PRECIS,CLIP_DEFAULT_PRECIS,ANTIALIASED_QUALITY,DEFAULT_PITCH,faces[j]);
        TEXTMETRICW tm;
        SelectObject(dc,fonts[0]);GetTextMetricsW(dc,&tm);
        for(int i=0;i<len;i++){
            ids[i]=choose_face(dc,fonts,str[i]);
            SIZE m={0};GetTextExtentPoint32W(dc,str+i,1,&m);
            widths[i]=m.cx;total+=m.cx;
        }
        int limit=width-32;
        int fits=total<=limit || pass==2;
        if(fits){
            int cut=len;
            if(total>limit)while(cut && total+size>limit)total-=widths[--cut];
            int x=(width-total-(cut<len?size:0))/2;
            if(cy<100){int at=x;edges[0]=at/2;for(int k=0;k<519;k++){if(k<cut)at+=widths[k];edges[k+1]=at/2;}}
            int y=cy+(tm.tmAscent-tm.tmDescent)/2;
            for(int i=0;i<cut;i++){
                SelectObject(dc,fonts[ids[i]]);
                TextOutW(dc,x,y,str+i,1);
                x+=widths[i];
            }
            if(cut<len)TextOutW(dc,x,y,L"\x2026",1);
        }
        SelectObject(dc,save);for(int j=0;j<4;j++)DeleteObject(fonts[j]);
        if(fits)break;
        size=max(size*4/5,(int)((double)size*(limit-5)/total));
    }
}
static HBITMAP bitmap(HDC dc,int w,int h,DWORD **bits){
    BITMAPINFO bmi={0};bmi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth=w;bmi.bmiHeader.biHeight=-h;bmi.bmiHeader.biPlanes=1;
    bmi.bmiHeader.biBitCount=32;bmi.bmiHeader.biCompression=BI_RGB;
    return CreateDIBSection(dc,&bmi,DIB_RGB_COLORS,(void**)bits,NULL,0);
}
// 2x antialiasing and a black stroke, premultiplied BGRA for UpdateLayeredWindow.
static HBITMAP paint(const Caption *c,int w,int h,DWORD **pixels){
    HDC dc=CreateCompatibleDC(NULL);DWORD *src=NULL;
    HBITMAP temp=bitmap(dc,w*2,h*2,&src),out=bitmap(dc,w,h,pixels);
    if(!temp||!out){DeleteObject(temp);DeleteObject(out);DeleteDC(dc);return NULL;}
    memset(src,0,(size_t)w*h*16);
    HGDIOBJ old=SelectObject(dc,temp);
    SetBkMode(dc,TRANSPARENT);SetTextColor(dc,RGB(255,255,255));SetTextAlign(dc,TA_LEFT|TA_BASELINE);
    draw_line(dc,c->title,w*2,h*56/100,h*72/100);
    draw_line(dc,c->artist,w*2,h*144/100,h*61/100);
    GdiFlush();SelectObject(dc,old);
    int r=max(2,h/20),stride=w*2;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        DWORD *a=src+2*y*stride+2*x;
        int white=((a[0]&255)+(a[1]&255)+(a[stride]&255)+(a[stride+1]&255)+2)/4;
        (*pixels)[y*w+x]=white*0x010101u;
    }
    for(int y=r;y<2*h-r;y++)for(int x=r;x<2*w-r;x++){
        if(!(src[y*stride+x]&255))continue;
        int alpha=src[y*stride+x]&255;
        for(int j=-r;j<=r;j++)for(int k=-r;k<=r;k++){
            if(j*j+k*k>r*r)continue;
            DWORD *p=src+(y+j)*stride+x+k;
            if((int)(*p>>24)<alpha)*p=(*p&0xffffffu)|((DWORD)alpha<<24);
        }
    }
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        DWORD *a=src+2*y*stride+2*x;
        int alpha=((a[0]>>24)+(a[1]>>24)+(a[stride]>>24)+(a[stride+1]>>24)+2)/4;
        DWORD *p=*pixels+y*w+x;
        *p|=(DWORD)max(alpha,(int)(*p&255))<<24;
    }
    DeleteObject(temp);DeleteDC(dc);return out;
}




