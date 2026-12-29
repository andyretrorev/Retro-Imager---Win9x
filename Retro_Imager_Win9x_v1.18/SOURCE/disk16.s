.code16
.section .text
.global init,diskio,alloc_fix,free_fix
init:
 movw $1,%ax
 lret
# FAR PASCAL: op, drive, encoded lba/chs, count, mapped far buffer.
# 0 EDD params, 1/2 EDD read/write, 3 CHS geometry,
# 4/5 CHS read/write, 6 non-disk thunk sanity test.
diskio:
 pushw %bp
 movw %sp,%bp
 pushw %ds
 pushw %es
 pushw %bx
 pushw %si
 pushw %di
 subw $80,%sp
 movw $0x0100,-12(%bp)
 movw $0,-16(%bp)
 cmpw $6,18(%bp)
 ja exit
 cmpw $16,10(%bp)
 ja exit
 cmpw $6,18(%bp)
 je sanity
 # AH=08 uses no transfer buffer: test even if conventional allocation fails.
 cmpw $3,18(%bp)
 je geometry
 # EDD support probe also needs no conventional buffer.
 cmpw $0,18(%bp)
 jne allocate
 call resetregs
 movw $0x4100,-60(%bp)
 movw $0x55aa,-72(%bp)
 call runint
 jc exit
 movw $0x0501,-12(%bp)
 cmpw $0xaa55,-72(%bp)
 jne exit
 movw $0x0502,-12(%bp)
 testw $1,-64(%bp)
 jz exit
allocate:
 # Win16 Windows applications must allocate DOS-addressable memory via KERNEL.
 # GlobalDOSAlloc(DWORD bytes), returns DX=real segment, AX=selector.
 pushl $0x4400
 .byte 0x9a
alloc_fix:
 .word 0xffff,0
 testw %ax,%ax
 jnz alloc_ok
 movw $0x0200,-12(%bp)
 jmp exit
alloc_ok:
 movw %dx,-14(%bp)
 movw %ax,-16(%bp)
 movw %dx,%ax
 # align data to an 8 KiB physical boundary, past the DAP.
 shlw $4,%ax
 addw $32,%ax
 negw %ax
 andw $0x1fff,%ax
 addw $32,%ax
 movw %ax,-18(%bp)
 call resetregs
 cmpw $0,18(%bp)
 je query48
 cmpw $4,18(%bp)
 jae chs
 # EDD data packet
 movw -16(%bp),%es
 xorw %di,%di
 movw $0x0010,%es:(%di)
 movw 10(%bp),%ax
 testw %ax,%ax
 jz free
 movw %ax,%es:2(%di)
 movw -18(%bp),%ax
 movw %ax,%es:4(%di)
 movw -14(%bp),%ax
 movw %ax,%es:6(%di)
 movl 12(%bp),%eax
 movl %eax,%es:8(%di)
 movl $0,%es:12(%di)
 movw -14(%bp),%ax
 movw %ax,-52(%bp)
 cmpw $2,18(%bp)
 jne eddread
 call from_caller
 movw $0x4300,-60(%bp)
 jmp eddissue
eddread:
 movw $0x4200,-60(%bp)
eddissue:
 call runint
 jc free
 movw -16(%bp),%es
 movw %es:2,%ax
 movw $0x0503,-12(%bp)
 cmpw 10(%bp),%ax
 jne free
 cmpw $2,18(%bp)
 je success
 jmp to_caller
chs:
 # caller encoded CX in low word, head in next byte
 movw 10(%bp),%ax
 testw %ax,%ax
 jz free
 movw 12(%bp),%ax
 movw %ax,-64(%bp)
 movb 14(%bp),%al
 movb %al,-67(%bp)
 movw -18(%bp),%ax
 movw %ax,-72(%bp)
 movw -14(%bp),%ax
 movw %ax,-54(%bp)
 movw $0x0200,%ax
 cmpw $5,18(%bp)
 jne chsissue
 call from_caller
 movw $0x0300,%ax
chsissue:
 orw 10(%bp),%ax
 movw %ax,-60(%bp)
 call runint
 jc free
 cmpw $5,18(%bp)
 je success
to_caller:
 movw -16(%bp),%ds
 movw -18(%bp),%si
 les 6(%bp),%di
 movw 10(%bp),%cx
 shlw $8,%cx
 cld
 rep movsw
 jmp success
query48:
 movw -16(%bp),%es
 # initialize the whole parameter buffer before INT13/48.
 xorw %di,%di
 xorw %ax,%ax
 movw $15,%cx
 cld
 rep stosw
 movw $30,%es:0
 movw -14(%bp),%ax
 movw %ax,-52(%bp)
 movw $0x4800,-60(%bp)
 call runint
 jc free
 movw -16(%bp),%ds
 xorw %si,%si
 les 6(%bp),%di
 movw $15,%cx
 cld
 rep movsw
 jmp success
geometry:
 call resetregs
 movw $0x0800,-60(%bp)
 call runint
 jc exit
 les 6(%bp),%di
 movw -64(%bp),%ax
 movw %ax,%es:(%di)
 movw -68(%bp),%ax
 movw %ax,%es:2(%di)
 jmp success
sanity:
 les 6(%bp),%di
 movw $0xb105,%es:(%di)
 movw $0x600d,-12(%bp)
 jmp exit
success:
 movw $1,-12(%bp)
free:
 cmpw $0,-16(%bp)
 je exit
 movw -2(%bp),%ds
 movw -4(%bp),%es
 pushw -16(%bp)
 .byte 0x9a
free_fix:
 .word 0xffff,0
exit:
 movw -12(%bp),%ax
 addw $80,%sp
 popw %di
 popw %si
 popw %bx
 popw %es
 popw %ds
 popw %bp
 lret $14
from_caller:
 movw -16(%bp),%es
 lds 6(%bp),%si
 movw -18(%bp),%di
 movw 10(%bp),%cx
 shlw $8,%cx
 cld
 rep movsw
 movw -2(%bp),%ds
 ret
resetregs:
 pushw %ss
 popw %es
 leaw -88(%bp),%di
 xorw %ax,%ax
 movw $25,%cx
 cld
 rep stosw
 movw 16(%bp),%ax
 movw %ax,-68(%bp)
 ret
runint:
 pushw %ss
 popw %es
 leaw -88(%bp),%di
 movw $0x0300,%ax
 movw $0x0113,%bx
 xorw %cx,%cx
 int $0x31
 jc dpmi_bad
 testw $1,-56(%bp)
 jnz bios_bad
 clc
 ret
dpmi_bad:
 andw $0x00ff,%ax
 orw $0x0300,%ax
 movw %ax,-12(%bp)
 stc
 ret
bios_bad:
 movw -60(%bp),%ax
 shrw $8,%ax
 orw $0x0400,%ax
 movw %ax,-12(%bp)
 stc
 ret
