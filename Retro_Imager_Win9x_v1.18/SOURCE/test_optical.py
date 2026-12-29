"""Host tests of optical TOC, BIN/CUE construction, retry and DVD decisions."""
from pathlib import Path
import subprocess,tempfile
s=Path(__file__).with_name('optical.inc').read_text()
f=s[s.index('static U be32'):s.index('static char optic_letter')]
f+=s[s.index('static I opt_raw_cmd'):]
h=r'''
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef unsigned U;typedef unsigned char B;typedef int I;typedef const char*S;
struct optdrive{B ha,id,lun;};
static struct optdrive optical[1];static B optic_sense;static S optic_error;
static U capacity=300000,profile=8,leadout=300000,cdtype=4,last=1,start=0,blocksize=2048;
static I failures=0,reads=0,sense=3,legacydvd=0,sessions=1,capok=1,rawfail=0,sector_mode=1;
static void zero(void*p,U n){memset(p,0,n);}
static char*cat(char*d,S s){strcat(d,s);return d+strlen(d);}
static void put32(B*b,U val){b[0]=val>>24;b[1]=val>>16;b[2]=val>>8;b[3]=val;}
static I optic_cmd(struct optdrive*d,B*c,B len,B*b,U n){
 optic_sense=0;
 if(c[0]==0x25){assert(len==10&&n==8);put32(b,capacity-1);put32(b+4,blocksize);return capok;}
 if(c[0]==0x46){assert(len==10&&n==8);b[6]=profile>>8;b[7]=profile;return !!profile;}
 if(c[0]==0xad){assert(len==12&&n==2052);if(legacydvd){b[0]=8;b[1]=2;return 1;}return 0;}
 if(c[0]==0x43){
  if(c[2]==1){assert(n==12);b[2]=1;b[3]=sessions;return 1;}
  assert(len==10&&n==804);U bytes=2+8*(last+1);b[0]=bytes>>8;b[1]=bytes;b[2]=1;b[3]=last;
  for(U i=0;i<last;i++){B*t=b+4+i*8;t[1]=i?0x10:0x10|cdtype;t[2]=i+1;put32(t+4,i?150000*i:start);}
  B*t=b+4+last*8;t[2]=0xaa;put32(t+4,leadout);return 1;
 }
 if(c[0]==0x28){assert(len==10&&c[2]==0x12&&c[3]==0x34&&c[4]==0x56&&c[5]==0x78&&c[8]==4&&n==8192);reads++;if(failures){failures--;optic_sense=sense;return 0;}return 1;}
 if(c[0]==0xbe){assert(len==12&&n==c[8]*2352&&(c[9]==0xf8||c[9]==0x10));reads++;if(rawfail){optic_sense=sense;return 0;}if(failures){failures--;optic_sense=sense;return 0;}memset(b,0,n);for(U j=0;j<c[8];j++){memset(b+j*2352+1,255,10);b[j*2352+15]=sector_mode;}return 1;}
 assert(0);return 0;
}
'''
t=r'''
int main(void){
 assert(optic_capacity(0)==300000&&opt_bsize==2048);
 sector_mode=2;assert(optic_capacity(0)==300000&&opt_bsize==2352);sector_mode=1;
 leadout=capacity+2;assert(optic_capacity(0)==300002);leadout=capacity;
 last=2;capacity=149999;assert(optic_capacity(0)==300000&&opt_bsize==2352&&opt_nt==2);
 char cue[8192],bin[260],name[260];assert(opt_ext(bin,"games/My Game.iso",".bin",260));assert(!strcmp(bin,"games/My Game.bin"));
 assert(opt_ext(name,bin,".cue",260)&&!strcmp(name,"games/My Game.cue"));
 assert(opt_cue(cue,bin)>0);
 assert(strstr(cue,"FILE \"My Game.bin\" BINARY\r\n")&&strstr(cue,"TRACK 01 MODE1/2352")&&strstr(cue,"TRACK 02 AUDIO")&&strstr(cue,"INDEX 01 33:20:00"));
 B data[8192];reads=0;assert(optic_read(0,149999,3,data)&&reads==1);
 failures=1;reads=0;assert(optic_read(0,149999,3,data)&&reads==4);
 rawfail=1;sense=6;reads=0;assert(!optic_read(0,149999,3,data)&&reads==1);rawfail=0;sense=3;
 assert(!optic_read(0,0,4,data));
 sessions=2;assert(!optic_capacity(0));sessions=1;
 start=150;assert(!optic_capacity(0));start=0;
 last=1;cdtype=0;capok=0;assert(optic_capacity(0)==300000&&opt_bsize==2352);
 cdtype=4;capok=1;capacity=300000;assert(optic_capacity(0)==300000&&opt_bsize==2048);
 profile=0;assert(optic_capacity(0)==300000);
 profile=0x10;capacity=2295104;assert(optic_capacity(0)==capacity&&opt_bsize==2048);
 assert((capacity<<11)==405405696u&&(capacity>>21)==1u);
 profile=0;legacydvd=1;assert(optic_capacity(0)==capacity);
 profile=0x40;assert(!optic_capacity(0));
 failures=2;reads=0;assert(optic_read(0,0x12345678,4,data)&&reads==3);
 failures=3;reads=0;assert(!optic_read(0,0x12345678,4,data)&&reads==3);
 failures=3;reads=0;sense=6;assert(!optic_read(0,0x12345678,4,data)&&reads==1);
 assert(!optic_read(0,0,5,data)&&!optic_read(0,0,0,data));
 puts("PASS: mixed-mode TOC, BIN/CUE names and timestamps, audio CD without READ CAPACITY, normal data CD tolerance, multisession refusal, raw retries, DVD 64-bit length");
}
'''
g=Path(__file__).with_name('gui.c').read_text()
assert 'else if(opt_selected()>=0)optic_local(0);else if(selected()<0)' in g
assert 'else if(id==ID_WRITE){if(opt_selected()>=0)MessageBoxA' in g
assert 'low=n<<11;high=n>>21;' in g
assert 'U amount=take*bs;' in g
assert 'ftp_size(sess,cuetemp,0,cuesize)' in g and 'ftprename(sess,cuetemp,cue)' in g
assert 'raw(' not in g[g.index('static void optic_local('):g.index('static void restart_required(')]
with tempfile.TemporaryDirectory() as d:
 p=Path(d);(p/'test.c').write_text(h+f+t)
 subprocess.run(['gcc',str(p/'test.c'),'-o',str(p/'test')],check=True)
 subprocess.run([str(p/'test')],check=True)
