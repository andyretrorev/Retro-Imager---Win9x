.code32
.text
.globl call16
# cdecl: qt, target, op, drive, lba, count, mapped pointer
call16:
 pushl %ebp
 movl %esp,%ebp
 subl $64,%esp
 pushw 16(%ebp)
 pushw 20(%ebp)
 pushl 24(%ebp)
 pushw 28(%ebp)
 pushl 32(%ebp)
 movl 12(%ebp),%edx
 call *8(%ebp)
 movzwl %ax,%eax
 leave
 ret
