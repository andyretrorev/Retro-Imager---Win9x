"""Mock the actual Win32 persistence and screen-saver state transitions."""
from pathlib import Path
import subprocess,tempfile
s=Path(__file__).with_name('gui.c').read_text()
body=s[s.index('static I ipv4('):s.index('static I ftp_size(')]
body+=s[s.index('static I same_text('):s.index('static void history_reset(')]
body+=s[s.index('#define FTP_FOLDER_MAX'):s.index('static void folder_recall(')]
body+=s[s.index('static I awake_on'):s.index('static I optprogress;')]
h=r'''
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
typedef int I;typedef unsigned int U;typedef unsigned char B;typedef const char*S;typedef void* H;
#define A
#define INVALID ((H)-1)
#define FTP_HISTORY_MAX 10
#define MB_WARN 0x30
static H win=(H)5;
static int screen=1,queryok=1,setok=1,exec_available=1,execok=1,sets=0,execs=0,warnings=0;
static U execflags;
static I SystemParametersInfoA(U action,U param,H ptr,U flags){
 assert(!flags);if(action==0x10){if(!queryok)return 0;*(I*)ptr=screen;return 1;}
 assert(action==0x11);sets++;if(!setok)return 0;screen=param;return 1;
}
static U mock_exec(U flags){execs++;execflags=flags;return execok?0x80000000u:0;}
static H GetModuleHandleA(S name){return (H)1;}
static H GetProcAddress(H h,S name){assert(!strcmp(name,"SetThreadExecutionState"));return exec_available?(H)mock_exec:0;}
static I MessageBoxA(H h,S msg,S title,U flags){warnings++;return 1;}
static unsigned char stored[8192];static U length;static I failwrite;
static void zero(void*p,U n){memset(p,0,n);}
static char*cat(char*d,S s){strcat(d,s);return d+strlen(d);}
static U GetWindowsDirectoryA(char*p,U n){strcpy(p,"C:\\WINDOWS");return strlen(p);}
static H CreateFileA(S p,U access,U share,H sec,U disp,U flags,H tmpl){
 assert(!strcmp(p,"C:\\WINDOWS\\RETRODIR.DAT"));
 if(disp==3)return length?(H)3:INVALID;
 assert(disp==2);if(failwrite)return INVALID;length=0;return (H)4;
}
static U GetFileSize(H h,U*hi){*hi=0;return length;}
static I ReadFile(H h,H p,U n,U*got,H ov){*got=n<length?n:length;memcpy(p,stored,*got);return 1;}
static I WriteFile(H h,H p,U n,U*w,H ov){assert(n<=sizeof(stored));memcpy(stored,p,n);length=*w=n;return 1;}
static I FlushFileBuffers(H h){return 1;}
static I CloseHandle(H h){return 1;}
'''
t=r'''
int main(void){
 assert(folder_filename_valid("","backup.img"));
 assert(folder_filename_valid("","folder/backup.img")); /* old versions allowed this */
 assert(folder_filename_valid("/Games/Retro Backups","game.bin"));
 assert(folder_filename_valid("Games","game.iso")&&folder_filename_valid("/","game.cue"));
 assert(!folder_filename_valid("/Games","nested/game.bin"));
 assert(!folder_filename_valid("C:\\Backups","game.bin"));
 assert(!folder_filename_valid("bad\r\nCWD /","game.bin"));
 assert(!folder_filename_valid("/Games","bad*name"));
 assert(!folder_get("192.168.1.10","retro")[0]);
 assert(folder_save("192.168.1.10","retro","/Backups/Win98"));
 assert(folder_save("192.168.1.10","admin","/Other"));
 assert(folder_save("192.168.1.20","retro","Games"));
 folders_loaded=0;folders_reset();
 assert(!strcmp(folder_get("192.168.1.10","retro"),"/Backups/Win98"));
 assert(!strcmp(folder_get("192.168.1.10","admin"),"/Other"));
 assert(!strcmp(folder_get("192.168.1.20","retro"),"Games"));
 assert(folder_save("192.168.1.10","retro","")&&!folder_get("192.168.1.10","retro")[0]);
 assert(folders.count==3);
 failwrite=1;assert(!folder_save("192.168.1.10","retro","New"));failwrite=0;
 folders_loaded=0;stored[0]=0;assert(!folder_get("192.168.1.10","retro")[0]&&!folders.count);
 awake_begin();assert(screen==0&&sets==1&&execs==1&&execflags==0x80000003u);
 awake_begin();assert(sets==1&&execs==1);
 awake_end();assert(screen==1&&sets==2&&execs==2&&execflags==0x80000000u);
 awake_end();assert(sets==2&&execs==2);
 screen=0;awake_begin();awake_end();assert(screen==0&&sets==2);
 screen=1;queryok=0;exec_available=0;awake_begin();awake_end();assert(screen==1&&sets==2);
 queryok=1;setok=0;awake_begin();awake_end();assert(screen==1&&sets==3);
 setok=1;awake_begin();setok=0;awake_end();assert(warnings==1);
 puts("PASS: FTP folder validation, per-server/user persistence, blank previous folder, bad history, screen saver restore and no permanent update flags");
}
'''
g=s[s.index('static void ftp_upload('):s.index('static H fctl(')]
assert g.index('if(!ftpcwd(sess,folder))')<g.index('ftpfind(sess,remote')<g.index('ftpopen(sess,temp')
assert 'err=errbuf;goto done;' in g and 'folder_save(host,user,folder)' in g
assert 'if(b)awake_begin();else awake_end();busy=b;' in s
assert 'if(m==WM_DESTROY){awake_end();' in s
with tempfile.TemporaryDirectory() as d:
 p=Path(d);(p/'t.c').write_text(h+body+t)
 subprocess.run(['gcc','-Wall',str(p/'t.c'),'-o',str(p/'t')],check=True)
 subprocess.run([str(p/'t')],check=True)
