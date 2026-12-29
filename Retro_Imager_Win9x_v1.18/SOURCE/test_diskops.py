"""Host-only verification of format and smart-copy callbacks, using sparse test images."""
import ctypes as C, pathlib, struct, subprocess, tempfile
P=pathlib.Path(__file__).parent
U=C.c_uint; I=C.c_int; B=C.c_ubyte
harness=r'''
#include <unistd.h>
#include <fcntl.h>
#include <stdint.h>
static int src=-1,dst=-1;static unsigned writes;
void setup(int a,int b){src=a;dst=b;writes=0;}
unsigned count(void){return writes;}
int xr(unsigned l,unsigned n,unsigned char*b){return pread(src,b,n*512,(off_t)l*512)==n*512;}
int xw(unsigned l,unsigned n,const unsigned char*b){writes+=n;return pwrite(dst,b,n*512,(off_t)l*512)==n*512;}
int xpoll(unsigned p,unsigned n){return 1;}
void xstage(const char*a,unsigned n,const char*b){}
'''
def rd(f,l,n=1):f.seek(l*512);return f.read(n*512)
def wr(f,l,b):f.seek(l*512);f.write(b);f.flush()
def u16(b,o):return struct.unpack_from('<H',b,o)[0]
def u32(b,o):return struct.unpack_from('<I',b,o)[0]
with tempfile.TemporaryDirectory() as td:
 t=pathlib.Path(td);(t/'h.c').write_text(harness)
 subprocess.run(['gcc','-O2','-shared','-fPIC',str(P/'diskops.c'),str(t/'h.c'),'-o',str(t/'ops.so')],check=True)
 lib=C.CDLL(str(t/'ops.so'));lib.diskops_error.restype=C.c_char_p
 def ok(x):assert x,lib.diskops_error()
 for fat32,size in [(False,32*2048),(True,128*2048)]:
  with open(t/'src','w+b',buffering=0) as src,open(t/'dst','w+b',buffering=0) as dst:
   src.truncate(size*512);dst.truncate(size*512)
   lib.setup(-1,src.fileno())
   ok(lib.format_plan(size,0,32 if fat32 else 16,16,63));ok(lib.format_apply(0x12345678))
   assert lib.count()==lib.format_work()
   m=rd(src,0);assert m[510:]==b'\x55\xaa';assert m[450]==(12 if fat32 else 14)
   st=u32(m,454);total=u32(m,458);assert st==63 and total+st==size
   b=rd(src,st);assert u16(b,11)==512 and b[510:]==b'\x55\xaa'
   res=u16(b,14);spc=b[13];fat=u32(b,36) if fat32 else u16(b,22);roots=(u16(b,17)*32+511)//512
   f1=bytearray(rd(src,st+res,fat));assert f1==rd(src,st+res+fat,fat)
   data=st+res+2*fat+roots;clusters=(total-res-2*fat-roots)//spc
   assert (65525<=clusters if fat32 else 4085<=clusters<=65518)
   if fat32:
    assert rd(src,st+6)==b and u32(rd(src,st+1),488)==clusters-1
    assert u32(f1,8)==0x0fffffff
   # Place a known allocated test cluster and data in a free cluster.
   used=5;free=6;struct.pack_into('<I' if fat32 else '<H',f1,used*(4 if fat32 else 2),0x0fffffff if fat32 else 0xffff)
   wr(src,st+res,f1);wr(src,st+res+fat,f1)
   used_lba=data+(used-2)*spc;free_lba=data+(free-2)*spc
   wr(src,used_lba,b'U'*spc*512);wr(src,free_lba,b'S'*spc*512);wr(dst,free_lba,b'D'*spc*512)
   lib.setup(src.fileno(),dst.fileno());ok(lib.smart_plan(size));ok(lib.smart_apply())
   assert lib.count()==lib.smart_work() and lib.count()<size
   assert rd(dst,0)==m and rd(dst,st)==b and rd(dst,used_lba,spc)==b'U'*spc*512
   assert rd(dst,free_lba,spc)==b'D'*spc*512
   assert rd(dst,st+res,fat)==f1==rd(dst,st+res+fat,fat)
   print(f'PASS FAT{32 if fat32 else 16}: format, mirror FAT, allocation, skipped free cluster, {lib.count()}/{size} sectors written')
   # A corrupt mirrored FAT must be rejected before writing.
   f1[17]^=1;wr(src,st+res,f1);lib.setup(src.fileno(),dst.fileno())
   assert not lib.smart_plan(size) and lib.count()==0
 print('PASS corrupt mirrored FAT rejected; no writes')
