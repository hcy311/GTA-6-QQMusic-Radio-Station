#include "qrc/decode.h"
#include "clock.h"
typedef struct {int start,dur,end;} Word;
typedef struct {int start,dur,n;Word words[160];WCHAR text[520],trans[520];} Row;
static Row rows[800];
static int count,translations,delay=800;
static WCHAR directory[1024];
static void setup_cache(void){
 WCHAR ini[1024],base[800],root[800]={0};
 DWORD n=GetEnvironmentVariableW(L"APPDATA",base,800);
 if(!n||n>=800)return;
 swprintf(ini,1024,L"%ls\\Tencent\\QQMusic\\WebkitCachePath.ini",base);
 GetPrivateProfileStringW(L"WebkitCache",L"Path",L"",root,800,ini);
 WCHAR *p=wcsrchr(root,L'\\');if(!p)return;*p=0;
 swprintf(directory,1024,L"%ls\\QQMusicLyricNew\\",root);
}
static void tidy(WCHAR *s){
 for(WCHAR *p=s;*p;p++)if(*p<32||wcschr(L"<>:\"/\\|?*",*p))*p=L'_';
}
static int lookup(Caption *c,int len,WCHAR *path){
 if(!directory[0]||!*c->artist||!*c->title)return 0;
 WCHAR prefix[1100],pat[1100];
 swprintf(prefix,1100,L"%ls - %ls - ",c->artist,c->title);tidy(prefix);
 swprintf(pat,1100,L"%ls*_qm.qrc",directory);
 WIN32_FIND_DATAW d;HANDLE h=FindFirstFileW(pat,&d);if(h==INVALID_HANDLE_VALUE)return 0;
 int best=2500;size_t l=wcslen(prefix);path[0]=0;
 do{
   if(_wcsnicmp(d.cFileName,prefix,l))continue;
   WCHAR *end;long secs=wcstol(d.cFileName+l,&end,10);
   if(secs<1||secs>86400||wcsncmp(end,L" - ",3))continue;
   int delta=abs(len-(int)secs*1000);
   if(delta<best){swprintf(path,1400,L"%ls%ls",directory,d.cFileName);best=delta;}
 }while(FindNextFileW(h,&d));FindClose(h);return path[0]!=0;
}
static void unescape(char *s){
 const char *k[]={"&lt;","&gt;","&quot;","&apos;","&amp;","&#39;"};
 for(char *p=s;*p;p++)if(*p=='&')for(int j=0;j<6;j++){
   size_t n=strlen(k[j]);if(!strncmp(p,k[j],n)){*p="<>\"'&'"[j];memmove(p+1,p+n,strlen(p+n)+1);break;}
 }
}
static void parse_lines(char *data,int tr){
 if(!data)return;
 char *a=strstr(data,"LyricContent=\"");if(a){data=a+14;char *z=strchr(data,'"');if(z)*z=0;}
 char *ctx=NULL;
 for(char *s=strtok_s(data,"\r\n",&ctx);s;s=strtok_s(NULL,"\r\n",&ctx)){
  if(*s!='['||strlen(s)>8192)continue;
  char *end=strchr(s,']');if(!end)continue;
  int start=0,dur=0,m=0,sec=0,frac=0;
  if(sscanf(s,"[%6d,%6d]",&start,&dur)!=2){
    if(sscanf(s,"[%4d:%2d.%3d]",&m,&sec,&frac)!=3){if(sscanf(s,"[%4d:%2d:%3d]",&m,&sec,&frac)!=3)continue;char *sep=strchr(s,':');if(!sep||!(sep=strchr(sep+1,':')))continue;*sep=46;}
    char *dot=strchr(s,'.');if(!dot||dot>end)continue;
    if(end-dot==3)frac*=10;else if(end-dot==2)frac*=100;
    start=m*60000+sec*1000+frac;dur=0;
  }
  if(start<0||dur<0)continue;
  char *t=end+1;unescape(t);
  if(!*t||!strcmp(t,"//"))continue;
  if(tr){
   int nearest=-1,best=351;
   for(int j=0;j<count;j++){int d=abs(rows[j].start-start);if(d<best){nearest=j;best=d;}}
   if(nearest>=0&&!*rows[nearest].trans){decode(rows[nearest].trans,t);if(*rows[nearest].trans)translations++;}
   continue;
  }
  if(count>=800)break;
  Row *r=&rows[count];memset(r,0,sizeof(*r));r->start=start;r->dur=dur;
  char *p=t,*q=t;
  while(*p){
   int x=0,y=0,n=0;
   if(*p=='('&&sscanf(p,"(%8d,%6d)%n",&x,&y,&n)==2&&n>0&&x>=0&&y>=0){
    if(r->n<160&&q>t)r->words[r->n++]=(Word){x,y,MultiByteToWideChar(CP_UTF8,0,t,(int)(q-t),NULL,0)};
    p+=n;
   }else *q++=*p++;
  }
  *q=0;decode(r->text,t);if(*r->text)count++;
 }
}
static void load_translation(const WCHAR *file){
 WCHAR tr[1400];wcscpy(tr,file);wcscpy(tr+wcslen(tr)-4,L"ts.qrc");
 parse_lines(unpack(tr),1);
}
static void load_track(WCHAR *file){
 count=translations=0;parse_lines(unpack(file),0);
 load_translation(file);
 for(int i=0;i<count;i++)if(!rows[i].dur)rows[i].dur=i+1<count?min(12000,rows[i+1].start-rows[i].start):5000;
}
static int line_at(int ms){
 // Hold the last sung line through instrumental gaps, but clear the outro.
 for(int i=count-1;i>=0;i--)if(rows[i].start<=ms){
   if(i+1<count)return i;
   return ms<rows[i].start+rows[i].dur+150?i:-1;
 }
 return -1;
}
static int highlight(Row *r,int ms){
 int last=0;
 for(int i=0;i<r->n;i++){
   Word a=r->words[i];if(a.end>519)break;
   if(ms<a.start)return edges[last];
   if(ms<a.start+a.dur)return edges[last]+(edges[a.end]-edges[last])*(ms-a.start)/max(1,a.dur);
   last=a.end;
 }
 return edges[last];
}

