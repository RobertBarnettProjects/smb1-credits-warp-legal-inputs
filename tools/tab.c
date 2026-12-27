#define LIMIT 120000
static __thread int FIRST; static __thread unsigned char RA,RX,RY,RS;
#define HOOK if(m->pc==0x6fc&&!FIRST){FIRST=1;RA=m->z->a;RX=m->z->x;RY=m->z->y;RS=m->z->s;}
#include "cpu.h"
#include <omp.h>
// tab ROM s0.st secs out : table of ROM-call effects per context
static int st(St*s,int a,int b){FIRST=0;return step(s,a,b,0,0,0);}
static u32 sig(const St*s,int x7){ const u8*r=s->ram; return x7|(r[0x774]==0)<<1|(r[0x75f]==7)<<2|(r[0x778]&1)<<3|(r[0x772]&3)<<4|(r[0x71a]&1)<<6|(r[0x34]==5?1:r[0x34]==7?2:0)<<7|(r[0x6d]&1)<<9|(r[0x1d]<4)<<10; }
static int good(const u8*m){ return m[0xaa]==0x6c&&m[0xab]==8&&!m[0xac]&&m[0x770]==0x18&&(m[0x75f]==0||m[0x75f]==7)&&(m[0x71a]==4||m[0x71a]==5)&&m[0x772]<=3&&m[0x35]==0&&(m[0x34]==0||m[0x34]==7)&&(m[0x6d]==4||m[0x6d]==5); }
typedef struct{int from,ad,to,fc,o8,txt,done;}E; static St REP[4096]; static u32 SG[4096]; static int nc; static u8 X7[4096];
static E T[65536]; static St ZZ[65536]; static u32 ZS[65536];
int main(int c,char**v){ load_rom(v[1]); FILE*f=fopen(v[2],"rb"); fread(&REP[0],sizeof(St),1,f); SG[0]=sig(&REP[0],0); nc=1; double t0=omp_get_wtime(),TL=atof(v[3]); FILE*o=fopen(v[4],"wb"); int i=0; long ne=0;
 for(;i<nc&&omp_get_wtime()-t0<TL;i++){ int x7=SG[i]&1; memset(T,0,sizeof T);
  #pragma omp parallel for schedule(dynamic,32)
  for(int ad=0x8000;ad<0x10000;ad++){ T[ad].from=-1; int lo=ad&255; if(!x7&&lo!=5&&lo!=6&&lo!=REP[i].ram[8])if(!(lo<16))continue; St z=REP[i]; z.ram[8]=lo; z.ram[9]=(ad>>8)-1; if(!st(&z,0x20,0xaa))continue; const u8*m=z.ram; if(m[0x770]==2){ if(m[0x75f]!=7)continue; int e=0,tx=-1,vis=0,mt=0; for(;e<2600;e++){ if(!st(&z,0,0)||m[0x770]!=2)break; if(m[0x772]==3){ if(!mt)mt=e+1; if(m[0x774]==0&&(m[0x778]&1))vis++; } if(m[0x772]==4){tx=e;break;} } if(tx<0||vis<100)continue; T[ad]=(E){i,ad,-1,0,0,mt,tx}; continue; }
   if(m[0x770]!=0x18||!st(&z,0x88,9))continue; int nx=RX==7&&RY==0x32&&RA==6; if(!nx&&RX!=0xff)continue; if(!good(m))continue; if(m[0x75f]==7&&REP[i].ram[0x75f]!=7&&ad!=0xdf21&&ad!=0xdf1c)continue; u32 g=sig(&z,nx); int fc=m[9]==(u8)((ad>>8)+1)?-1:m[9]; if(g==SG[i]&&fc<0&&(x7||m[8]==lo))continue; St y=z; int e=0; for(;e<10;e++)if(!st(&y,0x88,9))break; if(e<10)continue; T[ad]=(E){i,ad,0,fc,m[8],0,0}; ZZ[ad]=z; ZS[ad]=g; }
  for(int ad=0x8000;ad<0x10000;ad++)if(T[ad].from>=0){ if(T[ad].to>=0){ int k=0; while(k<nc&&SG[k]!=ZS[ad])k++; if(k==nc){ if(nc>=4096)continue; SG[nc]=ZS[ad];REP[nc]=ZZ[ad];nc++; } T[ad].to=k; } fwrite(&T[ad],sizeof(E),1,o); ne++; } }
 fclose(o); f=fopen("tab.ctx","wb"); fwrite(&nc,4,1,f); fwrite(SG,4,nc,f); fclose(f); printf("contexts %d done %d edges %ld %.0fs\n",nc,i,ne,omp_get_wtime()-t0); }
