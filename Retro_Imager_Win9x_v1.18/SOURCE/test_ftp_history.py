"""Host test of actual history storage, MRU matching and combo population."""
from pathlib import Path
import subprocess,tempfile
s=Path(__file__).with_name('gui.c').read_text()
body=s[s.index('static I ipv4('):s.index('static I remotename(')]
body+=s[s.index('#define FTP_HISTORY_MAX'):s.index('/* Keep the original v1.14-v1.16')]
h=r'''
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
typedef intptr_t I; typedef unsigned U; typedef const char*S; typedef void* H;
#define INVALID ((H)-1)
#define CB_ADDSTRING 0x143
#define CB_SETCURSEL 0x14e
static H ftp_host=(H)1,ftp_user=(H)2;
static unsigned char stored[4096];
static U length,hosts,users; static int hostsel,usersel,failwrite;
static char hostitems[10][64],useritems[10][128];
static void zero(void*p,U n){memset(p,0,n);}
static char*cat(char*d,S s){strcat(d,s);return d+strlen(d);}
static U GetWindowsDirectoryA(char*p,U n){strcpy(p,"C:\\WINDOWS");return strlen(p);}
static H CreateFileA(S p,U access,U share,H sec,U disposition,U flags,H tmpl){
 assert(!strcmp(p,"C:\\WINDOWS\\RETROFTP.DAT"));
 if(disposition==3)return length?(H)3:INVALID;
 assert(disposition==2);if(failwrite)return INVALID; length=0;return (H)4;
}
static U GetFileSize(H h,U *hi){*hi=0;return length;}
static I ReadFile(H h,H p,U n,U*got,H ov){*got=n<length?n:length;memcpy(p,stored,*got);return 1;}
static I WriteFile(H h,H p,U n,U*w,H ov){assert(n<=sizeof(stored));memcpy(stored,p,n);length=*w=n;return 1;}
static I FlushFileBuffers(H h){return 1;}
static I CloseHandle(H h){return 1;}
static I SendMessageA(H h,U m,U w,I l){
 if(m==CB_ADDSTRING){if(h==ftp_host){assert(hosts<10);strcpy(hostitems[hosts++],(S)l);}else{assert(users<10);strcpy(useritems[users++],(S)l);}}
 if(m==CB_SETCURSEL){if(h==ftp_host)hostsel=w;else usersel=w;}return 0;
}
static I SetWindowTextA(H h,S s){assert(h==ftp_user&&!strcmp(s,"anonymous"));return 1;}
'''
t=r'''
int main(void){
 history_load();assert(ftp_history.count==0);history_fill();assert(!hosts&&!users);
 assert(history_save("192.168.1.10","retro"));
 assert(history_save("10.0.0.2","backup"));
 assert(history_save("192.168.1.10","admin"));
 assert(history_save("192.168.1.10","retro"));assert(ftp_history.count==3);
 assert(!strcmp(history_user("192.168.1.10"),"retro"));
 assert(!strcmp(history_user("10.0.0.2"),"backup"));assert(!history_user("1.1.1.1"));
 /* simulate fresh program instance */
 history_loaded=0;history_reset();history_fill();
 assert(ftp_history.count==3&&hosts==2&&users==3&&hostsel==0&&usersel==0);
 assert(!strcmp(hostitems[0],"192.168.1.10")&&!strcmp(hostitems[1],"10.0.0.2"));
 assert(!strcmp(useritems[0],"retro")&&!strcmp(useritems[1],"admin")&&!strcmp(useritems[2],"backup"));
 assert(length==sizeof(struct ftp_history));assert(sizeof(struct ftp_profile)==64+128);
 for(U i=0;i<12;i++){char host[64];sprintf(host,"10.0.1.%u",i);assert(history_save(host,"retro"));}
 assert(ftp_history.count==10&&!strcmp(ftp_history.items[0].host,"10.0.1.11")&&!history_user("10.0.1.1"));
 failwrite=1;assert(!history_save("1.2.3.4",""));assert(!strcmp(history_user("1.2.3.4"),"anonymous"));failwrite=0;
 /* Bad history gets discarded without dereferencing unterminated records. */
 stored[0]=0;history_loaded=0;history_load();assert(!ftp_history.count);
 assert(history_save("1.2.3.4","retro"));memset(stored+8,'x',64);history_loaded=0;history_load();assert(!ftp_history.count);
 assert(history_save("1.2.3.4","retro"));length--;history_loaded=0;history_load();assert(!ftp_history.count);
 puts("PASS: persistent MRU, unique editable-dropdown entries, per-IP username, 10-pair cap, corrupt/short history rejection and failed-write behavior");
}
'''
# Ensure no password is passed anywhere into the history writer, and only the success path calls it.
assert 'history_save(host,user)' in s and 'history_save(host,user,pass)' not in s
assert s.count('history_save(host,user)')==1
assert 'if(ok){I remembered=history_save(host,user)' in s
assert 'FTP_HISTORY_MAGIC' in body and 'ftp_pass' not in body
with tempfile.TemporaryDirectory() as d:
 p=Path(d);(p/'t.c').write_text(h+body+t)
 subprocess.run(['gcc','-Wall',str(p/'t.c'),'-o',str(p/'t')],check=True)
 subprocess.run([str(p/'t')],check=True)
