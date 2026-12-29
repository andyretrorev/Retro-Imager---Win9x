/* Offline smart-clone and new single-primary FAT16/FAT32 creation.
   All writes use xw (write followed by readback verification). */
typedef unsigned int U;typedef unsigned char B;typedef int I;
extern I xr(U,U,B*),xw(U,U,const B*),xpoll(U,U);
extern void xstage(const char*,U,const char*);
static B ms[512],bs[512],sc[8192],fa[512],fb[512];
static const char*e;
const char*diskops_error(void){return e?e:"Disk I/O failed or operation cancelled.";}
static I fail(const char*s){e=s;return 0;}
static U rd16(const B*p){return p[0]|((U)p[1]<<8);}
static U rd32(const B*p){return rd16(p)|(rd16(p+2)<<16);}
static void w16(B*p,U v){p[0]=v;p[1]=v>>8;}
static void w32(B*p,U v){w16(p,v);w16(p+2,v>>16);}
static void z(B*p,U n){while(n--)*p++=0;}
static void str(B*p,const char*s,U n){while(n--)*p++=*s++;}
static I same(B*a,B*b,U n){while(n--)if(*a++!=*b++)return 0;return 1;}
static U ceildiv(U n,U d){return n/d+(n%d!=0);}
static U st,tot,res,spc,fat,roots,cl,data,sz,work,fcache,heads,spt;
static I f32;
static I sig(B*b){return b[510]==0x55&&b[511]==0xaa;}
static void mark(B*b){b[510]=0x55;b[511]=0xaa;}
static I getfat(U c,U*v){
 U bytes=f32?4:2,sec=c*bytes/512,off=c*bytes%512;
 if(sec>=fat)return 0;
 if(fcache!=sec){if(!xr(st+res+sec,1,fa))return 0;fcache=sec;}
 *v=f32?rd32(fa+off)&0x0fffffff:rd16(fa+off);return 1;
}
I smart_plan(U size){
 e=0;sz=size;work=0;fcache=0xffffffffu;
 if(!xr(0,1,ms)||!sig(ms))return fail("Smart clone requires a valid MBR.");
 U found=0;B*p=ms+446;
 for(U i=0;i<4;i++){B*q=ms+446+16*i;if(q[4]){p=q;found++;}else if(rd32(q+8)||rd32(q+12))return fail("Invalid empty MBR entry.");}
 if(found!=1)return fail("Smart clone supports one primary FAT16 or FAT32 partition.");
 U type=p[4];if(type!=4&&type!=6&&type!=0x0e&&type!=0x0b&&type!=0x0c)return fail("Smart clone supports FAT16/FAT32 only.");
 st=rd32(p+8);U plen=rd32(p+12);if(!st||st>=size||!plen||plen>size-st||!xr(st,1,bs)||!sig(bs)||rd16(bs+11)!=512)return fail("Invalid source partition.");
 spc=bs[13];res=rd16(bs+14);roots=ceildiv(rd16(bs+17)*32,512);fat=rd16(bs+22);f32=!fat;
 if(f32)fat=rd32(bs+36);tot=rd16(bs+19);if(!tot)tot=rd32(bs+32);
 if(!spc||spc>64||(spc&(spc-1))||!res||!fat||bs[16]!=2||!tot||tot>plen||rd32(bs+28)!=st||res>=tot||fat>(tot-res)/2)return fail("Unsupported FAT layout (requires two FAT copies).");
 if(f32?((type!=0x0b&&type!=0x0c)||roots||(rd16(bs+40)&0x80)||rd16(bs+42)):((type==0x0b||type==0x0c)||!roots))return fail("FAT and MBR types disagree.");
 data=res+2*fat+roots;if(data>=tot)return fail("Invalid FAT data area.");
 cl=(tot-data)/spc;if(f32?(cl<65525||cl>=0x0ffffff0): (cl<4085||cl>65518))return fail("Invalid FAT cluster count.");
 if(fat<ceildiv((cl+2)*(f32?4:2),512))return fail("FAT is too short.");
 xstage("Checking mirrored source FATs",fat,"sector pairs");
 for(U i=0;i<fat;i++){if(!xr(st+res+i,1,fa)||!xr(st+res+fat+i,1,fb)||!same(fa,fb,512))return fail("Source FAT copies differ; run ScanDisk first.");if(!(i&31)&&!xpoll(i,fat))return 0;}
 fcache=0xffffffffu;
 U start=st+data,tail=start+cl*spc;work=start+(size-tail);
 xstage("Counting allocated clusters",cl,"clusters");
 for(U i=0;i<cl;i++){U v;if(!getfat(i+2,&v))return 0;if(v)work+=spc;if(!(i&255)&&!xpoll(i,cl))return 0;}
 if(f32){U root=rd32(bs+44),v;if(root<2||root>=cl+2||!getfat(root,&v)||!v)return fail("Invalid FAT32 root cluster.");}
 return xpoll(cl,cl);
}
U smart_work(void){return work;}
static I copyrange(U start,U count){for(U i=0;i<count;){U n=count-i;if(n>16)n=16;if(!xr(start+i,n,sc)||!xw(start+i,n,sc))return 0;i+=n;if(!xpoll(i,count))return 0;}return 1;}
I smart_apply(void){
 U start=st+data,tail=start+cl*spc;fcache=0xffffffffu;
 xstage("Copying boot and FAT metadata",start-1,"sectors");
 if(!copyrange(1,start-1))return 0;
 xstage("Copying allocated clusters",cl,"clusters");
 for(U i=0;i<cl;i++){
  U v;if(!getfat(i+2,&v))return 0;
  if(v){for(U j=0;j<spc;){U n=spc-j;if(n>16)n=16;if(!xr(start+i*spc+j,n,sc)||!xw(start+i*spc+j,n,sc))return 0;j+=n;}}
  if(!(i&127)&&!xpoll(i,cl))return 0;
 }
 if(!xpoll(cl,cl))return 0;
 xstage("Copying trailing sectors",sz-tail,"sectors");if(!copyrange(tail,sz-tail))return 0;
 xstage("Committing MBR",1,"sector");return xw(0,1,ms)&&xpoll(1,1);
}
static void chs(B*p,U lba){
 if(!heads||!spt){p[0]=0xfe;p[1]=p[2]=0xff;return;}
 U c=lba/(heads*spt);if(c>1023){p[0]=0xfe;p[1]=p[2]=0xff;return;}
 p[0]=lba/spt%heads;p[1]=(lba%spt+1)|((c>>2)&0xc0);p[2]=c;
}
I format_plan(U size,U mib,I type,U h,U s){
 e=0;heads=h;spt=s;f32=type==32;st=(s&&s<=63)?s:63;
 if(size<=st||mib>32768)return fail("Invalid size; supported maximum is 32768 MiB.");
 if(mib&&mib*2048>size-st)return fail("Requested partition will not fit (use 0 for maximum).");
 tot=mib?mib*2048:size-st;
 if(tot>32768u*2048u||(!f32&&tot>4194304u))return fail("FAT16 maximum is 2 GiB; FAT32 maximum here is 32 GiB.");
 res=f32?32:1;roots=f32?0:32;
 if(tot<=res+roots+8)return fail("Partition too small.");
 spc=f32&&tot>=1048576?8:1;
 for(;spc<=64;spc*=2){
  U upper=(tot-res-roots)/spc;
  fat=ceildiv((upper+2)*(f32?4:2),512);
  if(fat>(tot-res-roots)/2)continue;
  data=res+roots+2*fat;cl=(tot-data)/spc;
  if(f32?(cl>=65525&&cl<0x0ffffff0):(cl>=4085&&cl<=65518))break;
  if(f32&&cl<65525)return fail("FAT32 partition too small; choose FAT16 or a larger size.");
 }
 if(spc>64)return fail("Cannot create this FAT size.");
 work=1+res+2*fat+(f32?spc:roots);
 return 1;
}
U format_work(void){return work;} U format_size(void){return tot;}
static I writezeros(U lba,U count){
 z(sc,sizeof(sc));for(U i=0;i<count;){U n=count-i;if(n>16)n=16;if(!xw(lba+i,n,sc))return 0;i+=n;if(!xpoll(i,count))return 0;}return 1;
}
I format_apply(U serial){
 z(ms,512);z(bs,512);
 B*p=ms+446;p[4]=f32?0x0c:0x0e;chs(p+1,st);chs(p+5,st+tot-1);w32(p+8,st);w32(p+12,tot);mark(ms);
 /* Non-system volume: no DOS or Windows boot loader is installed. */
 bs[0]=0xeb;bs[1]=0x58;bs[2]=0x90;str(bs+3,"MSDOS5.0",8);
 w16(bs+11,512);bs[13]=spc;w16(bs+14,res);bs[16]=2;w16(bs+17,f32?0:512);
 if(tot<65536)w16(bs+19,tot);else w32(bs+32,tot);
 bs[21]=0xf8;w16(bs+22,f32?0:fat);w16(bs+24,spt?spt:63);w16(bs+26,heads?heads:255);w32(bs+28,st);
 if(f32){w32(bs+36,fat);w32(bs+44,2);w16(bs+48,1);w16(bs+50,6);}
 U o=f32?64:36;bs[o]=0x80;bs[o+2]=0x29;w32(bs+o+3,serial);str(bs+o+7,"NO NAME    ",11);str(bs+o+18,f32?"FAT32   ":"FAT16   ",8);
 bs[90]=0xeb;bs[91]=0xfe;mark(bs);
 xstage("Writing FAT boot records",res,"sectors");
 for(U i=0;i<res;i++){
  B*q=bs;if(i!=0&&(!f32||i!=6)){
   q=fa;z(fa,512);
   if(f32&&(i==1||i==7)){w32(fa,0x41615252);w32(fa+484,0x61417272);w32(fa+488,cl-1);w32(fa+492,3);mark(fa);}
  }
  if(!xw(st+i,1,q)||!xpoll(i+1,res))return 0;
 }
 xstage("Initialising FAT tables",fat*2,"sectors");
 for(U i=0;i<2;i++){z(sc,8192);if(f32){w32(sc,0x0ffffff8);w32(sc+4,0xffffffff);w32(sc+8,0x0fffffff);}else{w16(sc,0xfff8);w16(sc+2,0xffff);}
  if(!xw(st+res+i*fat,1,sc))return 0;
  if(!writezeros(st+res+i*fat+1,fat-1))return 0;
 }
 xstage("Clearing root directory",f32?spc:roots,"sectors");if(!writezeros(st+res+2*fat,f32?spc:roots))return 0;
 xstage("Committing new partition table",1,"sector");return xw(0,1,ms)&&xpoll(1,1);
}
