"""Host-side tests of the exact FAT expansion C core (no physical drives)."""
import os,struct,subprocess,tempfile,sys
from pathlib import Path
P=Path(__file__).resolve().parent
def p16(b,o,v):struct.pack_into('<H',b,o,v)
def p32(b,o,v):struct.pack_into('<I',b,o,v)
def u16(b,o):return struct.unpack_from('<H',b,o)[0]
def u32(b,o):return struct.unpack_from('<I',b,o)[0]
def wr(f,lba,b):f.seek(lba*512);f.write(b)
def rd(f,lba,n=1):f.seek(lba*512);return f.read(n*512)
def make(src,mb,spc,fat32=False):
 n=mb*2048;start=63;tot=n-start;reserved=32 if fat32 else 1;root=0 if fat32 else 32;ent=4 if fat32 else 2
 fat=((tot-reserved-root)//spc+2)*ent//512+1;data=reserved+fat*2+root;clusters=(tot-data)//spc
 if fat32:assert clusters>=65525
 else:assert 4085<=clusters<=65518
 with open(src,'wb') as f:
  f.truncate(n*512);m=bytearray(512);m[446]=128;m[450]=0x0c if fat32 else 0x0e;p32(m,454,start);p32(m,458,tot);m[510:]=b'\x55\xaa';wr(f,0,m)
  b=bytearray(512);b[0:3]=b'\xeb\x3c\x90';b[3:11]=b'MSDOS5.0';p16(b,11,512);b[13]=spc;p16(b,14,reserved);b[16]=2;p16(b,17,0 if fat32 else 512);b[21]=0xf8;p16(b,22,0 if fat32 else fat);p16(b,24,63);p16(b,26,16);p32(b,28,start);p32(b,32,tot);b[510:]=b'\x55\xaa'
  if fat32:p32(b,36,fat);p32(b,44,2);p16(b,48,1);p16(b,50,6);b[82:90]=b'FAT32   ';wr(f,start+6,b)
  else:b[54:62]=b'FAT16   '
  wr(f,start,b)
  fa=bytearray(fat*512)
  def fe(c,v):(p32 if fat32 else p16)(fa,c*ent,v)
  eoc=0x0fffffff if fat32 else 0xffff
  fe(0,0x0ffffff8 if fat32 else 0xfff8);fe(1,eoc)
  if fat32:fe(2,eoc)
  fe(3,8);fe(8,eoc);fe(4,eoc);fe(6,eoc)
  if not fat32:
   bigclusters=(5*1024*1024+spc*512-1)//(spc*512)
   for c in range(100,100+bigclusters):fe(c,c+1 if c<99+bigclusters else eoc)
  wr(f,start+reserved,fa);wr(f,start+reserved+fat,fa)
  def entry(name,attr,cl,size=0):
   e=bytearray(32);e[:11]=name;e[11]=attr;p16(e,26,cl);p32(e,28,size);return e
  r=bytearray(max(512,spc*512) if fat32 else 32*512);r[:32]=entry(b'IO      SYS',0x27,3,spc*512+100);r[32:64]=entry(b'SUBDIR     ',0x10,4)
  if not fat32:r[64:96]=entry(b'BIG     BIN',0x20,100,5*1024*1024)
  wr(f,start+data if fat32 else start+reserved+fat*2,r)
  def cl(c):return start+data+(c-2)*spc
  wr(f,cl(3),b'A'*(spc*512));wr(f,cl(8),b'B'*100+b'\0'*(spc*512-100))
  sd=bytearray(spc*512);sd[:32]=entry(b'.          ',0x10,4);sd[32:64]=entry(b'..         ',0x10,2 if fat32 else 0);sd[64:96]=entry(b'FILE    TXT',0x20,6,11);wr(f,cl(4),sd);wr(f,cl(6),b'hello world'+b'\0'*(spc*512-11))
 return n
def check(dst,mb,spc_expected,fat32):
 with open(dst,'rb') as f:
  m=rd(f,0);start=u32(m,454);assert u32(m,458)==mb*2048-start
  bs=rd(f,start);spc=bs[13];assert spc==spc_expected,(spc,spc_expected);assert u32(bs,32)==mb*2048-start
  reserved=u16(bs,14);fat=u32(bs,36) if fat32 else u16(bs,22);root=(u16(bs,17)*32+511)//512;data=reserved+2*fat+root
  fa=rd(f,start+reserved,fat);assert fa==rd(f,start+reserved+fat,fat)
  def fe(c):return (u32 if fat32 else u16)(fa,c*(4 if fat32 else 2))
  def cl(c):return rd(f,start+data+(c-2)*spc,spc)
  def contents(c,n):
   out=b'';seen=set()
   while len(out)<n:
    assert c not in seen;seen.add(c);out+=cl(c);c=fe(c)
   return out[:n]
  r=cl(u32(bs,44)) if fat32 else rd(f,start+reserved+2*fat,root)
  size=u32(r,28);assert contents(u16(r,26),size)==b'A'*(size-100)+b'B'*100
  sub=u16(r,32+26);s=cl(sub);assert u16(s,26)==sub;assert contents(u16(s,64+26),11)==b'hello world'
  assert r[:11]==b'IO      SYS' and s[64:75]==b'FILE    TXT'
  assert r[11]==0x27
  print(f'PASS {mb} MiB / {spc*512} byte clusters / FAT{32 if fat32 else 16}, MBR spans full target, mirrors and file data valid')
harness=r'''
#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdint.h>
typedef unsigned int U;static int src,dst;static U actual,planned;
int xr(U l,U n,unsigned char*b){return pread(src,b,n*512,(off_t)l*512)==n*512;}
int xw(U l,U n,const unsigned char*b){actual+=n;if(actual>planned){fprintf(stderr,"Progress exceeded plan: %u/%u\n",actual,planned);return 0;}int nz=0;for(U i=0;i<n*512;i++)if(b[i]){nz=1;break;}if(!nz)return 1;return pwrite(dst,b,n*512,(off_t)l*512)==n*512;}
void xstage(const char*s,U n,const char*u){(void)s;(void)n;(void)u;}
int xpoll(U p,U n){return 1;}
extern int expand_plan(U,U,U,U),expand_apply(void);extern U expand_work_total(void);extern const char*expand_error(void);
int main(int c,char**v){src=open(v[1],O_RDONLY);dst=open(v[2],O_RDWR|O_CREAT|O_TRUNC,0600);U a=atoi(v[3]),b=atoi(v[4]);ftruncate(dst,(off_t)b*512);if(!expand_plan(a,b,16,63)){fprintf(stderr,"%s\n",expand_error());return 1;}planned=expand_work_total();if(!planned||!expand_apply()){fprintf(stderr,"%s\n",expand_error());return 1;}if(actual!=planned){fprintf(stderr,"Progress total mismatch: %u/%u\n",actual,planned);return 1;}printf("PASS: overall progress counted exactly %u/%u verified sectors\n",actual,planned);return 0;}
'''
with tempfile.TemporaryDirectory() as tmp:
 t=Path(tmp);(t/'h.c').write_text(harness)
 subprocess.run(['gcc','-O2','-Wall',str(P/'expand.c'),str(t/'h.c'),'-o',str(t/'test')],check=True)
 for old,new,spc,want,f32 in [(500,1000,16,32,False),(500,1000,32,32,False),(128,256,1,1,True)]:
  a=t/'a.img';b=t/'b.img';n=make(a,old,spc,f32)
  subprocess.run([str(t/'test'),str(a),str(b),str(n),str(new*2048)],check=True)
  check(b,new,want,f32);a.unlink();b.unlink()
