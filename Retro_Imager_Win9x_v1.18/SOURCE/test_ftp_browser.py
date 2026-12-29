"""Mock FTP directory enumeration, navigation, selection and cleanup."""
from pathlib import Path
import subprocess,tempfile
s=Path(__file__).with_name('gui.c').read_text()
body=s[s.index('static I same_text('):s.index('static void history_reset(')]
body+=s[s.index('#define FTP_FOLDER_MAX'):s.index('struct folder_entry')]
body+=s[s.index('static I folder_valid('):s.index('static I folder_filename_valid(')]
body+=s[s.index('static H fbwin,'):s.index('static H fbctl(')]
body+=s[s.index('static void fb_close('):s.index('static void open_folder_browser(')]
h=r'''
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
typedef intptr_t I;typedef unsigned U;typedef unsigned char B;typedef void* H;typedef const char*S;
#define A
#define MB_ERR 0x10
#define WM_CLOSE 0x10
#define WM_COMMAND 0x111
#define LB_ADDSTRING 0x180
#define LB_RESETCONTENT 0x184
#define LB_GETCURSEL 0x188
#define LB_GETTEXT 0x189
#define LB_GETTEXTLEN 0x18a
#define LBN_DBLCLK 2
struct ftpfinddata{U attrs,time[6],high,low,reserved[2];char name[260],alt[14];};
static H ftpwin=(H)1,ftpmod=(H)2,ftp_folder=(H)3;
static int search_open,close_search,close_session,close_root,free_module,selected=-1,count,indexno,pwdfail,deny;
static char items[8][260],current[1024]="/",chosen[240]="untouched";
static void zero(void*p,U n){memset(p,0,n);}
static I SetWindowTextA(H h,S name){if(h==ftp_folder)strcpy(chosen,name);return 1;}
static I EnableWindow(H h,I b){return 1;}
static I UpdateWindow(H h){return 1;}
static I DestroyWindow(H h){return 1;}
static I FreeLibrary(H h){free_module++;return 1;}
static I MessageBoxA(H h,S msg,S title,U flags){return 1;}
static I DefWindowProcA(H h,U m,U w,I l){return 0;}
static U GetLastError(void){return 18;}
static I SendMessageA(H h,U m,U w,I l){
 if(m==LB_RESETCONTENT){count=0;selected=-1;return 0;}
 if(m==LB_ADDSTRING){assert(count<8);strcpy(items[count],(S)l);return count++;}
 if(m==LB_GETCURSEL)return selected;
 assert(w<(U)count);
 if(m==LB_GETTEXTLEN)return strlen(items[w]);
 if(m==LB_GETTEXT){strcpy((char*)l,items[w]);return strlen(items[w]);}
 assert(0);return 0;
}
static I ftppwd(H h,char*p,U*n){assert(!search_open);if(pwdfail)return 0;assert(*n>strlen(current));strcpy(p,current);*n=strlen(current);return 1;}
static I ftpcwd(H h,S p){
 assert(!search_open);if(deny)return 0;
 if(!strcmp(p,"..")){char*q=strrchr(current,'/');if(q==current)q[1]=0;else *q=0;}
 else{if(strcmp(current,"/"))strcat(current,"/");strcat(current,p);}
 return 1;
}
static void fill(struct ftpfinddata*d){
 const char*names[]={".","..","readme.txt","Retro PCs","Games","bad/name"};
 d->attrs=indexno==2?0:16;strcpy(d->name,names[indexno]);
}
static H ftpfind(H h,S filter,H data,U flags,U ctx){assert(!search_open&&!filter&&flags==0x80000000u);search_open=1;indexno=0;fill(data);return (H)8;}
static I ftpnext(H h,H data){assert(search_open&&h==(H)8);if(++indexno==6)return 0;fill(data);return 1;}
static I netclose(H h){
 if(h==(H)8){assert(search_open);search_open=0;close_search++;}
 else if(h==(H)6)close_session++;
 else if(h==(H)7)close_root++;
 return 1;
}
'''
t=r'''
static void begin(void){fbwin=(H)4;fbsess=(H)6;fbroot=(H)7;ftpmod=(H)2;}
int main(void){
 assert(ftp_port_value("21")==21&&ftp_port_value("65535")==65535&&!ftp_port_value("65536")&&!ftp_port_value("x")&&!ftp_port_value(""));
 assert(fb_path_valid("/")&&fb_path_valid("/Retro PCs/Games")&&!fb_path_valid("relative")&&!fb_path_valid("/bad*"));
 begin();fb_refresh();assert(count==2&&!strcmp(items[0],"Retro PCs")&&!strcmp(items[1],"Games")&&!search_open&&close_search==1);
 selected=0;fbproc(fbwin,WM_COMMAND,300|(LBN_DBLCLK<<16),0);
 assert(!strcmp(current,"/Retro PCs")&&close_search==2&&!search_open);
 fbproc(fbwin,WM_COMMAND,301,0);assert(!strcmp(current,"/")&&close_search==3);
 selected=1;fbproc(fbwin,WM_COMMAND,303,0);assert(!strcmp(chosen,"/Games")&&!fbwin&&!fbsess&&!fbroot&&close_session==1&&close_root==1&&free_module==1);
 begin();strcpy(current,"/");fbproc(fbwin,WM_COMMAND,304,0);assert(!strcmp(chosen,"/")&&!fbwin);
 begin();strcpy(chosen,"untouched");fbproc(fbwin,WM_COMMAND,305,0);assert(!strcmp(chosen,"untouched"));
 begin();fb_refresh();deny=1;selected=0;fbproc(fbwin,WM_COMMAND,303,0);assert(!strcmp(chosen,"untouched")&&fbwin);deny=0;
 pwdfail=1;fbproc(fbwin,WM_COMMAND,304,0);assert(!strcmp(chosen,"untouched")&&fbwin&&!search_open);pwdfail=0;fb_close();
 puts("PASS: directories-only listing, double-click navigation, Up, selected/current path, failed CWD/PWD, cancellation and FTP handles closed");
}
'''
g=s[s.index('/* Read-only FTP folder browser'):s.index('static void closeftp(')]
assert 'ftpopen(' not in g and 'ftprename(' not in g and 'netwrite(' not in g
assert 'ID_FTP_BROWSE){open_folder_browser();' in s and 'SetWindowTextA(ftp_folder,fbcurrentpath);' in g
assert 'GetWindowTextA(ftp_pass,pass,sizeof(pass))' in g and 'zero(pass,sizeof(pass))' in g
with tempfile.TemporaryDirectory() as d:
 p=Path(d);(p/'t.c').write_text(h+body+t)
 subprocess.run(['gcc','-Wall',str(p/'t.c'),'-o',str(p/'t')],check=True)
 subprocess.run([str(p/'t')],check=True)
