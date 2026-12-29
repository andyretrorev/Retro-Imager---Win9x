import subprocess,struct,pathlib
P=pathlib.Path(__file__).resolve().parent.parent
apis={
'KERNEL32.DLL':'GetModuleHandleA GetProcAddress LoadLibraryA FreeLibrary LoadLibrary16 FreeLibrary16 GetProcAddress16 GetModuleFileNameA GetShortPathNameA GetFileAttributesA SetFilePointer GetVersion SetErrorMode GetDriveTypeA GetLogicalDrives CreateFileA ReadFile WriteFile CloseHandle DeviceIoControl GetLastError GetFileSize FlushFileBuffers DeleteFileA GetTickCount ExitProcess GetVolumeInformationA GetWindowsDirectoryA GetDiskFreeSpaceA CreateEventA WaitForSingleObject Sleep',
'USER32.DLL':'RegisterClassA CreateWindowExA DefWindowProcA ShowWindow UpdateWindow GetMessageA TranslateMessage DispatchMessageA PostQuitMessage SendMessageA SetWindowTextA GetWindowTextA MessageBoxA EnableWindow PeekMessageA LoadCursorA GetSystemMetrics DestroyWindow GetDlgCtrlID SystemParametersInfoA',
'GDI32.DLL':'GetStockObject',
'COMDLG32.DLL':'GetSaveFileNameA GetOpenFileNameA',
'COMCTL32.DLL':'InitCommonControls'
}
ordinals={'LoadLibrary16':35,'FreeLibrary16':36,'GetProcAddress16':37}
def thunk_ref(f):return hex(0x80000000|ordinals[f]) if f in ordinals else 'hint_'+f+'-0x400000'
a=['.section .text',' .code32']
for dll,funcs in apis.items():
 for f in funcs.split(): a+=['.globl '+f, f+':','jmp *iat_'+f]
a+=['.section .idata,"aw"','.balign 4','.globl import_directory','import_directory:']
for i in range(len(apis)): a += [f'.long ilt{i}-0x400000,0,0,dll{i}-0x400000,iat{i}-0x400000']
a+=['.long 0,0,0,0,0','.globl import_end','import_end:']
for i,(dll,funcs) in enumerate(apis.items()):
 a += ['.balign 4',f'ilt{i}:']+[f'.long {thunk_ref(f)}' for f in funcs.split()]+['.long 0',f'iat{i}:']
 for f in funcs.split(): a+=[f'iat_{f}:',f'.long {thunk_ref(f)}']
 a+=['.long 0',f'dll{i}:',f'.asciz "{dll}"']
 for f in funcs.split():
  if f not in ordinals:a+=['.balign 2',f'hint_{f}:','.short 0',f'.asciz "{f}"']
(P/'build/imports.s').write_text('\n'.join(a)+'\n')
(P/'build/gui.ld').write_text('ENTRY(entry)\nSECTIONS { . = 0x401000; .payload : { *(.text*) *(.rodata*) *(.data*) *(.idata*) } .bss : { *(.bss*) *(COMMON) } /DISCARD/ : { *(.eh_frame*) *(.comment*) *(.note*) *(.got*) } }\n')
def run(*args):subprocess.run(args,cwd=P,check=True)
run('gcc','-m32','-march=i386','-Os','-ffreestanding','-fno-pie','-fno-pic','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-Wall','-Wextra','-c','SOURCE/gui.c','-o','build/gui.o')
run('gcc','-m32','-march=i386','-Os','-ffreestanding','-fno-pie','-fno-pic','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-c','SOURCE/expand.c','-o','build/expand.o')
run('gcc','-m32','-march=i386','-Os','-ffreestanding','-fno-pie','-fno-pic','-fno-stack-protector','-fno-asynchronous-unwind-tables','-fno-unwind-tables','-c','SOURCE/diskops.c','-o','build/diskops.o')
run('as','--32','SOURCE/thunk.s','-o','build/thunk.o')
run('as','--32','build/imports.s','-o','build/imports.o')
run('ld','-m','elf_i386','-T','build/gui.ld','-o','build/gui.elf','build/gui.o','build/expand.o','build/diskops.o','build/thunk.o','build/imports.o')
run('objcopy','-O','binary','-j','.payload','build/gui.elf','build/gui.bin')
syms={i.split()[-1]:int(i.split()[0],16) for i in subprocess.check_output(['nm','-n',str(P/'build/gui.elf')],text=True).splitlines() if len(i.split())==3}
bin=(P/'build/gui.bin').read_bytes(); align=lambda a,b:(a+b-1)//b*b
# ELF section bss size/address from objdump
s=subprocess.check_output(['objdump','-h',str(P/'build/gui.elf')],text=True)
for line in s.splitlines():
 x=line.split()
 if len(x)>5 and x[1]=='.bss':end=int(x[3],16)+int(x[2],16)
base=0x400000; size=max(end-base-0x1000,len(bin)); raw=align(len(bin),512); hdr=bytearray(512)
def pack(fmt,at,*v):struct.pack_into('<'+fmt,hdr,at,*v)
hdr[:2]=b'MZ';pack('I',0x3c,0x80);hdr[0x80:0x84]=b'PE\0\0';pack('HHIIIHH',0x84,0x14c,1,0,0,0,224,0x0103)
o=0x98;pack('HBBIIIIII',o,0x10b,1,0,raw,raw,0,syms['entry']-base,0x1000,0x1000)
pack('IIIHHHHHHIIIIHHIIIIII',o+28,base,4096,512,4,0,0,0,4,0,0,align(0x1000+size,4096),512,0,2,0,0x100000,0x1000,0x100000,0x1000,0,16)
pack('II',o+104,syms['import_directory']-base,syms['import_end']-syms['import_directory'])
sec=o+224;hdr[sec:sec+8]=b'.image\0\0';pack('IIIIIIHHI',sec+8,size,0x1000,raw,512,0,0,0,0,0xE0000060)
(P/'build/RETROIMG.EXE').write_bytes(hdr+bin+b'\0'*(raw-len(bin)))
