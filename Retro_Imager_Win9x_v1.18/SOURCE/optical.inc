/* Win9x optical read-only backend. ASPI uses cdecl, native APIs stdcall.
   2048-byte ISO or 2352-byte BIN/CUE blocks; no decryption or disc writes. */
#define OPT_MAX 16
struct optdrive {B ha,id,lun;char letter;char model[29];};
static struct optdrive optical[OPT_MAX];static I nopt;
static H aspimod;static U (*aspi_support)(void);static U (*aspi_send)(H);
static I (*aspi_translate)(U*,U*);
static B optic_sense;
static S optic_error="No optical disc detected.";
struct __attribute__((packed)) aspi_type {B command,status,ha,flags;U reserved;B id,lun,type,pad;};
struct __attribute__((packed)) aspi_exec {B command;volatile B status;B ha,flags;U reserved;B id,lun;W pad;U len;B* data;B sense_len,cdb_len,ha_status,target_status;H event;B reserved2[20],cdb[16],sense[16];};
typedef char aspi_layout_check[(sizeof(H)==4&&__builtin_offsetof(struct aspi_exec,cdb)==48&&__builtin_offsetof(struct aspi_exec,sense)==64)?1:-1];
static I optic_cmd(struct optdrive*d,B*cdb,B cdb_len,B*data,U len){
 struct aspi_exec r;zero(&r,sizeof(r));optic_sense=0;
 r.command=2;r.ha=d->ha;r.id=d->id;r.lun=d->lun;r.flags=0x40|(len?0x08:0);
 r.len=len;r.data=data;r.sense_len=14;r.cdb_len=cdb_len;cp(r.cdb,cdb,cdb_len);
 r.event=CreateEventA(0,1,0,0);if(!r.event)return 0;
 U ret=aspi_send(&r);
 if(ret==0)WaitForSingleObject(r.event,0xffffffffu);
 /* Never release an async SRB until the manager completes it. */
 if(ret==0)while(!r.status)Sleep(10);
 CloseHandle(r.event);
 optic_sense=r.sense[2]&15;
 return r.status==1&&!r.ha_status&&!r.target_status;
}
static U be32(const B*b){return ((U)b[0]<<24)|((U)b[1]<<16)|((U)b[2]<<8)|b[3];}
static U be16(const B*b){return ((U)b[0]<<8)|b[1];}
static I opt_dvd_profile(U p){return (p>=0x10&&p<=0x1b)||p==0x2a||p==0x2b;}
/* Full CD TOC, one descriptor per track plus lead-out. */
struct opttrack {U lba;B number,control,mode;};
static struct opttrack opt_tracks[99];
static U opt_nt, opt_bsize=2048;
static U opt_toc(const B*b,U len){
 opt_nt=0;U total=be16(b)+2;
 if(total<20||total>len||((total-4)&7)||b[2]!=1||b[3]<1||b[3]>99)return 0;
 U count=b[3],expected=4+8*(count+1);if(total<expected)return 0;
 for(U i=0;i<count;i++){
  const B*t=b+4+i*8;U lba=be32(t+4);
  if(t[2]!=i+1||(!i&&lba)||(i&&lba<=opt_tracks[i-1].lba))return 0;
  opt_tracks[i].lba=lba;opt_tracks[i].number=t[2];opt_tracks[i].control=t[1]&15;opt_tracks[i].mode=0;
 }
 const B*end=b+4+8*count;U blocks=be32(end+4);
 if(end[2]!=0xaa||blocks<=opt_tracks[count-1].lba||blocks>450000)return 0;
 opt_nt=count;return blocks;
}
static void opt_two(char*s,U n){char b[3]={'0'+(n/10)%10,'0'+n%10,0};cat(s,b);}
static S opt_base(S path){S b=path;for(;*path;path++)if(*path=='/'||*path=='\\')b=path+1;return b;}
static I opt_ext(char*out,S in,S ext,U max){
 U i=0,dot=0;for(;in[i];i++){if(i>=max-5||in[i]=='"')return 0;if(in[i]=='/'||in[i]=='\\')dot=0;else if(in[i]=='.')dot=i;out[i]=in[i];}
 if(dot)i=dot;
 if(!i||out[i-1]=='/'||out[i-1]=='\\')return 0;
 out[i]=0;cat(out,ext);return 1;
}
static U opt_cue(char*out,S bin){
 S base=opt_base(bin);out[0]=0;cat(out,"FILE \"");cat(out,base);cat(out,"\" BINARY\r\n");
 for(U i=0;i<opt_nt;i++){
  struct opttrack*t=&opt_tracks[i];cat(out,"  TRACK ");opt_two(out,t->number);
  cat(out,t->mode==1?" MODE1/2352\r\n":t->mode==2?" MODE2/2352\r\n":" AUDIO\r\n");
  if(!(t->control&4)&&(t->control&9)){cat(out,"    FLAGS");if(t->control&1)cat(out," PRE");if(t->control&8)cat(out," 4CH");cat(out,"\r\n");}
  cat(out,"    INDEX 01 ");opt_two(out,t->lba/4500);cat(out,":");opt_two(out,(t->lba/75)%60);cat(out,":");opt_two(out,t->lba%75);cat(out,"\r\n");
 }
 U n=0;while(out[n])n++;return n;
}
static char optic_letter(struct optdrive*d){
 if(!aspi_translate)return 0;
 U addr=((U)d->ha<<16)|((U)d->id<<8)|d->lun,node=0;
 if(!aspi_translate(&addr,&node)||!node)return 0;
 H cm=LoadLibraryA("CFGMGR32.DLL"),adv=GetModuleHandleA("ADVAPI32.DLL");I owned=0;char result=0;
 if(!adv){adv=LoadLibraryA("ADVAPI32.DLL");owned=!!adv;}
 U(A *getid)(U,char*,U,U)=cm?(void*)GetProcAddress(cm,"CM_Get_Device_IDA"):0;
 I(A *ropen)(H,S,U,U,H*)=adv?(void*)GetProcAddress(adv,"RegOpenKeyExA"):0;
 I(A *rquery)(H,S,U*,U*,B*,U*)=adv?(void*)GetProcAddress(adv,"RegQueryValueExA"):0;
 I(A *rclose)(H)=adv?(void*)GetProcAddress(adv,"RegCloseKey"):0;
 char key[512]="Enum\\",id[500],letters[32];H h=0;U size=sizeof(letters),type=0;
 if(getid&&ropen&&rquery&&rclose&&!getid(node,id,sizeof(id),0)){
  cat(key,id);
  if(!ropen((H)0x80000002u,key,0,1,&h)){
   zero(letters,sizeof(letters));
   if(!rquery(h,"CurrentDriveLetterAssignment",0,&type,(B*)letters,&size)&&type==1&&size<=sizeof(letters)&&letters[0]>='A'&&letters[0]<='Z'&&(!letters[1]||(letters[1]==':'&&!letters[2]))){
    char root[4]={letters[0],':','\\',0};if(GetDriveTypeA(root)==5)result=letters[0];
   }
   rclose(h);
  }
 }
 if(cm)FreeLibrary(cm);
 if(owned)FreeLibrary(adv);
 return result;
}
static void optic_label(char*s,I i){
 struct optdrive*d=&optical[i];cat(s,"CD/DVD ");
 if(d->letter){char letter[5]={d->letter,':',' ',0};cat(s,letter);}
 cat(s,d->model[0]?d->model:"Optical drive");cat(s," [");num(s,d->ha);cat(s,":");num(s,d->id);cat(s,":");num(s,d->lun);cat(s,"]");
}
static void optic_scan(void){
 nopt=0;
 if(!aspimod){
  U old=SetErrorMode(0x8001u);aspimod=LoadLibraryA("WNASPI32.DLL");SetErrorMode(old);
  if(!aspimod)return;
  aspi_support=(void*)GetProcAddress(aspimod,"GetASPI32SupportInfo");
  aspi_send=(void*)GetProcAddress(aspimod,"SendASPI32Command");
  aspi_translate=(void*)GetProcAddress(aspimod,"TranslateASPI32Address");
 }
 if(!aspi_support||!aspi_send)return;
 U status=aspi_support();if(((status>>8)&255)!=1)return;
 for(U ha=0;ha<(status&255)&&ha<32;ha++)for(U id=0;id<16&&nopt<OPT_MAX;id++){
  struct aspi_type r;zero(&r,sizeof(r));r.command=1;r.ha=ha;r.id=id;
  if(aspi_send(&r)!=1||r.status!=1||(r.type&31)!=5)continue;
  struct optdrive*d=&optical[nopt];zero(d,sizeof(*d));d->ha=ha;d->id=id;
  B cdb[6]={0x12,0,0,0,36,0},inq[36];zero(inq,sizeof(inq));
  if(optic_cmd(d,cdb,6,inq,sizeof(inq))&&(inq[0]&31)==5){
   for(U j=0;j<24;j++){B c=inq[8+j];d->model[j]=c>=32&&c<127?c:' ';}
   for(I j=23;j>=0&&d->model[j]==' ';j--)d->model[j]=0;
  }
  d->letter=optic_letter(d);nopt++;
 }
 for(I i=0;i<nopt;i++){char label[100]="";optic_label(label,i);SendMessageA(combo,CB_ADDSTRING,0,(I)label);}
}
static I optic_lock(I i,I lock){
 B cdb[6]={0x1e,0,0,0,0,0};cdb[4]=lock?1:0;
 return optic_cmd(&optical[i],cdb,6,0,0);
}
static I opt_raw_cmd(I i,U pos,U count,B*b,I audio){
 B cdb[12]={0xbe,0,0,0,0,0,0,0,0,0xf8,0,0};
 cdb[2]=pos>>24;cdb[3]=pos>>16;cdb[4]=pos>>8;cdb[5]=pos;cdb[8]=count;
 if(audio){cdb[1]=4;cdb[9]=0x10;}
 return optic_cmd(&optical[i],cdb,12,b,count*2352);
}
static I opt_raw_read(I i,U pos,U count,B*b){
 if(!count||count>3)return 0;
 if(opt_raw_cmd(i,pos,count,b,0))return 1;
 if(optic_sense==6||optic_sense==2||optic_sense==7)return 0;
 /* Some drives reject a multi-sector command at an audio/data boundary.
    Retry individual full sectors, with audio-specific command if needed. */
 for(U j=0;j<count;j++){
  I good=0;for(I a=0;a<3&&!good;a++){
   good=opt_raw_cmd(i,pos+j,1,b+j*2352,0);
   if(!good&&(optic_sense==6||optic_sense==2||optic_sense==7))return 0;
   if(!good)good=opt_raw_cmd(i,pos+j,1,b+j*2352,1);
   if(!good&&(optic_sense==6||optic_sense==2||optic_sense==7))return 0;
  }
  if(!good)return 0;
 }
 return 1;
}
static U optic_capacity(I i){
 struct optdrive*d=&optical[i];B cdb[12],cap[8],toc[804],cfg[8];U blocks=0,profile=0;
 opt_nt=0;opt_bsize=2048;
 optic_error="Cannot read disc capacity. Insert a supported disc.";
 zero(cdb,sizeof(cdb));cdb[0]=0x25;
 zero(cap,sizeof(cap));I ok=0;for(I a=0;a<3&&!ok;a++)ok=optic_cmd(d,cdb,10,cap,8);
 if(ok&&be32(cap+4)==2048&&be32(cap)!=0xffffffffu&&be32(cap)<0x1000000u)blocks=be32(cap)+1;
 zero(cdb,sizeof(cdb));zero(cfg,sizeof(cfg));cdb[0]=0x46;cdb[1]=2;cdb[8]=8;
 if(optic_cmd(d,cdb,10,cfg,8))profile=be16(cfg+6);
 if(opt_dvd_profile(profile))return blocks;
 if(!profile&&blocks){
  B dvd[2052];zero(dvd,sizeof(dvd));zero(cdb,sizeof(cdb));cdb[0]=0xad;cdb[8]=8;cdb[9]=4;
  if(optic_cmd(d,cdb,12,dvd,sizeof(dvd))&&be16(dvd)>=2050)return blocks;
 }
 if(profile&&profile!=8&&profile!=9&&profile!=10){optic_error="Unsupported optical media profile.";return 0;}
 /* Format 0: actual track layout; CD capacity may only describe data track. */
 zero(cdb,sizeof(cdb));zero(toc,sizeof(toc));cdb[0]=0x43;cdb[7]=3;cdb[8]=36;
 if(!optic_cmd(d,cdb,10,toc,sizeof(toc))){optic_error="CD table of contents read failed.";return 0;}
 U end=opt_toc(toc,sizeof(toc));
 if(!end){optic_error="CD table of contents is invalid or unsupported (nonzero first track start/lead-out).";return 0;}
 /* Session information, when available: don't silently flatten multisession. */
 B sess[12];zero(sess,sizeof(sess));zero(cdb,sizeof(cdb));cdb[0]=0x43;cdb[2]=1;cdb[8]=12;
 if(optic_cmd(d,cdb,10,sess,12)&&sess[2]&&sess[3]>sess[2]){optic_error="Multisession CDs are not supported by BIN/CUE imaging.";return 0;}
 if(opt_nt==1&&(opt_tracks[0].control&4)){
  /* TOC lead-out is authoritative; tolerate READ CAPACITY discrepancies.
     A single Mode 2 track also needs raw sectors (many game discs). */
  B raw[2352];if(opt_raw_cmd(i,0,1,raw,0)&&raw[0]==0&&raw[11]==0&&raw[15]==2){
   I sync=1;for(U k=1;k<11;k++)if(raw[k]!=255)sync=0;
   if(sync){opt_bsize=2352;opt_tracks[0].mode=2;}
  }
  return end;
 }
 opt_bsize=2352;
 for(U j=0;j<opt_nt;j++)if(opt_tracks[j].control&4){
  B raw[2352];
  if(!opt_raw_read(i,opt_tracks[j].lba,1,raw)){optic_error="Drive refused raw data-track reads required for BIN/CUE.";return 0;}
  I sync=raw[0]==0&&raw[11]==0;for(U k=1;k<11;k++)if(raw[k]!=255)sync=0;
  if(!sync||(raw[15]!=1&&raw[15]!=2)){optic_error="Cannot identify raw data track mode for BIN/CUE.";return 0;}
  opt_tracks[j].mode=raw[15];
 }
 return end;
}
static I optic_read(I i,U pos,U count,B*b){
 if(opt_bsize==2352)return opt_raw_read(i,pos,count,b);
 if(!count||count>4)return 0;
 B cdb[10]={0x28,0,0,0,0,0,0,0,0,0};
 cdb[2]=pos>>24;cdb[3]=pos>>16;cdb[4]=pos>>8;cdb[5]=pos;cdb[8]=count;
 for(I a=0;a<3;a++){
  if(optic_cmd(&optical[i],cdb,10,b,count*2048))return 1;
  if(optic_sense==6||optic_sense==2||optic_sense==7)break;
 }
 return 0;
}
