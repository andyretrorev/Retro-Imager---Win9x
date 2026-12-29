"""Test the exact C safety function using mock BIOS disks; no real disk writes."""
from pathlib import Path
import subprocess,tempfile
s=Path(__file__).with_name('gui.c').read_text().replace('#include "optical.inc"','')
f=s[s.index('static I protected_relation('):s.index('static I targetselected(void);')]
mock=r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef int I;typedef unsigned U;typedef unsigned char B;
struct disk{U sectors,heads,spt,id,edd;};
static struct disk disks[3]; static I nd=3,rels[3],failraw=-1,changes=-1,changed=0;
static B buffer[512],mbr[3][512];
static I diskrelation(struct disk*d,char letter){(void)letter;return rels[d-disks];}
static I raw(struct disk*d,U lba,U n,I wr,B*b){
 I i=d-disks;assert(!wr&&lba==0&&n==1);
 if(i==failraw)return 0;
 memcpy(b,mbr[i],512);
 if(i==changes&&++changed>1)b[0]^=1;
 return 1;
}
static I eq(B*a,B*b,U n){return !memcmp(a,b,n);}
static void reset(void){
 nd=3;failraw=changes=-1;changed=0;
 for(int i=0;i<3;i++){disks[i].sectors=10000*(i+1);disks[i].id=0x80+i;rels[i]=0;memset(mbr[i],i+1,512);}
 rels[0]=1;rels[1]=-1;
}
'''
test=r'''
int main(void){
 reset();assert(protected_relation(1,'C')==0);
 reset();assert(protected_relation(0,'C')==1);
 reset();rels[0]=-1;assert(protected_relation(1,'C')==-1);
 reset();rels[2]=1;assert(protected_relation(1,'C')==-1);
 reset();disks[1].sectors=disks[0].sectors;assert(protected_relation(1,'C')==-1);
 reset();memcpy(mbr[1],mbr[0],512);assert(protected_relation(1,'C')==-1);
 reset();failraw=1;assert(protected_relation(1,'C')==-1);
 reset();changes=1;assert(protected_relation(1,'C')==-1);
 reset();disks[1].id=disks[0].id;assert(protected_relation(1,'C')==-1);
 reset();rels[1]=0;assert(protected_relation(1,'C')==0);
 puts("PASS: unique separate owner accepted; known C: match, duplicate mapping, alias, changed identity and raw read failure blocked");
}
'''
with tempfile.TemporaryDirectory() as d:
    p=Path(d);(p/'test.c').write_text(mock+f+test)
    subprocess.run(['gcc','-Wall','-Wextra',str(p/'test.c'),'-o',str(p/'test')],check=True)
    subprocess.run([str(p/'test')],check=True)
