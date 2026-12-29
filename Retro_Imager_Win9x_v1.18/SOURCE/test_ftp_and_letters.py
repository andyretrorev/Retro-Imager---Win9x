"""Mock tests for drive-letter mapping and FTP target/input helpers."""
from pathlib import Path
import subprocess,tempfile
s=Path(__file__).with_name('gui.c').read_text()
f=s[s.index('static char letters[16][96]'):s.index('static void add_disk_labels(')]
a=s.index('static I targetisftp(void)');f+=s[a:s.index('static I ftp_load(',a)]
a=s.index('static I ipv4(');f+=s[a:s.index('static I ftp_size(',a)]
h=r'''
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef int I;typedef unsigned U;typedef int H;typedef const char*S;typedef unsigned char B;
#define INVALID -1
#define CB_GETCURSEL 0x147
struct disk{int x;};static struct disk disks[16];static I nd=3,vxd=-1,targetcombo=1,choice=3;
static unsigned mode=7;
static H vopen(void){return 99;}
static U SetErrorMode(U m){U old=mode;mode=m;return old;}
static U GetLogicalDrives(void){return (1u<<2)|(1u<<4)|(1u<<5)|(1u<<6);}
static U GetDriveTypeA(S root){return root[0]=='G'?4:3;}
static I diskrelation(struct disk*d,char l){int i=d-disks;if(l=='C')return i==0;if(l=='E')return i==1;if(l=='F')return i==1||i==2;return 0;}
static void zero(void*p,U n){memset(p,0,n);}
static char*cat(char*p,S s){strcat(p,s);return p+strlen(p);}
static int CloseHandle(H h){assert(h==99);return 1;}
static int SendMessageA(H h,U m,U w,I l){return choice;}
'''
t=r'''
int main(void){
 map_drive_letters();assert(!strcmp(letters[0],"C:"));assert(!strcmp(letters[1],"E:"));assert(!letters[2][0]);assert(ambiguous_letter[1]&&ambiguous_letter[2]);assert(mode==7&&vxd==INVALID);
 assert(targetisftp());choice=2;assert(!targetisftp());
 assert(ipv4("192.168.1.50"));assert(ipv4("10.0.0.1"));
 assert(!ipv4("256.1.2.3")&&!ipv4("1.2.3")&&!ipv4("1.2.3.4.5")&&!ipv4("ftp://1.2.3.4"));
 assert(remotename("backup.img")&&remotename("images/disk.img"));assert(!remotename("bad*name")&&!remotename("dir/")&&!remotename(""));
 puts("PASS: unique letters assigned and duplicate identity flagged; FTP destination and IPv4/path validation");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d);(p/'test.c').write_text(h+f+t)
 subprocess.run(['gcc',str(p/'test.c'),'-o',str(p/'test')],check=True)
 subprocess.run([str(p/'test')],check=True)
