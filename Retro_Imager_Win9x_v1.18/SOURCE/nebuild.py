from pathlib import Path
import subprocess,struct
p=Path(__file__).resolve().parent.parent
subprocess.run(['as','--32','src/disk16.s','-o','build/disk16.o'],cwd=p,check=True)
subprocess.run(['objcopy','-O','binary','-j','.text','build/disk16.o','build/disk16.bin'],cwd=p,check=True)
sym={q.split()[-1]:int(q.split()[0],16) for q in subprocess.check_output(['nm',str(p/'build/disk16.o')],text=True).splitlines() if len(q.split())==3}
code=(p/'build/disk16.bin').read_bytes()
ne=bytearray(64);ne[:2]=b'NE';ne[2:4]=bytes([5,1])
def w(at,v):struct.pack_into('<H',ne,at,v)
def d(at,v):struct.pack_into('<I',ne,at,v)
def name(s,ord):return bytes([len(s)])+s+struct.pack('<H',ord)
def align(v):return (v+15)&~15
segtab=64;rsrctab=80;resnames=84
rn=name(b'DISK16',0)+name(b'DISKIO',1)+b'\0'
modtab=resnames+len(rn);imptab=modtab+2;import_names=b"\0\x06KERNEL";enttab=imptab+len(import_names)
relocs=struct.pack("<H",2)+b"".join(struct.pack("<BBHHH",3,1,sym[name],1,ord) for name,ord in [("alloc_fix",184),("free_fix",185)])
entries=bytes([1,1,1])+struct.pack('<H',sym['diskio'])+b'\0'
nonres=name(b'Retro HDD Imager BIOS bridge',0)+b'\0'
stub=bytearray(128);stub[:2]=b'MZ';struct.pack_into('<H',stub,8,4);struct.pack_into('<H',stub,12,0xffff);struct.pack_into('<H',stub,16,0x100);struct.pack_into('<H',stub,0x18,0x40);struct.pack_into('<I',stub,0x3c,len(stub));stub[64:69]=b'\xb8\x00\x4c\xcd\x21'
off=align(len(stub)+enttab+len(entries));dataoff=align(off+len(code)+len(relocs));nonoff=dataoff+16
w(4,enttab);w(6,len(entries));w(12,0x8301);w(14,2);w(16,0);w(18,0);d(20,(1<<16)|sym['init']);d(24,0);w(28,2);w(30,1);w(32,len(nonres));w(34,segtab);w(36,rsrctab);w(38,resnames);w(40,modtab);w(42,imptab);d(44,nonoff);w(48,0);w(50,4);w(52,0);ne[54]=2;ne[55]=0;w(62,0x030a)
tables=struct.pack('<HHHH',off//16,len(code),0x0140,len(code))+struct.pack('<HHHH',dataoff//16,16,0x0041,16)+b'\x00\x00\x00\x00'+rn+struct.pack('<H',1)+import_names+entries
data=stub+ne+tables
data+=b'\0'*(off-len(data))+code+relocs
data+=b'\0'*(dataoff-len(data))+bytes(16)+nonres
struct.pack_into('<HH',data,2,len(data)%512,(len(data)+511)//512)
(p/'build/DISK16.DLL').write_bytes(data)
print('NE DLL',len(data),'bytes, code at',off,'data at',dataoff,'export offset',sym['diskio'])
