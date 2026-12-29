"""Verify source/destination dropdown indexing and image clone dispatch."""
from pathlib import Path
import subprocess,tempfile
s=Path(__file__).with_name('gui.c').read_text()
f=s[s.index('static I sourceisfile('):s.index('static void info(')]
a=s.index('static I targetselected(void){')
f+=s[a:s.index('static void disklabel',a)]
a=s.index('static void clone_image(void){')
f+=s[a:s.index('static I A proc(',a)]
h=r'''
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef int I; typedef unsigned U;typedef int H;
static int nd=2,nopt=2,combo=1,targetcombo=2,edit=3,srcidx=0,dstidx=1,hasfile=0,browseok=0,called=0;
#define CB_GETCURSEL 0x147
static I SendMessageA(H h,U m,U w,I l){return h==combo?srcidx:dstidx;}
static void GetWindowTextA(H h,char*p,U n){strcpy(p,hasfile?"C:\\Desktop\\image.img":"");}
static I browse(I open){assert(open==1);return browseok;}
static void operation(I m){assert(m==2);called++;}
'''
t=r'''
int main(void){
 assert(sourceisfile()&&selected()==-1&&targetselected()==1);
 srcidx=1;assert(!sourceisfile()&&selected()==0);
 srcidx=2;assert(!sourceisfile()&&selected()==1);
 srcidx=3;assert(selected()==-1&&opt_selected()==0);
 srcidx=4;assert(selected()==-1&&opt_selected()==1);
 srcidx=5;assert(selected()==-1&&opt_selected()==-1);
 srcidx=-1;assert(selected()==-1&&!sourceisfile()&&opt_selected()==-1);
 dstidx=0;assert(targetselected()==0);dstidx=-1;assert(targetselected()==-1);
 clone_image();assert(called==0);
 browseok=1;clone_image();assert(called==1);
 hasfile=1;browseok=0;clone_image();assert(called==2);
 puts("PASS: image source, physical source offsets, independent target, file clone routes to mode 2");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d);(p/'test.c').write_text(h+f+t)
 subprocess.run(['gcc',str(p/'test.c'),'-o',str(p/'test')],check=True)
 subprocess.run([str(p/'test')],check=True)
