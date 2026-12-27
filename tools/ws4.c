#define LIMIT 120000
#include "cpu.h"
#include <omp.h>
// ws4 ROM base standfile out : for stand x N(0..3) x D(0..11 slow steps): enemy/Mario signature at the anchor; keep exact matches with the working start
static Rec R[6000],O[6000]; static int w16(const u8*m,int h,int l){return m[h]<<8|m[l];} static char LP[1000][5200];
int main(int c,char**v){ load_rom(v[1]); FILE*f=fopen(v[2],"rb"); int n=0; while(n<6000&&fread(&R[n],sizeof(Rec),1,f)==1)n++; f=fopen("../last7/v2.bin","rb"); int nv=0; while(nv<6000&&fread(&O[nv],sizeof(Rec),1,f)==1)nv++; int i0=0; while(R[i0].frame<3321)i0++; f=fopen(v[3],"r"); int nl=0; while(nl<1000&&fgets(LP[nl],5200,f))nl++; FILE*o=fopen(v[4],"w"); int tot=0,near=0,ex=0; double t0=omp_get_wtime(); static int EH[4096];
 #pragma omp parallel for schedule(dynamic)
 for(int L=0;L<nl;L++){ St z; Rec*r=&R[i0]; memcpy(z.ram,r->ram,2048);z.a=r->a;z.x=r->x;z.y=r->y;z.s=r->s;z.p=r->p; char*w=strchr(LP[L],':')+1; int q,T=3321; unsigned x; while(sscanf(w," %x%n",&x,&q)==1){step(&z,x,0,0,0,0);w+=q;T++;}
  for(int N=0;N<4;N++){ for(int D=0;D<12;D++){ if(omp_get_wtime()-t0>45)continue; St s=z; const u8*m=s.ram; int run=0,ok=1; for(int i=0;i<D&&ok;i++)ok=step(&s,1,0,0,0,0); while(ok&&run<200&&(w16(m,0x6d,0x86)<0x42e||(int8_t)m[0x57]<36)){ if(!step(&s,0x41,0,0,0,0)||m[0xe]!=8)ok=0; run++; if(w16(m,0x71a,0x71c)>0x3cc)ok=0; } if(!ok||run>=200)continue; int X=w16(m,0x6d,0x86),j=0,t=T+N+D+run; while(O[j].frame<3344||w16(O[j].ram,0x6d,0x86)<X)j++; for(;O[j].frame<3412&&ok;j++){ u8 u=O[j].p1; if(O[j].frame<3386)u=0x41; if((u&3)==3)u&=~3; ok=step(&s,u,0,0,0,0); t++; } if(!ok)continue; int e0=w16(m,0x6e,0x87),e1=w16(m,0x6f,0x88),M=w16(m,0x6d,0x86),E=w16(m,0x71a,0x71c);
   #pragma omp critical
   { tot++; EH[(e0-M)&4095]++; if(e0==0x4c9&&e1==0x4e1&&m[0x401]==0x80&&M-E==0x73){ near++; int e=M==0x4c0&&m[0x400]==0xf0&&m[0x705]==0xd8; ex+=e; fprintf(o,"%d %d %d %d %d %d M %X.%02X.%02X edge %X.%02X e1.%02X\n",e,t,L,N,D,run,M,m[0x400],m[0x705],E,m[0x768],m[0x402]); } } }
   step(&z,0,0,0,0,0); } }
 printf("tested %d, enemies match %d, exact %d, %.0fs; e0-M:",tot,near,ex,omp_get_wtime()-t0); for(int i=0;i<4096;i++)if(EH[i])printf(" %X:%d",i,EH[i]); printf("\n"); }
