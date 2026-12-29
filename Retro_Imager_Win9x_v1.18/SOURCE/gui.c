typedef unsigned int U; typedef unsigned short W; typedef unsigned char B; typedef int I; typedef void* H; typedef const char* S;
#define A __attribute__((stdcall))
#define API(ret,n,args) extern ret A n args
API(H,LoadLibraryA,(S)); API(I,FreeLibrary,(H)); API(U,LoadLibrary16,(S)); API(void,FreeLibrary16,(U)); API(U,GetProcAddress16,(U,S)); API(H,GetModuleHandleA,(S)); API(H,GetProcAddress,(H,S)); API(U,GetModuleFileNameA,(H,char*,U)); API(U,GetShortPathNameA,(S,char*,U)); API(U,GetFileAttributesA,(S)); API(U,SetFilePointer,(H,I,I*,U)); API(U,GetVersion,(void)); API(U,SetErrorMode,(U)); API(U,GetDriveTypeA,(S)); API(U,GetLogicalDrives,(void)); API(H,CreateFileA,(S,U,U,H,U,U,H)); API(I,ReadFile,(H,H,U,U*,H)); API(I,WriteFile,(H,H,U,U*,H)); API(I,CloseHandle,(H)); API(I,DeviceIoControl,(H,U,H,U,H,U,U*,H)); API(U,GetLastError,(void)); API(U,GetFileSize,(H,U*)); API(I,FlushFileBuffers,(H)); API(I,DeleteFileA,(S)); API(U,GetTickCount,(void)); API(void,ExitProcess,(U)); API(I,GetVolumeInformationA,(S,char*,U,U*,U*,U*,char*,U)); API(U,GetWindowsDirectoryA,(char*,U)); API(I,GetDiskFreeSpaceA,(S,U*,U*,U*,U*));
API(H,CreateEventA,(H,I,I,S)); API(U,WaitForSingleObject,(H,U)); API(void,Sleep,(U));
API(I,SystemParametersInfoA,(U,U,H,U));
API(W,RegisterClassA,(H)); API(H,CreateWindowExA,(U,S,S,U,I,I,I,I,H,H,H,H)); API(I,DefWindowProcA,(H,U,U,I)); API(I,ShowWindow,(H,I)); API(I,UpdateWindow,(H)); API(I,GetMessageA,(H,H,U,U)); API(I,TranslateMessage,(H)); API(I,DispatchMessageA,(H)); API(void,PostQuitMessage,(I)); API(I,SendMessageA,(H,U,U,I)); API(I,SetWindowTextA,(H,S)); API(I,GetWindowTextA,(H,char*,I)); API(I,MessageBoxA,(H,S,S,U)); API(I,EnableWindow,(H,I)); API(I,PeekMessageA,(H,H,U,U,U)); API(H,LoadCursorA,(H,H)); API(I,GetSystemMetrics,(I)); API(I,DestroyWindow,(H)); API(I,GetDlgCtrlID,(H)); API(H,GetStockObject,(I)); API(I,GetSaveFileNameA,(H)); API(I,GetOpenFileNameA,(H)); API(void,InitCommonControls,(void));
#define INVALID ((H)-1)
#define WS_CHILD 0x40000000u
#define VIS 0x10000000u
#define TAB 0x10000u
#define WM_COMMAND 0x111
#define WM_CLOSE 0x10
#define WM_SYSCOMMAND 0x112
#define SC_SCREENSAVE 0xf140
#define SC_MONITORPOWER 0xf170
#define CBN_EDITCHANGE 5
#define EM_LIMITTEXT 0xc5
#define WM_DESTROY 2
#define WM_SETFONT 0x30
#define CB_ADDSTRING 0x143
#define CB_LIMITTEXT 0x141
#define CB_GETLBTEXT 0x148
#define ID_FTP_HOST 203
#define ID_FTP_USER 204
#define ID_FTP_BROWSE 205
#define LB_ADDSTRING 0x180
#define LB_RESETCONTENT 0x184
#define LB_GETCURSEL 0x188
#define LB_GETTEXT 0x189
#define LB_GETTEXTLEN 0x18a
#define LBN_DBLCLK 2
#define CB_GETCURSEL 0x147
#define CB_SETCURSEL 0x14e
#define CB_RESETCONTENT 0x14b
#define CBN_SELCHANGE 1
#define ID_PATH 10
#define ID_DRIVE 11
#define ID_BROWSE 12
#define ID_READ 13
#define ID_VERIFY 14
#define ID_CANCEL 15
#define ID_REFRESH 16
#define ID_WRITE 17
#define ID_EXPAND 18
#define ID_TARGET 19
#define ID_CLONE 20
#define ID_PART 21
#define ID_SMART 22
#define BM_GETCHECK 0xf0
#define MB_ERR 0x10u
#define MB_WARN 0x30u
#define MB_YESNO 4u
#define MB_DEFBUTTON2 0x100u
struct wc {U style; I(A *proc)(H,U,U,I); I extra1,extra2;H inst,icon,cursor,bg; S menu,cls;};
struct msg {H hwnd;U m,w;I l;U time;I x,y;};
struct ofn {U size;H owner,inst;S filter;char *custom;U maxcustom,index;char *file;U maxfile;char *titlefile;U maxtitle;S dir,title;U flags;W off,ext;S defext;I cust;H hook;S templ;};
struct regs {U bx,dx,cx,ax,di,si,flags;};
struct __attribute__((packed)) packet {U lba;W count;U ptr;};
static H targetcombo,clonebtn,partbtn,smartbtn;static I clonesource=-1;
static H inst,win,edit,combo,driveinfo,prog,overallbar,stagelabel,stageprog,stagebar,detail,status,readbtn,verifybtn,cancelbtn,browsebtn,refreshbtn,writebtn,expandbtn;
static H file=INVALID,vxd=INVALID;static I busy,cancel,written,nd,chosen;static char path[260],message[2048];static B buffer[8192],compare[8192],vbr[512],mapbuf[8192+65536];static B* mapped;static U targetproc,segptr;static H qt;static U dll16;static U(A *MapLS)(H);static void(A *UnMapLS)(U);static U(A *GetProc16)(U,S);static void(A *Free16)(U);
struct disk{U sectors,heads,spt,id,edd;};static struct disk disks[16];
extern U call16(H,U,U,U,U,U,U);
extern I expand_plan(U,U,U,U);extern I expand_apply(void);extern S expand_error(void);extern U expand_old_mib(void),expand_new_mib(void),expand_cluster_old(void),expand_cluster_new(void),expand_work_total(void);
extern I smart_plan(U),smart_apply(void),format_plan(U,U,I,U,U),format_apply(U);
extern U smart_work(void),format_work(void),format_size(void);
extern S diskops_error(void);
static void zero(void*p,U n){B*q=p;while(n--)*q++=0;}
static void cp(B*d,const B*s,U n){while(n--)*d++=*s++;}
static char *cat(char*d,S s){while(*d)d++;while((*d++=*s++));return d-1;}
static void num(char*d,U n){char rev[12];I i=0;while(*d)d++;do{rev[i++]='0'+n%10;n/=10;}while(n);while(i)*d++=rev[--i];*d=0;}
static void hex(char*d,U n){while(*d)d++;*d++="0123456789ABCDEF"[(n>>4)&15];*d++="0123456789ABCDEF"[n&15];*d=0;}
static U le16(B*p){return p[0]|((U)p[1]<<8);}static U le32(B*p){return le16(p)|(le16(p+2)<<16);}
static int eq(const B*a,const B*b,U n){while(n--)if(*a++!=*b++)return 0;return 1;}
static H ctl(S c,S t,U ex,U flags,I x,I y,I w,I h,I id){H z=CreateWindowExA(ex,c,t,WS_CHILD|VIS|flags,x,y,w,h,win,(H)id,inst,0);SendMessageA(z,WM_SETFONT,(U)GetStockObject(17),1);return z;}
static I vcall(H v,U code,struct regs *r){U n=0;return DeviceIoControl(v,code,r,sizeof(*r),r,sizeof(*r),&n,0)&&!(r->flags&1);}
static H vopen(void){return CreateFileA("\\\\.\\VWIN32",0,0,0,0,0x04000000,0);}
static I logicalread(H v,U drive,B*b){struct packet p={0,1,(U)b};struct regs r;zero(&r,sizeof(r));r.ax=0x7305;r.bx=(U)&p;r.cx=0xffff;r.dx=drive+1;r.flags=1;if(vcall(v,6,&r))return 1;zero(&r,sizeof(r));r.ax=drive;r.cx=0xffff;r.bx=(U)&p;r.flags=1;return vcall(v,2,&r);}
static I lockdisk(H v,U id,I unlock,I level){struct regs r;zero(&r,sizeof(r));r.ax=0x440d;r.bx=(level<<8)|id;r.cx=unlock?0x086b:0x084b;r.flags=1;return vcall(v,1,&r);}
static char bridgeerr[512];
static H lookup(H k,S a,S b){H p=GetProcAddress(k,a);return p?p:GetProcAddress(k,b);}
static I bridge(void){
 H k=GetModuleHandleA("KERNEL32.DLL");
 U(A *Load16)(S)=LoadLibrary16;
 GetProc16=GetProcAddress16;
 Free16=FreeLibrary16;
 MapLS=(void*)lookup(k,"MAPLS","MapLS");
 UnMapLS=(void*)lookup(k,"UNMAPLS","UnMapLS");
 qt=lookup(k,"QT_Thunk","QT_THUNK");
 bridgeerr[0]=0;
 if(!Load16||!GetProc16||!Free16||!MapLS||!UnMapLS||!qt){
  cat(bridgeerr,"B01: Required KERNEL32 exports missing: ");
  if(!Load16)cat(bridgeerr,"LoadLibrary16 ");
  if(!GetProc16)cat(bridgeerr,"GetProcAddress16 ");
  if(!Free16)cat(bridgeerr,"FreeLibrary16 ");
  if(!MapLS)cat(bridgeerr,"MAPLS ");
  if(!UnMapLS)cat(bridgeerr,"UNMAPLS ");
  if(!qt)cat(bridgeerr,"QT_Thunk ");
  return 0;
 }
 char dir[260];U n=GetModuleFileNameA(inst,dir,260);
 if(!n||n>=248){cat(bridgeerr,"B02: Could not determine program folder.");return 0;}
 while(n&&dir[n-1]!='\\')n--;
 dir[n]=0;cat(dir,"DISK16.DLL");
 if(GetFileAttributesA(dir)==0xffffffffu){cat(bridgeerr,"B03: DISK16.DLL not found. Extract BOTH files together. Expected: ");cat(bridgeerr,dir);return 0;}
 char shortdir[260];U sn=GetShortPathNameA(dir,shortdir,260);
 dll16=Load16(sn&&sn<260?shortdir:dir);
 if(dll16<32){cat(bridgeerr,"B04: Windows rejected the Win16 DLL. LoadLibrary16 error ");num(bridgeerr,dll16);cat(bridgeerr,". File: ");cat(bridgeerr,dir);return 0;}
 targetproc=GetProc16(dll16,"DISKIO");
 if(!targetproc)targetproc=GetProc16(dll16,(S)1);
 if(!targetproc){cat(bridgeerr,"B05: DLL loaded but DiskIO export was not located.");return 0;}
 mapped=(B*)(((U)mapbuf+65535)&0xffff0000u);
 segptr=MapLS(mapped);
 if(!segptr||(segptr&65535)>65536-8192){cat(bridgeerr,"B06: Could not map disk buffer. MapLS returned 0x");hex(bridgeerr,segptr>>24);hex(bridgeerr,segptr>>16);hex(bridgeerr,segptr>>8);hex(bridgeerr,segptr);return 0;}
 return 1;
}
static U lastbios;
static I bio(U op,U id,U lba,U n){lastbios=call16(qt,targetproc,op,id,lba,n,segptr);return lastbios==1;}
static I raw(struct disk*d,U lba,U n,I write,B*b){
 if(!n||n>16||lba>=d->sectors||n>d->sectors-lba)return 0;
 U done=0;
 while(done<n){
  U take=n-done,arg=lba+done,op=write?2:1;
  if(!d->edd){
   if(!d->spt||!d->heads)return 0;
   U sector=arg%d->spt+1,track=arg/d->spt,head=track%d->heads,cyl=track/d->heads;
   if(cyl>1023)return 0;
   U rem=d->spt-sector+1;if(take>rem)take=rem;
   arg=((cyl&255)<<8)|((cyl>>2)&192)|sector|(head<<16);
   op=write?5:4;
  }
  if(write)cp(mapped,b+done*512,take*512);
  if(!bio(op,d->id,arg,take))return 0;
  if(!write)cp(b+done*512,mapped,take*512);
  done+=take;
 }
 return 1;
}
static I intelpart(B t){return t==5||t==15||t==0x85;}
static I fatpart(B t){return t==1||t==4||t==6||t==0x0b||t==0x0c||t==0x0e||t==0x11||t==0x14||t==0x16||t==0x1b||t==0x1c||t==0x1e;}
/* Return 1 for a plausible FAT boot sector with an extended serial, 0
   for not FAT, -1 for FAT-like sectors that have no reliable serial. */
static I fatid(B*b,U*id){
 if(b[510]!=0x55||b[511]!=0xaa||le16(b+11)!=512)return 0;
 U spc=b[13],res=le16(b+14),nf=b[16],root=le16(b+17),
  tot=le16(b+19),fat=le16(b+22);
 if(!tot)tot=le32(b+32);
 if(!spc||spc>128||(spc&(spc-1))||!res||!nf||nf>2||!tot||res>=tot)return 0;
 I f32=!fat;
 if(f32){fat=le32(b+36);if(root||!fat)return 0;}
 else if(!root)return 0;
 U rs=(root*32+511)/512;
 if(rs>=tot-res||fat>(tot-res-rs)/nf)return 0;
 U clusters=(tot-res-rs-fat*nf)/spc;
 if(!clusters||(f32&&clusters<65525)||(!f32&&clusters>=65525))return 0;
 U o=f32?66:38;
 if(b[o]!=0x29&&b[o]!=0x28)return -1;
 *id=le32(b+o+1);
 return 1;
}
static U volserial;
static I havevbr;
/* compare the raw VBR against the logical one or its volume serial */
static I sectorrelation(B*b,B type){
 U id=0;if(havevbr&&eq(b,vbr,512))return 1;
 I f=fatid(b,&id);
 if(f==1)return id==volserial?1:0;
 if(f<0||fatpart(type))return -1;
 return 0;
}
/* Only inspect the SELECTED physical disk. It is unnecessary to enumerate
   or map the other disks merely to establish non-membership. 1 = may be
   same (deny), 0 = definite different FAT volume, -1 = unknown (deny writes). */
static I diskrelation(struct disk*d,char letter){
 if(letter>='a'&&letter<='z')letter-=32;
 if(letter<'C'||letter>'Z')return -1;
 char root[4]={letter,':','\\',0},fs[32],volname[32];U serial=0,flags=0,maxname=0;
 U dt=GetDriveTypeA(root);
 /* Remote paths cannot reside on the selected local BIOS disk. */
 if(dt==4)return 0;
 if(dt!=2&&dt!=3)return -1;
 if(!GetVolumeInformationA(root,volname,sizeof(volname),&serial,&maxname,&flags,fs,sizeof(fs)))return -1;
 if(!(fs[0]=='F'&&fs[1]=='A'&&fs[2]=='T'&&(fs[3]==0||(((fs[3]=='3'&&fs[4]=='2')||(fs[3]=='1'&&(fs[4]=='6'||fs[4]=='2')))&&fs[5]==0))))return -1;
 volserial=serial;
 havevbr=logicalread(vxd,letter-'A',vbr);
 if(!raw(d,0,1,0,buffer))return -1;
 if(havevbr&&eq(buffer,vbr,512))return 1;
 U id=0;I b=fatid(buffer,&id);
 if(b==1)return id==volserial?1:0;
 if(b<0)return -1;
 if(buffer[510]!=0x55||buffer[511]!=0xaa){
  /* A wholly zeroed first sector cannot describe the mounted FAT volume. */
  for(U i=0;i<512;i++)if(buffer[i])return -1;
  return 0;
 }
 U start[4],type[4],size[4];I uncertain=0;
 for(I i=0;i<4;i++){
  B*p=buffer+446+16*i;type[i]=p[4];start[i]=le32(p+8);size[i]=le32(p+12);
  if(!type[i]&&(start[i]||size[i]))uncertain=1;
 }
 for(I i=0;i<4;i++){
  if(!type[i])continue;
  if(!start[i]||!size[i]||start[i]>=d->sectors||size[i]>d->sectors-start[i]){uncertain=1;continue;}
  if(!intelpart(type[i])){
   if(!raw(d,start[i],1,0,buffer)){uncertain=1;continue;}
   I r=sectorrelation(buffer,type[i]);if(r==1)return 1;if(r<0)uncertain=1;
  }else{
   U e=start[i],end=start[i]+size[i];
   for(I k=0;k<128;k++){
    if(e>=end||!raw(d,e,1,0,buffer)||buffer[510]!=0x55||buffer[511]!=0xaa){uncertain=1;break;}
    U a=le32(buffer+454),sz=le32(buffer+458),link=le32(buffer+470);
    B t=buffer[450],next=buffer[466];
    if(t){
     if(!a||!sz||a>=end-e||sz>end-e-a||!raw(d,e+a,1,0,buffer)){uncertain=1;break;}
     I r=sectorrelation(buffer,t);if(r==1)return 1;if(r<0)uncertain=1;
    }
    if(!next&&!link)break;
    if(!intelpart(next)||!link||link>=size[i]||start[i]+link<=e||k==127){uncertain=1;break;}
    e=start[i]+link;
   }
  }
 }
 return uncertain?-1:0;
}
/* A damaged, blank, or non-FAT target may not itself be mappable.
   Do not treat that as a match or simply override the block. Instead
   prove the protected logical volume maps positively to another BIOS
   disk, uniquely, and compare both physical identities. */
static I protected_relation(I target,char letter){
 I r=diskrelation(&disks[target],letter);
 if(r>=0)return r; /* Known matches remain blocked. */
 I owner=-1;
 for(I i=0;i<nd;i++){
  if(i==target)continue;
  if(diskrelation(&disks[i],letter)==1){
   if(owner>=0)return -1; /* duplicate FAT IDs or BIOS aliases */
   owner=i;
  }
 }
 if(owner<0||disks[owner].id==disks[target].id||
    disks[owner].sectors==disks[target].sectors)return -1;
 B a[512],b[512];
 if(!raw(&disks[owner],0,1,0,a)||!raw(&disks[target],0,1,0,b)||eq(a,b,512))return -1;
 /* Recheck the owner and target, in case the drive changed while scanning. */
 if(diskrelation(&disks[owner],letter)!=1)return -1;
 if(diskrelation(&disks[target],letter)==1)return 1;
 if(!raw(&disks[owner],0,1,0,buffer)||!eq(a,buffer,512)||
    !raw(&disks[target],0,1,0,buffer)||!eq(b,buffer,512))return -1;
 return 0;
}
#include "optical.inc"
static I targetselected(void);
/* Source combo item zero is the image file. Physical BIOS source
   items begin at index one; the destination combo stays zero-based. */
static I sourceisfile(void){return SendMessageA(combo,CB_GETCURSEL,0,0)==0;}
static I selected(void){I i=SendMessageA(combo,CB_GETCURSEL,0,0)-1;return i>=0&&i<nd?i:-1;}
static I opt_selected(void){I i=SendMessageA(combo,CB_GETCURSEL,0,0)-1-nd;return i>=0&&i<nopt?i:-1;}
static void info(void){I i=selected();if(opt_selected()>=0){SetWindowTextA(driveinfo,"Optical disc: Read image or FTP Clone; Verify compares local image.");return;}if(sourceisfile()){SetWindowTextA(driveinfo,"Image file source - Browse to choose an existing .IMG.");return;}if(i<0){SetWindowTextA(driveinfo,"No supported BIOS disk detected. See scan diagnostic.");return;}message[0]=0;num(message,disks[i].sectors/2048);cat(message," MiB | ");num(message,disks[i].sectors);cat(message,disks[i].edd?" sectors | LBA":" sectors | CHS (BIOS-visible size)");SetWindowTextA(driveinfo,message);}
static void hexword(char *s,U v){hex(s,v>>8);hex(s,v);}
/* Labels only: enumerate mounted local volumes and compare their FAT
   identity against every detected BIOS disk. Never assume letter order
   follows BIOS order: duplicate identities remain unmapped. */
static char letters[16][96];
static I ambiguous_letter[16];
static void map_drive_letters(void){
 zero(letters,sizeof(letters));zero(ambiguous_letter,sizeof(ambiguous_letter));
 H h=vopen();if(h==INVALID)return;
 vxd=h;
 U previous=SetErrorMode(0x8001u); /* suppress missing-media prompts */
 U mask=GetLogicalDrives();
 for(I l=2;l<26;l++){
  if(!(mask&(1u<<l)))continue;
  char letter=(char)('A'+l),root[4]={letter,':','\\',0};
  U type=GetDriveTypeA(root);if(type!=2&&type!=3)continue;
  I matches[16],count=0;
  for(I d=0;d<nd;d++)if(diskrelation(&disks[d],letter)==1)matches[count++]=d;
  if(count==1){
   I d=matches[0];char part[4]={letter,':',0,0};
   if(letters[d][0])cat(letters[d]," ");
   cat(letters[d],part);
  }else if(count>1){for(I i=0;i<count;i++)ambiguous_letter[matches[i]]=1;}
 }
 SetErrorMode(previous);CloseHandle(vxd);vxd=INVALID;
}
static void add_disk_labels(void){
 map_drive_letters();
 for(I i=0;i<nd;i++){
  char item[160]="BIOS ";hex(item,disks[i].id);cat(item,"h - ");
  if(letters[i][0])cat(item,letters[i]);else cat(item,ambiguous_letter[i]?"letter ambiguous":"letter unknown");
  cat(item," - ");num(item,disks[i].sectors/2048);cat(item,disks[i].edd?" MiB (LBA)":" MiB (CHS)");
  SendMessageA(combo,CB_ADDSTRING,0,(I)item);SendMessageA(targetcombo,CB_ADDSTRING,0,(I)item);
 }
 SendMessageA(targetcombo,CB_ADDSTRING,0,(I)"FTP server (IP address)");
}
static void refresh(void){
 nd=0;nopt=0;SendMessageA(combo,CB_RESETCONTENT,0,0);SendMessageA(targetcombo,CB_RESETCONTENT,0,0);SendMessageA(combo,CB_ADDSTRING,0,(I)"Image file (.IMG)");SendMessageA(combo,CB_SETCURSEL,0,0);
 if(!targetproc||!segptr){add_disk_labels();optic_scan();info();return;}
 char diag[512]="";
 zero(mapped,32);
 U sanity=call16(qt,targetproc,6,0,0,0,segptr);
 if(sanity!=0x600d||le16(mapped)!=0xb105){
  cat(diag,"BIOS bridge argument/buffer test failed. Return 0x");hexword(diag,sanity);
  cat(diag,", marker 0x");hexword(diag,le16(mapped));add_disk_labels();optic_scan();info();
  MessageBoxA(win,diag,"Disk scan diagnostic",MB_ERR);return;
 }
 cat(diag,"Bridge buffer test: PASS.\r\n");
 for(U id=0x80;id<0x90;id++){
  struct disk d={0,0,0,id,0};
  U eddrc=0,chsrg=0,readrc=0,eddsize=0,chsSize=0;
  zero(mapped,32);
  if(bio(0,id,0,0)){
   if(le16(mapped)>=26&&le16(mapped+24)==512&&!le32(mapped+20)&&le32(mapped+16)){
    eddsize=le32(mapped+16);d.edd=1;d.sectors=eddsize;eddrc=1;
   }else eddrc=0x0601;
  }else eddrc=lastbios;
  zero(mapped,32);
  if(bio(3,id,0,0)){
   d.spt=mapped[0]&63;d.heads=mapped[3]+1;U cyl=mapped[1]|((mapped[0]&192)<<2);
   if(d.spt&&d.heads){chsSize=(cyl+1)*d.heads*d.spt;chsrg=1;}
   else chsrg=0x0602;
  }else chsrg=lastbios;
  if(!d.edd&&chsSize){d.sectors=chsSize;d.edd=0;}
  if(d.sectors){
   if(raw(&d,0,1,0,buffer))readrc=1;
   else{
    readrc=lastbios;
    if(d.edd&&chsSize&&chsSize>=eddsize){
     d.edd=0;d.sectors=eddsize;
     if(raw(&d,0,1,0,buffer))readrc=1;else readrc=lastbios;
    }
   }
  }
  if(id<=0x83){cat(diag,"BIOS ");hex(diag,id);cat(diag,"h: EDD ");hexword(diag,eddrc);cat(diag," CHS ");hexword(diag,chsrg);cat(diag," READ ");hexword(diag,readrc);cat(diag,"\r\n");}
  if(readrc!=1)continue;
  disks[nd++]=d;
 }
 SetWindowTextA(status,"Identifying Windows drive letters...");add_disk_labels();optic_scan();
 SendMessageA(combo,CB_SETCURSEL,0,0);SendMessageA(targetcombo,CB_SETCURSEL,(U)-1,0);
 info();SetWindowTextA(status,"Select source and destination. Drive letters shown when matched.");
 if(!nopt){U mask=GetLogicalDrives();for(I l=2;l<26;l++)if(mask&(1u<<l)){char root[4]={'A'+l,':','\\',0};if(GetDriveTypeA(root)==5){SetWindowTextA(status,"Windows CD/DVD found but not exposed by ASPI. Check WNASPI32/APIX drivers.");break;}}}
 if(!nd&&!nopt){cat(diag,"0001 = OK; 02xx = DOS memory; 03xx = DPMI; 04xx = BIOS status; 05xx/06xx = invalid response; READ 0000 = not attempted.");MessageBoxA(win,diag,"Disk scan diagnostic",MB_ERR);}
}
static I browse(I open){
 struct ofn o;char desk[260];I d=selected();zero(&o,sizeof(o));GetWindowTextA(edit,path,260);
 if(!open&&!path[0]&&d>=0){cat(path,"HDD");hex(path,disks[d].id);cat(path,".img");}
 o.size=76;o.owner=win;o.filter="Raw disk images (*.img)\0*.img\0All files (*.*)\0*.*\0\0";
 o.index=1;o.file=path;o.maxfile=260;o.title=open?"Select source HDD image":"Save HDD image as";
 if(open&&!path[0]){U n=GetWindowsDirectoryA(desk,260);if(n&&n<251){cat(desk,"\\Desktop");U a=GetFileAttributesA(desk);if(a!=0xffffffffu&&(a&16))o.dir=desk;}}
 o.flags=0x800|0x8|(open?0x1000:0);o.defext="img";
 if(!(open?GetOpenFileNameA(&o):GetSaveFileNameA(&o)))return 0;
 SetWindowTextA(edit,path);if(open){SendMessageA(combo,CB_SETCURSEL,0,0);info();}return 1;
}
/* Nonpersistent screen-saver setting; restore only if we changed it.
   Optional power-manager API is resolved dynamically for older Win9x. */
static I awake_on,awake_restore;
static U awake_previous;
static U(A *awake_exec)(U);
static void awake_begin(void){
 if(awake_on)return;
 awake_on=1;awake_restore=0;awake_previous=0;
 I active=0;
 if(SystemParametersInfoA(0x10,0,&active,0)&&active){
  if(SystemParametersInfoA(0x11,0,0,0))awake_restore=1;
 }
 H k=GetModuleHandleA("KERNEL32.DLL");
 awake_exec=k?(void*)GetProcAddress(k,"SetThreadExecutionState"):0;
 if(awake_exec)awake_previous=awake_exec(0x80000003u);
}
static void awake_end(void){
 if(!awake_on)return;
 if(awake_restore&&!SystemParametersInfoA(0x11,1,0,0))MessageBoxA(win,"Could not restore the screen saver setting. Please re-enable it in Display Properties.","Screen saver",MB_WARN);
 if(awake_exec&&awake_previous)awake_exec(0x80000000u|awake_previous);
 awake_on=awake_restore=0;awake_previous=0;awake_exec=0;
}
static I optprogress;
static void state(I b){if(b)awake_begin();else awake_end();busy=b;if(b)optprogress=0;EnableWindow(edit,!b);EnableWindow(combo,!b);EnableWindow(readbtn,!b);EnableWindow(verifybtn,!b);EnableWindow(writebtn,!b);EnableWindow(expandbtn,!b);EnableWindow(browsebtn,!b);EnableWindow(refreshbtn,!b);EnableWindow(cancelbtn,b);EnableWindow(targetcombo,!b);EnableWindow(clonebtn,!b);EnableWindow(partbtn,!b);EnableWindow(smartbtn,!b);}
static void pump(void){struct msg m;while(PeekMessageA(&m,0,0,0,1)){TranslateMessage(&m);DispatchMessageA(&m);}}
/* Display monotonically increasing overall work. 100% belongs only to
   successful completion (including image flush / final MBR verification). */
static U expwork,expdone,lastpct,overallpos,overalltotal,stagepos,stagetotal,laststage,lastlba,lastcount,workstart;
static S stageunit="sectors",lbaaction="";
static char stagename[100];
static U percent(U pos,U total){if(!total)return 0;if(pos>=total)return 100;return pos<=0xffffffffu/100?(pos*100)/total:pos/(total/100+1);}
static void bar(H h,U pct){SendMessageA(h,0x402,pct,0);}
static void showoverall(I complete){
 U pct=complete?100:percent(overallpos,overalltotal);if(!complete&&pct==100)pct=99;
 message[0]=0;cat(message,"Overall: ");num(message,pct);cat(message,"%  |  ");
 num(message,overallpos);cat(message," / ");num(message,overalltotal);cat(message,optprogress?" blocks":" sectors");
 U mib=optprogress?512:2048;if(overalltotal>=mib){cat(message,"  |  ");num(message,optprogress&&opt_bsize==2352?overallpos*2352/1048576:overallpos/mib);cat(message," / ");num(message,optprogress&&opt_bsize==2352?overalltotal*2352/1048576:overalltotal/mib);cat(message," MiB");}
 SetWindowTextA(prog,message);bar(overallbar,pct);
}
static void showstage(void){
 U pct=percent(stagepos,stagetotal);
 message[0]=0;cat(message,"Current: ");cat(message,stagename);SetWindowTextA(stagelabel,message);
 message[0]=0;num(message,pct);cat(message,"%  |  ");num(message,stagepos);cat(message," / ");num(message,stagetotal);cat(message," ");cat(message,stageunit);
 SetWindowTextA(stageprog,message);bar(stagebar,pct);
 message[0]=0;
 if(lastcount){cat(message,lbaaction);cat(message," LBA ");num(message,lastlba);cat(message," - ");num(message,lastlba+lastcount-1);}
 else cat(message,"No data sectors processed yet");
 if(workstart&&overallpos){U seconds=(GetTickCount()-workstart)/1000;if(seconds){cat(message,"  |  ");U speed=optprogress?(opt_bsize==2352?overallpos*2352/1024:overallpos*2)/seconds:overallpos/2/seconds;num(message,speed);cat(message," KiB/s avg");if(optprogress&&speed&&overalltotal>=overallpos){cat(message," | ETA ");num(message,(opt_bsize==2352?(overalltotal-overallpos)*2352/1024:(overalltotal-overallpos)*2)/speed);cat(message,"s");}}}
 SetWindowTextA(detail,message);
}
void xstage(S name,U total,S unit){
 U i=0;while(name[i]&&i<sizeof(stagename)-1){stagename[i]=name[i];i++;}stagename[i]=0;
 stagepos=0;stagetotal=total;stageunit=unit;laststage=GetTickCount();
 showstage();
}
static void progress(U pos,U n){overallpos=pos;overalltotal=n;showoverall(0);pump();}
I xr(U sector,U n,B*b){if(clonesource>=0)return raw(&disks[clonesource],sector,n,0,b);U got;I hi=0;if(sector>0x7fffff||n>16||sector+n>0x800000)return 0;U off=sector<<9;if(SetFilePointer(file,(I)off,&hi,0)!=off||hi)return 0;return ReadFile(file,b,n*512,&got,0)&&got==n*512;}
I xw(U sector,U n,const B*b){
 if(cancel)return 0;
 written=1;cp(buffer,b,n*512);
 if(!raw(&disks[chosen],sector,n,1,buffer)||!raw(&disks[chosen],sector,n,0,compare)||!eq(buffer,compare,n*512))return 0;
 lastlba=sector;lastcount=n;lbaaction="Verified target";
 if(expwork){
  U old=expdone;expdone+=n;U pct=percent(expdone,expwork);
  if(pct!=lastpct||expdone/256!=old/256){lastpct=pct;progress(expdone,expwork);}
 }
 return 1;
}
I xpoll(U p,U n){U now=GetTickCount();stagepos=p;stagetotal=n;if(p>=n||n<=64||now-laststage>=200){laststage=now;showstage();}pump();return !cancel;}
static void operation(I mode){I d=mode==2?targetselected():selected(),locks=0,ok=0,created=0,expand=0,smart=0,sys=-1,storage=-1,manual=0;U n,pos=0,hi=0,take,got;S err="Operation failed.";char wd[260];B initial_mbr[512];if(d<0){MessageBoxA(win,mode==2?"Select the RESTORE destination in the lower disk list.":"Select a physical disk.","Retro Imager Win9x",MB_ERR);return;}GetWindowTextA(edit,path,260);if(!path[0]||path[1]!=':'||path[2]!='\\'){MessageBoxA(win,"Enter the image file path, e.g. D:\\BACKUP.IMG.","Retro Imager Win9x",MB_ERR);return;}expand=mode==2&&SendMessageA(expandbtn,BM_GETCHECK,0,0)==1;smart=mode==2&&SendMessageA(smartbtn,BM_GETCHECK,0,0)==1;if(expand&&smart){MessageBoxA(win,"Choose either Expand or Skip free clusters, not both.","Image clone",MB_ERR);return;}state(1);cancel=0;written=0;expwork=0;expdone=0;lastpct=0;chosen=d;overallpos=overalltotal=lastlba=lastcount=workstart=0;showoverall(0);xstage("Preparing",0,"sectors");SetWindowTextA(status,"Checking source, destination and locks...");pump();vxd=vopen();if(vxd==INVALID){err="VWIN32 is unavailable.";goto done;}storage=mode==2?protected_relation(d,path[0]):diskrelation(&disks[d],path[0]);
if(storage==1){err="The selected physical disk matches the image-file volume. Use a DIFFERENT physical disk. No changes made.";goto done;}
U wn=GetWindowsDirectoryA(wd,260);
sys=wn&&wn<260?(mode==2?protected_relation(d,wd[0]):diskrelation(&disks[d],wd[0])):-1;
I boot=mode==2?protected_relation(d,'C'):diskrelation(&disks[d],'C');
I live=(sys==1||boot==1);
if(mode==2&&live){err="Selected disk matches the Windows or C: boot volume. Operation refused for safety.";goto done;}
/* A running system disk may be read but never restored. Require a
   positively different image volume for live reads, and never request
   an exclusive physical lock on the active system disk. */
if(live){
 if(storage!=0){err="Live backup blocked: cannot prove the image is on a separate physical disk.";goto done;}
 message[0]=0;cat(message,"READ-ONLY LIVE SYSTEM DISK ACCESS\r\n\r\nBIOS ");hex(message,disks[d].id);cat(message,"h (");num(message,disks[d].sectors/2048);cat(message," MiB)\r\nImage: ");cat(message,path);
 cat(message,"\r\n\r\nWindows is running on this disk. Files may change during this operation, so the image may be inconsistent. Close all other programs. For a reliable recovery image, back up the disk offline from another boot drive.\r\n\r\nContinue with the live read?");
 if(MessageBoxA(win,message,"Live system disk - read only",MB_WARN|MB_YESNO|MB_DEFBUTTON2)!=6){err="Cancelled. No changes made.";goto done;}
}else if(storage<0||sys<0||boot<0){
 if(mode==2){err="Restore blocked: could not establish selected disk is separate from C:, Windows and image storage. No disk changes made.";goto done;}
 /* Never create an image when the image volume could be on the source. */
 if(mode==1&&storage<0){err="Backup blocked: cannot establish that the image is on a separate physical disk.";goto done;}
 message[0]=0;cat(message,"Automatic volume mapping is inconclusive.\r\n\r\nRead-only access to BIOS ");hex(message,disks[d].id);cat(message,"h (");num(message,disks[d].sectors/2048);cat(message," MiB).\r\nImage: ");cat(message,path);
 cat(message,"\r\n\r\nConfirm the selected disk is a SECONDARY physical disk, and C:, Windows and the image file are all on a DIFFERENT physical disk.\r\nThe program will require an exclusive level-0 lock. Continue?");
 if(MessageBoxA(win,message,"Confirm separate physical disks",MB_WARN|MB_YESNO|MB_DEFBUTTON2)!=6){err="Cancelled. No changes made.";goto done;}
 manual=1;
}

if(mode==2){
 if(cancel||!raw(&disks[d],0,1,0,initial_mbr)){err="Could not confirm destination identity. No writes made.";goto done;}
 manual=1; /* Require an exclusive level-0 lock for restores. */
}
if(mode==1){n=disks[d].sectors;if(n>0x7fffff){err="This Windows version supports single raw images up to 4 GiB minus 512 bytes.";goto done;}}
else{file=CreateFileA(path,0x80000000,1,0,3,0x80,0);if(file==INVALID){err="Cannot open image file.";goto done;}U sz=GetFileSize(file,&hi);if(hi||!sz||sz==0xffffffffu||(sz&511)){err="Invalid raw image size (512-byte sectors required).";goto done;}n=sz/512;if(mode==2&&n>disks[d].sectors){err="Image is larger than the selected target.";goto done;}if(mode==3&&n!=disks[d].sectors){err="Full image and disk sizes differ. Expanded images are verified during restore, not by raw comparison.";goto done;}}
if(expand){SetWindowTextA(status,"Validating the MBR and FAT filesystem before writing...");if(!expand_plan(n,disks[d].sectors,disks[d].heads,disks[d].spt)){err=expand_error();goto done;}}
if(smart){SetWindowTextA(status,"Checking image FAT allocation before writing...");if(!smart_plan(n)){err=diskops_error();goto done;}}
if(mode==2){message[0]=0;cat(message,"WARNING: ALL data on BIOS disk ");hex(message,disks[d].id);cat(message,"h (");num(message,disks[d].sectors/2048);cat(message," MiB) will be overwritten.\r\nImage: ");cat(message,path);cat(message,"\r\n\r\n");if(expand){cat(message,"Resize single FAT partition: ");num(message,expand_old_mib());cat(message," -> ");num(message,expand_new_mib());cat(message," MiB.\r\nCluster size: ");num(message,expand_cluster_old()/1024);cat(message," -> ");num(message,expand_cluster_new()/1024);cat(message," KiB.\r\n");}else cat(message,"Keep original partition sizes; extra space remains unallocated.\r\n");cat(message,"\r\nAre you absolutely sure?");if(MessageBoxA(win,message,"Confirm destructive restore",MB_WARN|MB_YESNO|MB_DEFBUTTON2)!=6){err="Cancelled. No disk changes.";goto done;}}
if(live){/* Explicitly confirmed read-only access; no source lock. */}
else if(lockdisk(vxd,disks[d].id,0,0))locks=1;
else if(manual){err="Level-0 exclusive physical lock unavailable. Close any Explorer windows or files on the secondary disk and retry. No disk changes made.";goto done;}
else for(I lev=1;lev<=3;lev++){if(!lockdisk(vxd,disks[d].id,0,lev)){err="Exclusive physical disk lock unavailable. Close Explorer/windows using that disk and retry. No changes made.";goto done;}locks++;}
if(mode==2){
 if(cancel||!wn||wn>=260||protected_relation(d,path[0])!=0||
    protected_relation(d,wd[0])!=0||protected_relation(d,'C')!=0||
    !raw(&disks[d],0,1,0,buffer)||!eq(buffer,initial_mbr,512)){
  err="Destination safety or identity changed after locking. No disk writes made.";goto done;
 }
}
if(mode==1){file=CreateFileA(path,0x40000000,0,0,1,0x80,0);if(file==INVALID){err="Cannot create image. Existing files are never overwritten.";goto done;}created=1;}
workstart=GetTickCount();
if(smart){
 SetWindowTextA(status,"Cloning allocated FAT clusters from image...");
 expwork=smart_work();expdone=0;lastpct=0;progress(0,expwork);
 if(!smart_apply()){err=diskops_error();goto done;}
 ok=1;goto done;
}
if(expand){
 SetWindowTextA(status,"Restoring and expanding the FAT partition...");
 expwork=expand_work_total();expdone=0;lastpct=0;
 progress(0,expwork);
 if(!expand_apply()){err=expand_error();goto done;}
 ok=1;goto done;
}
SetWindowTextA(status,mode==1?"Reading complete physical disk...":mode==2?"Restoring and verifying written sectors...":"Comparing disk against image...");
progress(0,n);xstage(mode==1?"Reading physical disk":mode==2?"Writing and verifying sectors":"Comparing image and disk",n,"sectors");
while(pos<n){if(cancel){err="Cancelled.";goto done;}take=n-pos;if(take>16)take=16;if(mode==1){if(!raw(&disks[d],pos,take,0,buffer)||!WriteFile(file,buffer,take*512,&got,0)||got!=take*512){err="Disk read or image write failed.";goto done;}}else if(mode==2){if(!xr(pos,take,buffer)||!xw(pos,take,buffer)){err="Restore read/write or verification failed.";goto done;}}else{if(!xr(pos,take,buffer)||!raw(&disks[d],pos,take,0,compare)||!eq(buffer,compare,take*512)){err="Verification mismatch or read error.";goto done;}}lastlba=pos;lastcount=take;lbaaction=mode==2?"Verified target":mode==1?"Read source":"Compared disk";pos+=take;if(!(pos&1023)||pos==n){progress(pos,n);xpoll(pos,n);}else pump();}
if(mode==1){xstage("Flushing image file",1,"step");if(!FlushFileBuffers(file)){err="Image flush failed.";goto done;}xpoll(1,1);}ok=1;
done:if(overalltotal){overallpos=(expand||smart)?expdone:pos;if(!ok){showoverall(0);showstage();}}expwork=0;if(file!=INVALID){CloseHandle(file);file=INVALID;}while(locks){lockdisk(vxd,disks[d].id,1,0);locks--;}if(vxd!=INVALID){CloseHandle(vxd);vxd=INVALID;}if(!ok&&created&&!DeleteFileA(path))err="Incomplete image remains. Do not use it.";state(0);if(ok){overallpos=overalltotal;showoverall(1);xstage("Complete",overalltotal,"sectors");stagepos=overalltotal;showstage();SetWindowTextA(status,mode==1?(live?"Live image saved; consistency not guaranteed.":"Full disk image saved."):mode==2?(expand?"Expanded restore complete. RESTART Windows before accessing disk.":"Restore complete. RESTART Windows before accessing disk."):"Verification successful.");if(mode==2){EnableWindow(readbtn,0);EnableWindow(writebtn,0);EnableWindow(verifybtn,0);EnableWindow(refreshbtn,0);EnableWindow(clonebtn,0);EnableWindow(partbtn,0);MessageBoxA(win,"Restore complete. All written sectors were read back and checked. Restart Windows before accessing the restored drive.","Restore finished",0x40);}}else{SetWindowTextA(status,written?"Restore incomplete. Restart and do not use the target.":err);MessageBoxA(win,err,"Retro Imager Win9x",MB_ERR);}}
/* Clone and partition actions use an independently selected destination.
   They never create or open an image file. */
static I targetselected(void){I i=SendMessageA(targetcombo,CB_GETCURSEL,0,0);return i>=0&&i<nd?i:-1;}
static void disklabel(char*s,I d){cat(s,"BIOS ");hex(s,disks[d].id);cat(s,"h (");num(s,disks[d].sectors/2048);cat(s," MiB)");}
static I sysrel(I d){char wd[260];U n=GetWindowsDirectoryA(wd,260);I a=protected_relation(d,'C'),b=n&&n<260?protected_relation(d,wd[0]):-1;return a==1||b==1?1:a<0||b<0?-1:0;}
static void resetwork(I dest){state(1);cancel=written=0;chosen=dest;expwork=expdone=lastpct=0;overallpos=overalltotal=lastlba=lastcount=workstart=0;showoverall(0);xstage("Preparing",0,"sectors");}
/* Optical output always uses a normal file; never writes to a BIOS disk. */
static char cue_text[8192];
static I optic_browse(I verify){
 struct ofn o;char name[260]="";zero(&o,sizeof(o));
 if(verify)GetWindowTextA(edit,name,sizeof(name));else cat(name,opt_bsize==2352?"disc.bin":"disc.iso");
 o.size=76;o.owner=win;o.filter=verify?"Disc images (*.iso;*.img;*.bin)\0*.iso;*.img;*.bin\0All files (*.*)\0*.*\0\0":opt_bsize==2352?"BIN/CUE disc image (*.bin)\0*.bin\0\0":"ISO disc image (*.iso)\0*.iso\0IMG disc image (*.img)\0*.img\0\0";
 o.index=1;o.file=name;o.maxfile=260;o.title=verify?"Select optical image to verify":"Save optical disc image";
 o.flags=0x800|0x8|(verify?0x1000:0);o.defext=opt_bsize==2352?"bin":"iso";
 if(!(verify?GetOpenFileNameA(&o):GetSaveFileNameA(&o)))return 0;
 SetWindowTextA(edit,name);return 1;
}
static void optic_local(I verify){
 I i=opt_selected(),locked=0,created=0,cue_created=0,ok=0;U n=0,pos=0,got=0,hi=0,bs=2048;S err="Optical imaging failed.";
 char bin[260]="",cue[260]="";H ch=INVALID;
 if(i<0)return;
 resetwork(-1);optprogress=1;
 SetWindowTextA(status,"Checking optical media...");
 n=optic_capacity(i);if(!n){err=optic_error;goto done;}bs=opt_bsize;
 if(!optic_lock(i,1)){err="Unable to lock optical media against removal. No image created.";goto done;}locked=1;
 U locked_n=optic_capacity(i);if(locked_n!=n||bs!=opt_bsize){err="Optical media changed or cannot be read.";goto done;}
 if(n>0xffffffffu/bs){err="Disc exceeds FAT32 single-file limit. Select FTP destination.";goto done;}
 if(!optic_browse(verify)){err="Cancelled.";goto done;}
 GetWindowTextA(edit,path,sizeof(path));
 if(bs==2352&&!verify){
  if(!opt_ext(bin,path,".bin",sizeof(bin))||!opt_ext(cue,path,".cue",sizeof(cue))){err="Invalid BIN/CUE filename.";goto done;}
  path[0]=0;cat(path,bin);SetWindowTextA(edit,path);
  if(GetFileAttributesA(cue)!=0xffffffffu){err="CUE already exists; choose a different name.";goto done;}
 }
 file=CreateFileA(path,verify?0x80000000u:0x40000000u,verify?1:0,0,verify?3:1,0x80,0);
 if(file==INVALID){err=verify?"Cannot open optical image.":"Cannot create image; existing files are never overwritten.";goto done;}
 if(verify){U size=GetFileSize(file,&hi);if(hi||size!=n*bs){err="Optical image size differs from the disc.";goto done;}}else created=1;
 workstart=GetTickCount();progress(0,n);xstage(verify?"Comparing optical image":"Reading optical disc",n,bs==2352?"2352-byte sectors":"2048-byte blocks");
 SetWindowTextA(status,verify?"Verifying image against optical disc...":bs==2352?"Reading mixed-mode CD to BIN/CUE...":"Reading optical disc to image...");
 while(pos<n){
  if(cancel){err="Optical operation cancelled.";goto done;}
  U take=n-pos,limit=8192/bs;if(take>limit)take=limit;U amount=take*bs;
  if(!optic_read(i,pos,take,buffer)){err="Optical read failed after retries. Disc may be damaged or protected.";goto done;}
  if(verify){if(!ReadFile(file,compare,amount,&got,0)||got!=amount||!eq(buffer,compare,amount)){err="Optical image verification mismatch or read failure.";goto done;}}
  else if(!WriteFile(file,buffer,amount,&got,0)||got!=amount){err="Optical image write failed (check free space).";goto done;}
  lastlba=pos;lastcount=take;lbaaction=verify?"Compared":"Read optical";pos+=take;
  if(!(pos&127)||pos==n){progress(pos,n);xpoll(pos,n);}else pump();
 }
 if(cancel){err="Optical operation cancelled.";goto done;}
 if(!verify&&!FlushFileBuffers(file)){err="Optical image flush failed.";goto done;}
 if(bs==2352&&!verify){
  U size=opt_cue(cue_text,path);ch=CreateFileA(cue,0x40000000u,0,0,1,0x80,0);
  if(ch==INVALID){err="Cannot create CUE file.";goto done;}cue_created=1;
  if(!WriteFile(ch,cue_text,size,&got,0)||got!=size||!FlushFileBuffers(ch)){err="CUE write failed.";goto done;}
 }
 ok=1;
done:
 if(ch!=INVALID)CloseHandle(ch);
 if(file!=INVALID){CloseHandle(file);file=INVALID;}
 if(locked)optic_lock(i,0);
 if(!ok&&cue_created&&!DeleteFileA(cue))err="Incomplete CUE remains; do not use it.";
 if(!ok&&created&&!DeleteFileA(path))err="Incomplete optical image remains; do not use it.";
 state(0);
 if(ok){overallpos=n;showoverall(1);xstage("Complete",n,bs==2352?"2352-byte sectors":"2048-byte blocks");stagepos=n;showstage();SetWindowTextA(status,verify?"Optical image verified byte for byte.":bs==2352?"BIN/CUE pair saved. Keep both files.":"Optical image saved. Use Verify to compare it with the disc.");MessageBoxA(win,verify?"Optical image verified byte for byte.":bs==2352?"BIN and CUE saved. Keep both files together.":"Optical disc image saved.","Optical image",0x40);}
 else{SetWindowTextA(status,err);MessageBoxA(win,err,"Optical image",MB_ERR);}
}
static void restart_required(void){state(0);EnableWindow(readbtn,0);EnableWindow(writebtn,0);EnableWindow(verifybtn,0);EnableWindow(refreshbtn,0);EnableWindow(clonebtn,0);EnableWindow(partbtn,0);EnableWindow(combo,0);EnableWindow(targetcombo,0);}
static void action_finish(I ok,S err,S success){
 expwork=0;clonesource=-1;
 if(ok){overallpos=overalltotal;showoverall(1);xstage("Complete",overalltotal,"sectors");stagepos=overalltotal;showstage();SetWindowTextA(status,success);restart_required();MessageBoxA(win,success,"Disk operation complete",0x40);}
 else{showoverall(0);state(0);SetWindowTextA(status,written?"Destination incomplete. Restart before further disk access.":err);if(written)restart_required();MessageBoxA(win,err,"Retro Imager Win9x",MB_ERR);}
}
static void clone_disk(void){
 I src=selected(),dst=targetselected(),ls=0,ld=0,ok=0,live=-1;S err="Clone failed or cancelled.";
 I expand=SendMessageA(expandbtn,BM_GETCHECK,0,0)==1,smart=SendMessageA(smartbtn,BM_GETCHECK,0,0)==1;U n=0;
 B first[512],other[512];
 if(src<0||dst<0||src==dst){MessageBoxA(win,"Select different SOURCE and DESTINATION physical disks.","Clone",MB_ERR);return;}
 if(expand&&smart){MessageBoxA(win,"Choose either Expand or Skip free clusters, not both.","Clone",MB_ERR);return;}
 resetwork(dst);
 vxd=vopen();if(vxd==INVALID){err="VWIN32 unavailable.";goto done;}
 if(sysrel(dst)!=0){err="Destination matches Windows/C: or mapping is uncertain. Clone blocked.";goto done;}
 live=sysrel(src);
 if(live<0){err="Source Windows mapping is uncertain. Clone blocked.";goto done;}
 if(live&&(smart||expand)){err="Smart clone and expansion require an offline source disk. Uncheck both options for a live C: clone.";goto done;}
 n=disks[src].sectors;
 if(n>disks[dst].sectors){err="Destination is smaller than the source disk.";goto done;}
 if(!raw(&disks[src],0,1,0,first)||!raw(&disks[dst],0,1,0,other)){err="Could not read both disk MBRs.";goto done;}
 if(eq(first,other,512)){err="Source and destination MBRs are identical. These BIOS entries may alias the same disk. Clone refused.";goto done;}
 message[0]=0;cat(message,"SOURCE: ");disklabel(message,src);cat(message,"\r\nDESTINATION: ");disklabel(message,dst);cat(message,"\r\n\r\nALL existing destination data will be overwritten. ");
 if(expand)cat(message,"Expand single FAT partition to fill target.");else if(smart)cat(message,"Skip unused FAT clusters; target free space may contain old data.");else cat(message,"Sector-for-sector clone; extra destination space remains unallocated.");
 if(live)cat(message,"\r\n\r\nWARNING: Windows is running on the source; this is not a consistent snapshot. Close other applications. An offline clone is safer.");
 cat(message,"\r\n\r\nContinue?");
 if(MessageBoxA(win,message,"Confirm destructive direct clone",MB_WARN|MB_YESNO|MB_DEFBUTTON2)!=6){err="Cancelled. Nothing written.";goto done;}
 if(!live){if(!lockdisk(vxd,disks[src].id,0,0)){err="Could not exclusively lock source; close files and retry.";goto done;}ls=1;}
 if(!lockdisk(vxd,disks[dst].id,0,0)){err="Could not exclusively lock destination; close files and retry.";goto done;}ld=1;
 if(sysrel(dst)!=0){err="Destination safety check changed after locking.";goto done;}
 if(!raw(&disks[src],0,1,0,first)||!raw(&disks[dst],0,1,0,other)||eq(first,other,512)){err="Disk identity check failed after locking.";goto done;}
 clonesource=src;
 if(expand){if(!expand_plan(n,disks[dst].sectors,disks[dst].heads,disks[dst].spt)){err=expand_error();goto done;}expwork=expand_work_total();}
 else if(smart){if(!smart_plan(n)){err=diskops_error();goto done;}expwork=smart_work();}
 else expwork=n;
 if(cancel){err="Cancelled. Nothing written.";goto done;}
 workstart=GetTickCount();progress(0,expwork);SetWindowTextA(status,"Cloning directly to destination and verifying writes...");
 if(expand){if(!expand_apply()){err=expand_error();goto done;}}
 else if(smart){if(!smart_apply()){err=diskops_error();goto done;}}
 else{
  xstage("Copying sectors directly",n,"sectors");
  for(U p=1;p<n;){U take=n-p;if(take>16)take=16;if(cancel||!xr(p,take,buffer)||!xw(p,take,buffer)){err="Clone read, write or verification failed.";goto done;}p+=take;if(!(p&1023)||p==n){if(!xpoll(p-1,n))goto done;}else pump();}
  if(!xr(0,1,other)||!eq(first,other,512)){err="Source MBR changed during clone; destination incomplete.";goto done;}
  xstage("Committing MBR",1,"sector");if(!xw(0,1,first)||!xpoll(1,1))goto done;
 }
 ok=1;
done:if(ld)lockdisk(vxd,disks[dst].id,1,0);if(ls)lockdisk(vxd,disks[src].id,1,0);if(vxd!=INVALID){CloseHandle(vxd);vxd=INVALID;}
 action_finish(ok,err,live==1?"Live clone finished (consistency not guaranteed). RESTART Windows before accessing destination.":"Clone complete. All written sectors verified. RESTART Windows before accessing destination.");
}
static H partwin,parttype,partsize;static I partdest;
static H pctl(S c,S t,U ex,U flags,I x,I y,I w,I h,I id){H z=CreateWindowExA(ex,c,t,WS_CHILD|VIS|flags,x,y,w,h,partwin,(H)id,inst,0);SendMessageA(z,WM_SETFONT,(U)GetStockObject(17),1);return z;}
static void partition_action(I d,I type,U mib){
 I lock=0,ok=0;S err="Partition operation failed.";B m[512];
 resetwork(d);vxd=vopen();if(vxd==INVALID){err="VWIN32 unavailable.";goto done;}
 if(sysrel(d)!=0){err="Destination matches Windows/C: or mapping is uncertain. Partitioning refused.";goto done;}
 if(type&&!format_plan(disks[d].sectors,mib,type,disks[d].heads,disks[d].spt)){err=diskops_error();goto done;}
 message[0]=0;cat(message,"DESTINATION: ");disklabel(message,d);cat(message,"\r\n\r\nThis will remove access to ALL existing partitions and data. ");
 if(type){cat(message,"Create and quick-format a single FAT");num(message,type);cat(message," partition of ");num(message,format_size()/2048);cat(message," MiB. No operating system or bootloader is installed.");}
 else cat(message,"Replace the MBR with an empty partition table and no boot code. This is not a secure erase.");
 cat(message,"\r\n\r\nContinue?");
 if(MessageBoxA(win,message,"Confirm destructive partition operation",MB_WARN|MB_YESNO|MB_DEFBUTTON2)!=6){err="Cancelled. Nothing written.";goto done;}
 if(!lockdisk(vxd,disks[d].id,0,0)){err="Could not exclusively lock destination. Close files and retry.";goto done;}lock=1;
 if(sysrel(d)!=0){err="Destination safety check changed after locking.";goto done;}
 expwork=type?format_work():1;workstart=GetTickCount();progress(0,expwork);
 if(type){if(!format_apply(GetTickCount()^disks[d].sectors^0x52455452u)){err=diskops_error();goto done;}}
 else {zero(m,512);m[510]=0x55;m[511]=0xaa;xstage("Clearing MBR",1,"sector");if(!xw(0,1,m))goto done;}
 ok=1;
done:if(lock)lockdisk(vxd,disks[d].id,1,0);if(vxd!=INVALID){CloseHandle(vxd);vxd=INVALID;}action_finish(ok,err,"Partition operation complete. RESTART Windows before accessing destination.");
}
static void closepart(void){H h=partwin;partwin=0;DestroyWindow(h);EnableWindow(win,1);}
static I A partproc(H hwnd,U msg,U w,I l){
 if(msg==WM_CLOSE){closepart();return 0;}
 if(msg==WM_COMMAND){U id=w&65535;
  if(id==103){closepart();return 0;}
  if(id==101){char s[24];U val=0;GetWindowTextA(partsize,s,sizeof(s));for(U i=0;s[i];i++){if(s[i]<'0'||s[i]>'9'||val>32768){MessageBoxA(hwnd,"Enter size in MiB (0 = all available).","Partition",MB_ERR);return 0;}val=val*10+s[i]-'0';}I choice=SendMessageA(parttype,CB_GETCURSEL,0,0);if(choice<0||val>32768){MessageBoxA(hwnd,"Select FAT type and a valid size.","Partition",MB_ERR);return 0;}closepart();partition_action(partdest,choice?32:16,val);return 0;}
  if(id==102){closepart();partition_action(partdest,0,0);return 0;}
 }
 return DefWindowProcA(hwnd,msg,w,l);
}
static void open_partition(void){
 I d=targetselected();if(d<0){MessageBoxA(win,"Select a destination in the lower disk list.","Partition",MB_ERR);return;}
 char desc[512]="";disklabel(desc,d);cat(desc,"\r\n");
 if(!raw(&disks[d],0,1,0,buffer)){cat(desc,"Unable to read MBR.");}
 else if(buffer[510]!=0x55||buffer[511]!=0xaa){cat(desc,"No valid MBR signature.");}
 else {for(U i=0;i<4;i++){B*p=buffer+446+i*16;cat(desc,"Slot ");num(desc,i+1);cat(desc,": ");if(!p[4])cat(desc,"Empty");else{cat(desc,"Type 0x");hex(desc,p[4]);cat(desc," | ");num(desc,le32(p+12)/2048);cat(desc," MiB | LBA ");num(desc,le32(p+8));if(p[0]==0x80)cat(desc," | Active");}cat(desc,"\r\n");}}
 struct wc c;zero(&c,sizeof(c));c.proc=partproc;c.inst=inst;c.cursor=LoadCursorA(0,(H)32512);c.bg=(H)16;c.cls="RetroPartition";RegisterClassA(&c);
 partdest=d;partwin=CreateWindowExA(0,c.cls,"Partition destination",0x00ca0000,(GetSystemMetrics(0)-465)/2,40,465,306,win,0,inst,0);if(!partwin)return;
 pctl("STATIC",desc,0,0,12,12,430,110,0);
 pctl("STATIC","New partition type",0,0,12,130,140,20,0);
 parttype=pctl("COMBOBOX","",0,3|TAB,155,128,275,100,100);SendMessageA(parttype,CB_ADDSTRING,0,(I)"FAT16 (up to 2 GiB)");SendMessageA(parttype,CB_ADDSTRING,0,(I)"FAT32 (up to 32 GiB)");SendMessageA(parttype,CB_SETCURSEL,disks[d].sectors>4194304?1:0,0);
 pctl("STATIC","Size in MiB (0 = full disk)",0,0,12,168,190,20,0);partsize=pctl("EDIT","0",0x200,0x80|TAB,210,164,220,24,104);
 pctl("BUTTON","Create + format",0,TAB,12,215,148,30,101);pctl("BUTTON","Clear MBR",0,TAB,170,215,130,30,102);pctl("BUTTON","Close",0,TAB,310,215,120,30,103);
 EnableWindow(win,0);ShowWindow(partwin,1);UpdateWindow(partwin);
}

/* Optional plain FTP, loaded dynamically so old Windows builds without
   WININET can continue to run local disk operations. */
static H ftpmod,ftpwin,ftp_host,ftp_port,ftp_user,ftp_pass,ftp_name,ftp_pasv,ftp_folder;
static H(A *netopen)(S,U,S,S,U);
static H(A *netconnect)(H,S,W,S,S,U,U,U);
static H(A *ftpopen)(H,S,U,U,U);
static I(A *netwrite)(H,H,U,U*);
static I(A *netclose)(H);
static I(A *netoption)(H,U,H,U);
static I(A *ftprename)(H,S,S);
static I(A *ftpcwd)(H,S);
static I(A *ftppwd)(H,char*,U*);
static I(A *ftpnext)(H,H);
static H(A *ftpfind)(H,S,H,U,U);
struct ftpfinddata{U attrs,time[6],high,low,reserved[2];char name[260],alt[14];};
static I targetisftp(void){return SendMessageA(targetcombo,CB_GETCURSEL,0,0)==nd;}
static I ftp_load(void){
 ftpmod=LoadLibraryA("WININET.DLL");if(!ftpmod)return 0;
 netopen=(void*)GetProcAddress(ftpmod,"InternetOpenA");
 netconnect=(void*)GetProcAddress(ftpmod,"InternetConnectA");
 ftpopen=(void*)GetProcAddress(ftpmod,"FtpOpenFileA");
 netwrite=(void*)GetProcAddress(ftpmod,"InternetWriteFile");
 netclose=(void*)GetProcAddress(ftpmod,"InternetCloseHandle");
 netoption=(void*)GetProcAddress(ftpmod,"InternetSetOptionA");
 ftprename=(void*)GetProcAddress(ftpmod,"FtpRenameFileA");
 ftpcwd=(void*)GetProcAddress(ftpmod,"FtpSetCurrentDirectoryA");
 ftppwd=(void*)GetProcAddress(ftpmod,"FtpGetCurrentDirectoryA");
 ftpnext=(void*)GetProcAddress(ftpmod,"InternetFindNextFileA");
 ftpfind=(void*)GetProcAddress(ftpmod,"FtpFindFirstFileA");
 return netopen&&netconnect&&ftpopen&&netwrite&&netclose&&netoption&&ftprename&&ftpfind;
}
static I ipv4(S s){
 U count=0,digits=0,v=0;for(U i=0;;i++){char c=s[i];if(c>='0'&&c<='9'){if(++digits>3)return 0;v=v*10+c-'0';if(v>255)return 0;}
 else if(c=='.'||!c){if(!digits)return 0;count++;if(!c)return count==4;if(count>=4)return 0;digits=v=0;}else return 0;}
}
static I remotename(S s){
 U n=0;for(;s[n];n++){char c=s[n];if(n>=200||c<32||c=='*'||c=='?'||c=='\\'||c==':')return 0;}
 return n&&s[n-1]!='/'&&s[n-1]!='.';
}
static I ftp_size(H sess,S path,U h,U l){
 struct ftpfinddata d;zero(&d,sizeof(d));H f=ftpfind(sess,path,&d,0x80000000u,0);
 if(!f)return 0;
 netclose(f);return !(d.attrs&16)&&d.high==h&&d.low==l;
}
/* Local MRU: only successful FTP destinations; no passwords or image paths.
   Store after closing source/FTP handles, never during a live disk capture. */
#define FTP_HISTORY_MAX 10
#define FTP_HISTORY_MAGIC 0x31485046u
struct ftp_profile {char host[64],user[128];};
struct ftp_history {U magic,count;struct ftp_profile items[FTP_HISTORY_MAX];};
static struct ftp_history ftp_history;
static I history_loaded;
static I same_text(S a,S b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static I bounded_text(S s,U n){for(U i=0;i<n;i++)if(!s[i])return 1;return 0;}
static void history_reset(void){zero(&ftp_history,sizeof(ftp_history));ftp_history.magic=FTP_HISTORY_MAGIC;}
static I history_valid(void){
 if(ftp_history.magic!=FTP_HISTORY_MAGIC||ftp_history.count>FTP_HISTORY_MAX)return 0;
 for(U i=0;i<ftp_history.count;i++){
  struct ftp_profile *p=&ftp_history.items[i];
  if(!bounded_text(p->host,sizeof(p->host))||!bounded_text(p->user,sizeof(p->user))||!ipv4(p->host)||!p->user[0])return 0;
 }
 return 1;
}
static void history_add(S host,S user){
 if(!bounded_text(host,64)||!bounded_text(user,128)||!ipv4(host))return;
 if(!user[0])user="anonymous";
 U i;for(i=0;i<ftp_history.count;i++)if(same_text(ftp_history.items[i].host,host)&&same_text(ftp_history.items[i].user,user))break;
 if(i==ftp_history.count){if(ftp_history.count<FTP_HISTORY_MAX)ftp_history.count++;else i=FTP_HISTORY_MAX-1;}
 while(i){ftp_history.items[i]=ftp_history.items[i-1];i--;}
 zero(&ftp_history.items[0],sizeof(ftp_history.items[0]));
 cat(ftp_history.items[0].host,host);cat(ftp_history.items[0].user,user);
}
static S history_user(S host){
 for(U i=0;i<ftp_history.count;i++)if(same_text(ftp_history.items[i].host,host))return ftp_history.items[i].user;
 return 0;
}
static I history_path(char *p){
 U n=GetWindowsDirectoryA(p,260);if(!n||n>=245)return 0;
 if(p[n-1]!='\\')cat(p,"\\");
 cat(p,"RETROFTP.DAT");return 1;
}
static void history_load(void){
 if(history_loaded)return;
 history_loaded=1;history_reset();
 char p[260];if(!history_path(p))return;
 H h=CreateFileA(p,0x80000000u,1,0,3,0x80,0);if(h==INVALID)return;
 U got=0,hi=0;U size=GetFileSize(h,&hi);
 I ok=!hi&&size==sizeof(ftp_history)&&ReadFile(h,&ftp_history,sizeof(ftp_history),&got,0)&&got==sizeof(ftp_history);
 CloseHandle(h);if(!ok||!history_valid())history_reset();
}
static I history_save(S host,S user){
 history_load();history_add(host,user);
 char p[260];if(!history_path(p))return 0;
 H h=CreateFileA(p,0x40000000u,0,0,2,0x80,0);if(h==INVALID)return 0;
 U wrote=0;I ok=WriteFile(h,&ftp_history,sizeof(ftp_history),&wrote,0)&&wrote==sizeof(ftp_history)&&FlushFileBuffers(h);
 CloseHandle(h);return ok;
}
static void history_fill(void){
 history_load();
 for(U i=0;i<ftp_history.count;i++){
  struct ftp_profile *p=&ftp_history.items[i];I hostnew=1,usernew=1;
  for(U j=0;j<i;j++){
   if(same_text(p->host,ftp_history.items[j].host))hostnew=0;
   if(same_text(p->user,ftp_history.items[j].user))usernew=0;
  }
  if(hostnew)SendMessageA(ftp_host,CB_ADDSTRING,0,(I)p->host);
  if(usernew)SendMessageA(ftp_user,CB_ADDSTRING,0,(I)p->user);
 }
 if(ftp_history.count){
  SendMessageA(ftp_host,CB_SETCURSEL,0,0);SendMessageA(ftp_user,CB_SETCURSEL,0,0);
 }else SetWindowTextA(ftp_user,"anonymous");
}
/* Keep the original v1.14-v1.16 MRU file unchanged. Folder preferences
   are a separate, bounded 10-entry MRU associated with server and user. */
#define FTP_FOLDER_MAX 240
#define FTP_FOLDER_MAGIC 0x31444652u
struct folder_entry {char host[64],user[128],folder[FTP_FOLDER_MAX];};
struct folder_history {U magic,count;struct folder_entry items[FTP_HISTORY_MAX];};
static struct folder_history folders;
static I folders_loaded;
static I folder_valid(S folder){
 for(U i=0;i<FTP_FOLDER_MAX;i++){
  B c=(B)folder[i];if(!c)return 1;
  if(c<32||c==127||c=='\\'||c=='*'||c=='?'||c=='"'||c==':')return 0;
 }
 return 0;
}
static I folder_filename_valid(S folder,S name){
 if(!folder_valid(folder)||!remotename(name))return 0;
 if(folder[0])for(U i=0;name[i];i++)if(name[i]=='/')return 0;
 return 1;
}
static I folders_path(char *p){
 U n=GetWindowsDirectoryA(p,260);if(!n||n>=245)return 0;
 if(p[n-1]!='\\')cat(p,"\\");
 cat(p,"RETRODIR.DAT");return 1;
}
static void folders_reset(void){zero(&folders,sizeof(folders));folders.magic=FTP_FOLDER_MAGIC;}
static I folders_valid(void){
 if(folders.magic!=FTP_FOLDER_MAGIC||folders.count>FTP_HISTORY_MAX)return 0;
 for(U i=0;i<folders.count;i++){
  struct folder_entry *e=&folders.items[i];
  if(!bounded_text(e->host,sizeof(e->host))||!ipv4(e->host)||!bounded_text(e->user,sizeof(e->user))||!e->user[0]||!folder_valid(e->folder))return 0;
 }
 return 1;
}
static void folders_load(void){
 if(folders_loaded)return;
 folders_loaded=1;folders_reset();
 char p[260];if(!folders_path(p))return;
 H h=CreateFileA(p,0x80000000u,1,0,3,0x80,0);if(h==INVALID)return;
 U got=0,hi=0,size=GetFileSize(h,&hi);
 I ok=!hi&&size==sizeof(folders)&&ReadFile(h,&folders,sizeof(folders),&got,0)&&got==sizeof(folders);
 CloseHandle(h);if(!ok||!folders_valid())folders_reset();
}
static S folder_get(S host,S user){
 folders_load();if(!user[0])user="anonymous";
 for(U i=0;i<folders.count;i++)if(same_text(folders.items[i].host,host)&&same_text(folders.items[i].user,user))return folders.items[i].folder;
 return "";
}
static I folder_save(S host,S user,S folder){
 folders_load();
 if(!bounded_text(host,64)||!ipv4(host)||!bounded_text(user,128)||!folder_valid(folder))return 0;
 if(!user[0])user="anonymous";
 U i;for(i=0;i<folders.count;i++)if(same_text(folders.items[i].host,host)&&same_text(folders.items[i].user,user))break;
 if(i==folders.count){if(folders.count<FTP_HISTORY_MAX)folders.count++;else i=FTP_HISTORY_MAX-1;}
 while(i){folders.items[i]=folders.items[i-1];i--;}
 zero(&folders.items[0],sizeof(folders.items[0]));
 cat(folders.items[0].host,host);cat(folders.items[0].user,user);cat(folders.items[0].folder,folder);
 char p[260];if(!folders_path(p))return 0;
 H h=CreateFileA(p,0x40000000u,0,0,2,0x80,0);if(h==INVALID)return 0;
 U wrote=0;I ok=WriteFile(h,&folders,sizeof(folders),&wrote,0)&&wrote==sizeof(folders)&&FlushFileBuffers(h);
 CloseHandle(h);return ok;
}
static void folder_recall(S host,S user){if(ftp_folder)SetWindowTextA(ftp_folder,folder_get(host,user));}
static void folder_recall_controls(void){
 if(!ftp_host||!ftp_user||!ftp_folder)return;
 char host[64],user[128];GetWindowTextA(ftp_host,host,sizeof(host));GetWindowTextA(ftp_user,user,sizeof(user));
 folder_recall(host,user);
}
static void ftp_upload(S host,W port,S user,char*pass,S folder,S remote,I passive){
 H root=0,sess=0,handle=0;I src=selected(),isfile=sourceisfile(),opt=opt_selected(),optlocked=0,lock=0,live=-1,ok=0,started=0;
 U n=0,bytes=0,high=0,low=0,got=0,timeout=15000,bs=512,cuesize=0;S err="FTP upload failed.";char temp[260]="",errbuf[1600]="",bin[210]="",cue[210]="",cuetemp[260]="";I cue_started=0,bin_final=0;
 if(!folder_filename_valid(folder,remote)){MessageBoxA(win,"Invalid FTP folder or filename.","FTP upload",MB_ERR);zero(pass,128);return;}
 if(!isfile&&src<0&&opt<0){MessageBoxA(win,"Select an image file or physical BIOS source.","FTP upload",MB_ERR);zero(pass,128);return;}
 if(opt<0&&!isfile&&SendMessageA(smartbtn,BM_GETCHECK,0,0)==1){MessageBoxA(win,"FTP streams a standard raw image. Uncheck Skip free FAT clusters for physical FTP backups.","FTP upload",MB_ERR);zero(pass,128);return;}
 resetwork(src);if(opt>=0){
  optprogress=1;SetWindowTextA(status,"Checking optical media...");n=optic_capacity(opt);if(!n){err=optic_error;goto done;}bs=opt_bsize;
  if(!optic_lock(opt,1)){err="Cannot lock optical media against removal.";goto done;}optlocked=1;
  if(optic_capacity(opt)!=n||opt_bsize!=bs){err="Optical media changed or cannot be read.";goto done;}
  if(bs==2352){
   if(!opt_ext(bin,remote,".bin",sizeof(bin))||!opt_ext(cue,remote,".cue",sizeof(cue))){err="Invalid BIN/CUE filename.";goto done;}
   remote=bin;cuesize=opt_cue(cue_text,bin);low=n*2352;high=0;
  }else{low=n<<11;high=n>>21;}
 }else if(isfile){
  GetWindowTextA(edit,path,260);file=CreateFileA(path,0x80000000,1,0,3,0x80,0);
  if(file==INVALID){err="Cannot open local source image.";goto done;}
  bytes=GetFileSize(file,&high);if(high||!bytes||bytes==0xffffffffu){err="Invalid or oversized local file.";goto done;}
  low=bytes;n=bytes/512+(bytes%512!=0);
 }else{
  vxd=vopen();if(vxd==INVALID){err="VWIN32 unavailable.";goto done;}
  live=sysrel(src);n=disks[src].sectors;low=n<<9;high=n>>23;
  if(live!=1){if(!lockdisk(vxd,disks[src].id,0,0)){err="Cannot exclusively lock source disk.";goto done;}lock=1;}
 }
 message[0]=0;cat(message,"Upload to FTP server ");cat(message,host);cat(message,"\r\nDestination folder: ");cat(message,folder[0]?folder:"(FTP login folder)");cat(message,"\r\nRemote file: ");cat(message,remote);if(cuesize){cat(message,"\r\nTrack layout: ");cat(message,cue);}
 if(opt>=0){cat(message,"\r\nSource: ");optic_label(message,opt);}else if(isfile){cat(message,"\r\nLocal file: ");cat(message,path);}else{cat(message,"\r\nSource: ");disklabel(message,src);if(live==1)cat(message,"\r\nWindows is running on the source. Live image consistency is not guaranteed.");}
 cat(message,"\r\n\r\nFTP sends credentials and data without encryption. Use only a trusted network. Choose a NEW remote filename; a server with incomplete directory listings could allow replacement. Continue?");
 if(MessageBoxA(win,message,"Confirm FTP upload",MB_WARN|MB_YESNO|MB_DEFBUTTON2)!=6){err="Cancelled. Nothing uploaded.";goto done;}
 if(!ftp_load()){err="WININET.DLL FTP functions are unavailable.";goto done;}
 SetWindowTextA(status,"Connecting to FTP server...");
 root=netopen("Retro Imager Win9x",1,0,0,0);if(!root){err="Cannot initialise WinINet.";goto done;}
 netoption(root,2,&timeout,4);netoption(root,5,&timeout,4);netoption(root,6,&timeout,4);
 sess=netconnect(root,host,port,user[0]?user:"anonymous",pass,1,passive?0x08000000u:0,0);zero(pass,128);
 if(!sess){err="FTP connection or login failed.";goto done;}
 if(folder[0]){
  SetWindowTextA(status,"Opening FTP destination folder...");
  if(!ftpcwd){err="This WinINet version cannot select an FTP folder.";goto done;}
  if(!ftpcwd(sess,folder)){U code=GetLastError();cat(errbuf,"Cannot open FTP destination folder: ");cat(errbuf,folder);cat(errbuf,"\r\nWinINet error ");num(errbuf,code);cat(errbuf,". Check the folder exists and your FTP user has access. No file uploaded.");err=errbuf;goto done;}
 }
 /* Refuse a known existing destination. Upload to a unique temporary
    name and only attempt the final rename after checking byte length. */
 struct ftpfinddata d;zero(&d,sizeof(d));H f=ftpfind(sess,remote,&d,0x80000000u,0);
 if(f){netclose(f);err="Remote filename already exists. Choose a new name.";goto done;}
 cat(temp,remote);cat(temp,".partial-");num(temp,GetTickCount());
 if(cuesize){
  f=ftpfind(sess,cue,&d,0x80000000u,0);if(f){netclose(f);err="Remote CUE already exists. Choose a new name.";goto done;}
  cat(cuetemp,cue);cat(cuetemp,".partial-");num(cuetemp,GetTickCount());
  f=ftpfind(sess,cuetemp,&d,0x80000000u,0);if(f){netclose(f);err="Temporary CUE name already exists; retry.";goto done;}
 }
 f=ftpfind(sess,temp,&d,0x80000000u,0);if(f){netclose(f);err="Temporary remote name already exists; retry.";goto done;}
 handle=ftpopen(sess,temp,0x40000000u,2,0);
 if(!handle){err="FTP server refused to open destination file.";goto done;}started=1;
 workstart=GetTickCount();progress(0,n);xstage("Uploading image by FTP",n,opt>=0?(bs==2352?"2352-byte sectors":"2048-byte blocks"):"sectors");
 for(U pos=0;pos<n;){
  if(cancel){err="Cancelled; partial remote file may remain.";goto done;}
  U take=n-pos,limit=8192/bs;if(take>limit)take=limit;
  U amount=take*bs;
  if(opt>=0){if(!optic_read(opt,pos,take,buffer)){err="Optical read failed after retries.";goto done;}}else if(isfile){U consumed=pos*512;if(amount>bytes-consumed)amount=bytes-consumed;
   if(!ReadFile(file,buffer,amount,&got,0)||got!=amount){err="Local image read failed.";goto done;}
  }else if(!raw(&disks[src],pos,take,0,buffer)){err="Source BIOS disk read failed.";goto done;}
  U sent=0;while(sent<amount){U w=0;if(!netwrite(handle,buffer+sent,amount-sent,&w)||!w||w>amount-sent){err="FTP data write failed.";goto done;}sent+=w;}
  lastlba=pos;lastcount=take;lbaaction="Uploaded source";pos+=take;
  if(!(pos&255)||pos==n){progress(pos,n);xpoll(pos,n);}else pump();
 }
 if(!netclose(handle)){handle=0;err="FTP upload close failed.";goto done;}handle=0;
 if(cancel){err="Cancelled; partial remote file remains.";goto done;}
 SetWindowTextA(status,"Checking remote file size...");
 if(!ftp_size(sess,temp,high,low)){err="Could not confirm the uploaded file's exact size; temporary file retained.";goto done;}
 f=ftpfind(sess,remote,&d,0x80000000u,0);
 if(f){netclose(f);err="Final remote filename now exists; temporary file retained.";goto done;}
 if(cuesize){
  handle=ftpopen(sess,cuetemp,0x40000000u,2,0);if(!handle){err="Cannot open remote CUE.";goto done;}cue_started=1;
  for(U sent=0;sent<cuesize;){U w=0;if(!netwrite(handle,cue_text+sent,cuesize-sent,&w)||!w||w>cuesize-sent){err="FTP CUE write failed.";goto done;}sent+=w;}
  if(!netclose(handle)){handle=0;err="FTP CUE close failed.";goto done;}handle=0;
  if(!ftp_size(sess,cuetemp,0,cuesize)){err="FTP CUE size verification failed.";goto done;}
  f=ftpfind(sess,cue,&d,0x80000000u,0);if(f){netclose(f);err="Remote CUE now exists; partial files retained.";goto done;}
  f=ftpfind(sess,remote,&d,0x80000000u,0);if(f){netclose(f);err="Remote BIN now exists; partial files retained.";goto done;}
 }
 if(!ftprename(sess,temp,remote)){err="FTP rename failed; temporary file retained.";goto done;}bin_final=1;
 if(cuesize&&!ftprename(sess,cuetemp,cue)){err="BIN saved, but CUE rename failed; CUE temporary file retained. Do not use incomplete pair.";goto done;}
 ok=1;
done:
 zero(pass,128);
 if(handle){netclose(handle);}if(sess){netclose(sess);}if(root){netclose(root);}if(ftpmod){FreeLibrary(ftpmod);ftpmod=0;}
 if(file!=INVALID){CloseHandle(file);file=INVALID;}
 if(optlocked)optic_lock(opt,0);
 if(lock){lockdisk(vxd,disks[src].id,1,0);}if(vxd!=INVALID){CloseHandle(vxd);vxd=INVALID;}
 state(0);
 if(ok){I remembered=history_save(host,user);I folder_remembered=folder_save(host,user,folder);overallpos=overalltotal;showoverall(1);xstage("Complete",n,opt>=0?(bs==2352?"2352-byte sectors":"2048-byte blocks"):"sectors");stagepos=n;showstage();SetWindowTextA(status,"FTP upload complete; remote byte length verified.");message[0]=0;cat(message,"FTP folder: ");cat(message,folder[0]?folder:"(FTP login folder)");cat(message,"\r\nUploaded: ");cat(message,remote);if(cuesize){cat(message,"\r\nUploaded: ");cat(message,cue);}cat(message,"\r\nRemote file size verified. No content hash verification.");if(!remembered||!folder_remembered)cat(message,"\r\nFTP history could not be fully saved to disk; current session only.");MessageBoxA(win,message,"FTP upload complete",0x40);}
 else{SetWindowTextA(status,err);if(err!=errbuf)cat(errbuf,err);if(started){cat(errbuf,bin_final?"\r\nRemote image: ":"\r\nRemote temporary name: ");cat(errbuf,bin_final?remote:temp);}if(cue_started){cat(errbuf,"\r\nTemporary CUE: ");cat(errbuf,cuetemp);}MessageBoxA(win,errbuf,"FTP upload",MB_ERR);}
}
static H fctl(S c,S t,U ex,U flags,I x,I y,I w,I h,I id){H z=CreateWindowExA(ex,c,t,WS_CHILD|VIS|flags,x,y,w,h,ftpwin,(H)id,inst,0);SendMessageA(z,WM_SETFONT,(U)GetStockObject(17),1);return z;}
/* Read-only FTP folder browser: a separate session, no image writes.
   Close each directory enumeration before issuing CWD or PWD again. */
static H fbwin,fbroot,fbsess,fblist,fbpath,fbstatus,fbselect,fbcurrent;
static char fbcurrentpath[1024];
static U ftp_port_value(S port){
 U p=0;for(U i=0;port[i];i++){if(port[i]<'0'||port[i]>'9'||p>6553)return 0;p=p*10+port[i]-'0';}
 return p<=65535?p:0;
}
static I fb_entry(const struct ftpfinddata*d){
 if(!(d->attrs&16)||!bounded_text(d->name,sizeof(d->name))||!d->name[0]||same_text(d->name,".")||same_text(d->name,"..")||!folder_valid(d->name))return 0;
 for(U i=0;d->name[i];i++)if(d->name[i]=='/')return 0;
 return 1;
}
static I fb_path_valid(S p){
 return p[0]=='/'&&folder_valid(p);
}
static H fbctl(S c,S t,U ex,U flags,I x,I y,I w,I h,I id){
 H z=CreateWindowExA(ex,c,t,WS_CHILD|VIS|flags,x,y,w,h,fbwin,(H)id,inst,0);
 SendMessageA(z,WM_SETFONT,(U)GetStockObject(17),1);return z;
}
static void fb_close(void){
 if(fbsess){netclose(fbsess);fbsess=0;}
 if(fbroot){netclose(fbroot);fbroot=0;}
 if(ftpmod){FreeLibrary(ftpmod);ftpmod=0;}
 if(fbwin){H h=fbwin;fbwin=0;EnableWindow(ftpwin,1);DestroyWindow(h);}
 fbcurrentpath[0]=0;
}
static I fb_pwd(void){
 U n=sizeof(fbcurrentpath);zero(fbcurrentpath,sizeof(fbcurrentpath));
 if(!ftppwd(fbsess,fbcurrentpath,&n)||!bounded_text(fbcurrentpath,sizeof(fbcurrentpath))||!fbcurrentpath[0]){
  fbcurrentpath[0]=0;SetWindowTextA(fbpath,"(FTP server did not return the current directory)");EnableWindow(fbcurrent,0);return 0;
 }
 SetWindowTextA(fbpath,fbcurrentpath);EnableWindow(fbcurrent,fb_path_valid(fbcurrentpath));return 1;
}
static void fb_refresh(void){
 SendMessageA(fblist,LB_RESETCONTENT,0,0);
 EnableWindow(fbselect,0);
 SetWindowTextA(fbstatus,"Reading folders...");UpdateWindow(fbwin);
 I havepath=fb_pwd();struct ftpfinddata d;zero(&d,sizeof(d));
 H f=ftpfind(fbsess,0,&d,0x80000000u,0);U count=0,seen=0,err=0;I capped=0;
 if(f){
  for(;;){
   if(fb_entry(&d)){
    I r=SendMessageA(fblist,LB_ADDSTRING,0,(I)d.name);
    if(r<0){capped=1;break;}count++;
   }
   if(++seen>=16384||count>=2048){capped=1;break;}
   zero(&d,sizeof(d));if(!ftpnext(f,&d)){err=GetLastError();break;}
  }
  netclose(f);
 }else err=GetLastError();
 EnableWindow(fbselect,count>0);
 if(!havepath)SetWindowTextA(fbstatus,"Path unavailable; try another folder or cancel to type a path.");
 else if(!fb_path_valid(fbcurrentpath))SetWindowTextA(fbstatus,"Path unsupported or too long; choose a shorter FTP path.");
 else if(capped)SetWindowTextA(fbstatus,"Folder list is truncated; you can select any displayed folder.");
 else if(err&&err!=18&&count==0)SetWindowTextA(fbstatus,"Cannot list subfolders. You may still use the current folder.");
 else if(err&&err!=18)SetWindowTextA(fbstatus,"Partial folder list; some entries may be missing.");
 else if(!count)SetWindowTextA(fbstatus,"No subfolders. Use current to select this folder.");
 else SetWindowTextA(fbstatus,"Double-click to open. Use selected or current to choose.");
}
static I fb_selected(char *name){
 I index=SendMessageA(fblist,LB_GETCURSEL,0,0);if(index<0)return 0;
 I len=SendMessageA(fblist,LB_GETTEXTLEN,(U)index,0);
 if(len<=0||len>=260)return 0;
 if(SendMessageA(fblist,LB_GETTEXT,(U)index,(I)name)<0)return 0;
 return 1;
}
static I fb_move(S folder){
 SetWindowTextA(fbstatus,"Opening folder...");UpdateWindow(fbwin);
 if(!ftpcwd(fbsess,folder)){SetWindowTextA(fbstatus,"Cannot open folder. Check NAS FTP permissions.");return 0;}
 return 1;
}
static void fb_choose(void){
 if(!fb_pwd()||!fb_path_valid(fbcurrentpath)){
  MessageBoxA(fbwin,"The server did not return a usable absolute FTP folder path (maximum 239 characters).","FTP folder browser",MB_ERR);
  fb_refresh();return;
 }
 SetWindowTextA(ftp_folder,fbcurrentpath);fb_close();
}
static I A fbproc(H h,U m,U w,I l){
 if(m==WM_CLOSE){fb_close();return 0;}
 if(m==WM_COMMAND){
  U id=w&65535;char name[260];
  if(id==305)fb_close();
  else if(id==301){if(fb_move(".."))fb_refresh();}
  else if(id==304)fb_choose();
  else if(id==302||id==303||(id==300&&(w>>16)==LBN_DBLCLK)){
   if(!fb_selected(name)){SetWindowTextA(fbstatus,"Click a folder first.");return 0;}
   if(fb_move(name)){if(id==303)fb_choose();else fb_refresh();}
  }
  return 0;
 }
 return DefWindowProcA(h,m,w,l);
}
static void open_folder_browser(void){
 char host[64],port[8],user[128],pass[128],initial[FTP_FOLDER_MAX];U timeout=15000;
 GetWindowTextA(ftp_host,host,sizeof(host));GetWindowTextA(ftp_port,port,sizeof(port));GetWindowTextA(ftp_user,user,sizeof(user));GetWindowTextA(ftp_pass,pass,sizeof(pass));
 GetWindowTextA(ftp_folder,initial,sizeof(initial));
 U p=ftp_port_value(port);if(!ipv4(host)||!p){zero(pass,sizeof(pass));MessageBoxA(ftpwin,"Enter the FTP server IP, port and login before browsing.","FTP folder browser",MB_ERR);return;}
 if(!ftp_load()||!ftpcwd||!ftppwd||!ftpnext){zero(pass,sizeof(pass));fb_close();MessageBoxA(ftpwin,"This WinINet version does not provide FTP folder browsing.","FTP folder browser",MB_ERR);return;}
 struct wc c;zero(&c,sizeof(c));c.proc=fbproc;c.inst=inst;c.cursor=LoadCursorA(0,(H)32512);c.bg=(H)16;c.cls="RetroFTPFolder";RegisterClassA(&c);
 fbwin=CreateWindowExA(0,c.cls,"Browse FTP folders",0x00ca0000,(GetSystemMetrics(0)-474)/2,55,474,360,ftpwin,0,inst,0);
 if(!fbwin){zero(pass,sizeof(pass));fb_close();return;}
 fbctl("STATIC","Current folder",0,0,12,10,100,20,0);fbpath=fbctl("EDIT","",0x200,0x80|0x800|TAB,12,31,442,24,0);
 fblist=fbctl("LISTBOX","",0x200,TAB|0x200000|1|2|0x100,12,63,442,181,300);
 fbstatus=fbctl("STATIC","Connecting to FTP server...",0,0,12,250,442,28,0);
 fbctl("BUTTON","Up",0,TAB,12,282,48,28,301);fbctl("BUTTON","Open",0,TAB,64,282,58,28,302);
 fbselect=fbctl("BUTTON","Use selected",0,TAB,126,282,108,28,303);fbcurrent=fbctl("BUTTON","Use current",0,TAB,238,282,108,28,304);fbctl("BUTTON","Cancel",0,TAB,350,282,104,28,305);
 EnableWindow(fbselect,0);EnableWindow(fbcurrent,0);
 EnableWindow(ftpwin,0);ShowWindow(fbwin,1);UpdateWindow(fbwin);
 fbroot=netopen("Retro Imager Win9x",1,0,0,0);
 if(fbroot){
  netoption(fbroot,2,&timeout,4);netoption(fbroot,5,&timeout,4);netoption(fbroot,6,&timeout,4);
  fbsess=netconnect(fbroot,host,(W)p,user[0]?user:"anonymous",pass,1,SendMessageA(ftp_pasv,BM_GETCHECK,0,0)==1?0x08000000u:0,0);
 }
 zero(pass,sizeof(pass));
 if(!fbsess){fb_close();MessageBoxA(ftpwin,"FTP connection or login failed. Check server IP, port, username and password.","FTP folder browser",MB_ERR);return;}
 I failed=initial[0]&&(!folder_valid(initial)||!ftpcwd(fbsess,initial));
 fb_refresh();
 if(failed)MessageBoxA(fbwin,"The typed or saved folder could not be opened. Browsing starts in the FTP login directory instead.","FTP folder browser",MB_WARN);
}
static void closeftp(void){H h=ftpwin;ftpwin=0;SetWindowTextA(ftp_pass,"");DestroyWindow(h);ftp_host=ftp_user=ftp_folder=ftp_pass=0;EnableWindow(win,1);}
static I A ftpproc(H hwnd,U m,U w,I l){
 if(m==WM_CLOSE){closeftp();return 0;}
 if(m==WM_COMMAND){
  U id=w&65535;if(id==202){closeftp();return 0;}
  if(id==ID_FTP_BROWSE){open_folder_browser();return 0;}
  if(id==ID_FTP_HOST&&(w>>16)==CBN_SELCHANGE){
   I choice=SendMessageA(ftp_host,CB_GETCURSEL,0,0);char host[64];
   if(choice>=0&&SendMessageA(ftp_host,CB_GETLBTEXT,(U)choice,(I)host)>=0){
    S user=history_user(host);if(user)SetWindowTextA(ftp_user,user);
    SetWindowTextA(ftp_pass,"");
    if(user)folder_recall(host,user);else folder_recall_controls();
   }
   return 0;
  }
  if(id==ID_FTP_USER&&(w>>16)==CBN_SELCHANGE){
   I choice=SendMessageA(ftp_user,CB_GETCURSEL,0,0);char host[64],user[128];GetWindowTextA(ftp_host,host,sizeof(host));
   if(choice>=0&&SendMessageA(ftp_user,CB_GETLBTEXT,(U)choice,(I)user)>=0){folder_recall(host,user);SetWindowTextA(ftp_pass,"");}
   return 0;
  }
  if((id==ID_FTP_HOST||id==ID_FTP_USER)&&(w>>16)==CBN_EDITCHANGE){folder_recall_controls();if(ftp_pass)SetWindowTextA(ftp_pass,"");return 0;}
  if(id==201){char host[64],port[8],user[128],pass[128],remote[210],folder[FTP_FOLDER_MAX];U p=0;
   GetWindowTextA(ftp_host,host,sizeof(host));GetWindowTextA(ftp_port,port,sizeof(port));GetWindowTextA(ftp_user,user,sizeof(user));GetWindowTextA(ftp_pass,pass,sizeof(pass));GetWindowTextA(ftp_name,remote,sizeof(remote));GetWindowTextA(ftp_folder,folder,sizeof(folder));
   p=ftp_port_value(port);
   if(!ipv4(host)||!p||p>65535||!folder_filename_valid(folder,remote)){zero(pass,sizeof(pass));MessageBoxA(hwnd,"Enter valid IPv4, port, FTP folder (use /) and filename. With a folder, enter the filename only." ,"FTP settings",MB_ERR);return 0;}
   I pasv=SendMessageA(ftp_pasv,BM_GETCHECK,0,0)==1;closeftp();ftp_upload(host,(W)p,user,pass,folder,remote,pasv);zero(pass,sizeof(pass));return 0;
  }
 }
 return DefWindowProcA(hwnd,m,w,l);
}
static void open_ftp(void){
 if(!sourceisfile()&&selected()<0&&opt_selected()<0){MessageBoxA(win,"Select a source disk, optical drive or image file.","FTP",MB_ERR);return;}
 if(sourceisfile()){char p[260];GetWindowTextA(edit,p,sizeof(p));if(!p[0]&&!browse(1))return;}
 struct wc c;zero(&c,sizeof(c));c.proc=ftpproc;c.inst=inst;c.cursor=LoadCursorA(0,(H)32512);c.bg=(H)16;c.cls="RetroFTP";RegisterClassA(&c);
 ftpwin=CreateWindowExA(0,c.cls,"FTP backup destination",0x00ca0000,(GetSystemMetrics(0)-460)/2,40,460,366,win,0,inst,0);if(!ftpwin)return;
 fctl("STATIC","FTP server IP",0,0,12,12,110,20,0);ftp_host=fctl("COMBOBOX","",0,2|0x40|0x200000|TAB,130,10,210,180,ID_FTP_HOST);SendMessageA(ftp_host,CB_LIMITTEXT,63,0);
 fctl("STATIC","Port",0,0,350,12,40,20,0);ftp_port=fctl("EDIT","21",0x200,0x80|TAB,390,10,48,24,0);
 fctl("STATIC","Username",0,0,12,48,110,20,0);ftp_user=fctl("COMBOBOX","",0,2|0x40|0x200000|TAB,130,46,308,180,ID_FTP_USER);SendMessageA(ftp_user,CB_LIMITTEXT,127,0);
 fctl("STATIC","Password",0,0,12,84,110,20,0);ftp_pass=fctl("EDIT","",0x200,0x80|0x20|TAB,130,82,308,24,0);
 fctl("STATIC","Destination folder",0,0,12,120,115,20,0);ftp_folder=fctl("EDIT","",0x200,0x80|TAB,130,118,224,24,0);SendMessageA(ftp_folder,EM_LIMITTEXT,FTP_FOLDER_MAX-1,0);fctl("BUTTON","Browse...",0,TAB,360,118,78,24,ID_FTP_BROWSE);
 fctl("STATIC","Remote filename",0,0,12,156,110,20,0);ftp_name=fctl("EDIT",opt_selected()>=0?"disc.iso":"backup.img",0x200,0x80|TAB,130,154,308,24,0);SendMessageA(ftp_name,EM_LIMITTEXT,200,0);
 history_fill();folder_recall_controls();
 ftp_pasv=fctl("BUTTON","Passive FTP",0,TAB|3,130,190,160,26,0);SendMessageA(ftp_pasv,0xf1,1,0);
 fctl("STATIC","Plain FTP: trusted LAN only. Folder must already exist.\r\nIP, username and folder remembered; password never saved.",0,0,12,221,422,40,0);
 fctl("BUTTON","Upload",0,TAB,220,275,100,30,201);fctl("BUTTON","Cancel",0,TAB,330,275,108,30,202);
 EnableWindow(win,0);ShowWindow(ftpwin,1);UpdateWindow(ftpwin);
}

static void clone_image(void){
 char p[260];GetWindowTextA(edit,p,sizeof(p));
 if(!p[0]&&!browse(1))return;
 operation(2);
}
static I A proc(H hwnd,U m,U w,I l){
 if(m==WM_COMMAND){I id=w&65535;if(busy){if(id==ID_CANCEL)cancel=1;return 0;}
  if(id==ID_REFRESH)refresh();
  else if(id==ID_DRIVE&&(w>>16)==CBN_SELCHANGE)info();
  else if(id==ID_BROWSE){if(opt_selected()>=0)optic_browse(1);else browse(1);}
  else if(id==ID_READ){if(targetisftp())open_ftp();else if(opt_selected()>=0)optic_local(0);else if(selected()<0)MessageBoxA(win,"Choose a physical BIOS disk as the source, then Read image.","Read",MB_ERR);else if(browse(0))operation(1);}
  else if(id==ID_CLONE){if(targetisftp())open_ftp();else if(opt_selected()>=0)MessageBoxA(win,"Use Read image to save a local optical ISO/IMG, or select FTP as destination. Optical discs cannot be cloned to a BIOS disk.","Optical disc",MB_ERR);else if(sourceisfile())clone_image();else clone_disk();}
  else if(id==ID_PART)open_partition();
  else if(id==ID_WRITE){if(opt_selected()>=0)MessageBoxA(win,"Optical sources are read-only. Use Read image or FTP Clone.","Optical disc",MB_ERR);else if(targetisftp())MessageBoxA(win,"FTP is a backup destination. Click Clone to upload.","FTP",MB_ERR);else clone_image();}
  else if(id==ID_VERIFY){if(opt_selected()>=0)optic_local(1);else if(selected()<0)MessageBoxA(win,"Choose the physical disk to compare in the source list and enter the image path.","Verify",MB_ERR);else operation(3);}
  return 0;
 }
 if(m==WM_CLOSE){if(busy){cancel=1;return 0;}DestroyWindow(hwnd);return 0;}
 if(m==WM_SYSCOMMAND&&busy&&((w&0xfff0)==SC_SCREENSAVE||((w&0xfff0)==SC_MONITORPOWER&&l>=0)))return 0;
 if(m==WM_DESTROY){awake_end();PostQuitMessage(0);return 0;}
 return DefWindowProcA(hwnd,m,w,l);
}
void entry(void){struct wc c;struct msg m;zero(&c,sizeof(c));inst=GetModuleHandleA(0);InitCommonControls();c.proc=proc;c.inst=inst;c.cursor=LoadCursorA(0,(H)32512);c.bg=(H)16;c.cls="RetroHDDImager";if(!RegisterClassA(&c))ExitProcess(1);win=CreateWindowExA(0,c.cls,"Retro Imager Win9x v1.18",0x00ca0000,(GetSystemMetrics(0)-560)/2,10,560,442,0,0,inst,0);if(!win)ExitProcess(1);
ctl("STATIC","HDD / CF / CD / DVD imaging",0,0,16,12,510,18,0);ctl("STATIC","Image file",0,0,16,39,100,18,0);edit=ctl("EDIT","",0x200,0x80|TAB,16,59,440,24,ID_PATH);browsebtn=ctl("BUTTON","Browse...",0,TAB,464,59,68,24,ID_BROWSE);
ctl("STATIC","Clone / read source",0,0,16,96,160,18,0);combo=ctl("COMBOBOX","",0,3|0x200000|TAB,180,92,270,160,ID_DRIVE);refreshbtn=ctl("BUTTON","Refresh",0,TAB,458,92,74,24,ID_REFRESH);
ctl("STATIC","Write destination",0,0,16,128,160,18,0);targetcombo=ctl("COMBOBOX","",0,3|0x200000|TAB,180,124,352,160,ID_TARGET);
driveinfo=ctl("STATIC","",0,0,16,150,516,18,0);
expandbtn=ctl("BUTTON","Expand single FAT partition",0,TAB|3,16,172,265,26,ID_EXPAND);
smartbtn=ctl("BUTTON","Skip free FAT clusters",0,TAB|3,285,172,247,26,ID_SMART);
readbtn=ctl("BUTTON","Read image",0,TAB,16,211,88,30,ID_READ);writebtn=ctl("BUTTON","Restore",0,TAB,110,211,78,30,ID_WRITE);verifybtn=ctl("BUTTON","Verify",0,TAB,194,211,72,30,ID_VERIFY);clonebtn=ctl("BUTTON","Clone",0,TAB,272,211,76,30,ID_CLONE);partbtn=ctl("BUTTON","Partition",0,TAB,354,211,94,30,ID_PART);cancelbtn=ctl("BUTTON","Cancel",0,TAB,454,211,78,30,ID_CANCEL);prog=ctl("STATIC","Overall: 0%  |  0 / 0 sectors",0,0,16,249,516,18,0);overallbar=ctl("msctls_progress32","",0,0,16,268,516,15,0);stagelabel=ctl("STATIC","Current: Ready",0,0,16,290,516,18,0);stageprog=ctl("STATIC","0%  |  0 / 0 sectors",0,0,16,309,516,18,0);stagebar=ctl("msctls_progress32","",0,0,16,328,516,15,0);detail=ctl("STATIC","Sector size: 512 bytes",0,0,16,349,516,18,0);status=ctl("STATIC","Select image file or physical disk as source, then choose destination.",0,0,16,372,516,32,0);state(0);ShowWindow(win,1);UpdateWindow(win);
if(!(GetVersion()&0x80000000u)||!bridge()){SetWindowTextA(status,"Windows 9x physical disk compatibility bridge unavailable.");MessageBoxA(win,bridgeerr[0]?bridgeerr:"B00: This program requires Windows 9x and a compatible disk bridge.","Compatibility bridge - v1.18",MB_ERR);EnableWindow(readbtn,0);EnableWindow(writebtn,0);EnableWindow(verifybtn,0);EnableWindow(refreshbtn,0);EnableWindow(clonebtn,0);EnableWindow(partbtn,0);}else refresh();while(GetMessageA(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageA(&m);}awake_end();if(segptr&&UnMapLS)UnMapLS(segptr);if(dll16>=32&&Free16)Free16(dll16);if(aspimod)FreeLibrary(aspimod);ExitProcess(0);}
