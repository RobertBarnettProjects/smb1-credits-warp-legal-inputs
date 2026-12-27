#define LIMIT 45000
#include "cpu.h"
#include <omp.h>
#include <math.h>
// P1: from the legal overflow (dump frame N0, slot-2 byte set to 70 by hand = REAL now), legal inputs only.
// Goal: slots 0 and 1 empty, $3EE still 47, bytes 2-4 kept, Mario running right on the ground, edge < 3C8 (pair of goombas not loaded yet).
// Go-Explore over coarse cells with random macros.
// args: ROM dump N0 SECONDS out
static Rec R[6000]; static int w16(const u8*m,int h,int l){return m[h]<<8|m[l];}
typedef struct{St s;int par,t;u8 u,len;int seen;}Nd; static Nd*ND; static int CAP; static int CAP; static int nn; static int*H;
#define HS (1<<22)
#define MX 1200000
static u32 key(St*s){const u8*m=s->ram; u32 k=w16(m,0x6d,0x86)/12; k=k*131+m[0xce]/24; k=k*131+w16(m,0x71a,0x71c)/12; k=k*131+(w16(m,0x6d,0x86)-w16(m,0x71a,0x71c)>=0x70?w16(m,0x6d,0x86)-w16(m,0x71a,0x71c)-0x6f:0); k=k*131+m[0x0f]*3+(m[0x1e]>>4); k=k*131+m[0x10]*2+m[0x12]; k=k*131+m[0x11]; k=k*131+(m[0x0f]?w16(m,0x6e,0x87)/16:0); k=k*131+((int8_t)m[0x57]+48)/12; k=k*131+m[0x1d]; k^=k>>15; k*=2654435761u; k^=k>>13; return k&(HS-1);}
int main(int c,char**v){ load_rom(v[1]); FILE*f=fopen(v[2],"rb"); int n=0; while(fread(&R[n],sizeof(Rec),1,f)==1)n++; CAP=atoi(v[7])-atoi(v[3])-2; int N0=atoi(v[3]),i0=0; while(R[i0].frame<N0)i0++; ND=malloc(sizeof(Nd)*(size_t)MX); H=malloc(4*HS); memset(H,-1,4*HS);
 St s; memcpy(s.ram,R[i0].ram,2048);s.a=R[i0].a;s.x=R[i0].x;s.y=R[i0].y;s.s=R[i0].s;s.p=R[i0].p;  printf("start bytes %02X %02X %02X %02X %02X, 3EE %02X\n",s.ram[0x117],s.ram[0x118],s.ram[0x119],s.ram[0x11a],s.ram[0x11b],s.ram[0x3ee]);
 ND[0].s=s;ND[0].par=-1;ND[0].t=0;nn=1;H[key(&s)]=0; double t0=omp_get_wtime(),TL=atof(v[4]); int found=0,best=0; FILE*o=fopen(v[5],"w"); static const int W[8]={0,1,2,0x40,0x41,0x42,4,0};
 #pragma omp parallel
 { unsigned z=omp_get_thread_num()*7919+atoi(v[6])*5003+77;
#define RN (z=z*1103515245u+12345u,(z>>16)&32767)
 while(omp_get_wtime()-t0<TL&&nn<MX-64&&found<400){ int q=(RN&1)?nn-1-(RN*32768L+RN)%(nn<4000?nn:4000):(RN*32768L+RN)%nn; int b=q; for(int k=0;k<3;k++){int r=(RN*32768L+RN)%nn; if(ND[r].seen<ND[b].seen)b=r;} ND[b].seen++; if(ND[b].t>CAP)continue; St a=ND[b].s; int len=1+RN%14; u8 u=W[RN%7]; if(RN%3==0)u|=0x80; int k,bad=0; for(k=0;k<len;k++){ if(!step(&a,u,0,0,0,0)){bad=1;break;} const u8*m=a.ram; if(m[0xe]!=8||m[0x756]!=2||m[0x770]!=1||m[0x3ee]!=0x47||m[0x119]!=0x70||m[0x11b]!=0x40||(m[0x11a]&0xe7)!=7){bad=1;break;} if(w16(m,0x71a,0x71c)>=0x3cc){bad=1;break;} } if(bad)continue; const u8*m=a.ram; int E=w16(m,0x71a,0x71c),X=w16(m,0x6d,0x86);
  int goal=(X-E)==0x73&&E<=0x3a0&&!m[0x0f]&&!m[0x10]&&!m[0x11]&&!m[0x12]&&!m[0x13]&&m[0x1d]==0&&m[0xce]==0xb0&&!m[0x57]&&!m[0x705]&&!m[0x24]&&!m[0x25]; u32 h=key(&a); if(!goal&&H[h]>=0&&ND[H[h]].t<=ND[b].t+len)continue;
  #pragma omp critical
  { int id=nn++; ND[id].s=a;ND[id].par=b;ND[id].t=ND[b].t+len;ND[id].u=u;ND[id].len=len;ND[id].seen=0; H[h]=id; if(E>best)best=E; if(goal&&found<400){ found++; static u8 S[6000]; int T=ND[id].t,p=T; for(int j=id;ND[j].par>=0;j=ND[j].par)for(int g=0;g<ND[j].len;g++)S[--p]=ND[j].u; fprintf(o,"%d %X %X :",N0+T,X,E); for(int g=0;g<T;g++)fprintf(o," %02X",S[g]); fprintf(o,"\n"); fflush(o); if(found<6)printf("GOAL frame %d x %X edge %X slots %d%d%d%d%d\n",N0+T,X,E,m[15],m[16],m[17],m[18],m[19]); } } } }
 printf("nodes %d, furthest edge %X, goals %d, %.0f s\n",nn,best,found,omp_get_wtime()-t0); }
