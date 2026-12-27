#define LIMIT 120000
#include "cpu.h"
#include <omp.h>
// nfin ROM base wN.txt genfile out : for every wait N and genome, test the real takeover (mode 18, stable, add-1); write wait index + genome
static Rec R[6000],O[6000]; static int w16(const u8*m,int h,int l){return m[h]<<8|m[l];} static char LP[1200][9000],GL[300][2000]; static u8 G[300][300]; static int gn[300]; static St ZS[1200]; static int okz[1200];
int main(int c,char**v){ load_rom(v[1]); FILE*f=fopen(v[2],"rb"); int n=0; while(fread(&R[n],sizeof(Rec),1,f)==1)n++; f=fopen("../last7/v2.bin","rb"); int nv=0; while(fread(&O[nv],sizeof(Rec),1,f)==1)nv++; int i0=0; while(R[i0].frame<3321)i0++; f=fopen(v[3],"r"); int nl=0; while(nl<1200&&fgets(LP[nl],9000,f))nl++; f=fopen(v[4],"r"); int ng=0; while(ng<300&&fgets(GL[ng],2000,f)){ char*w=strchr(GL[ng],':')+1; int q; unsigned x; while(sscanf(w," %x%n",&x,&q)==1){G[ng][gn[ng]++]=x;w+=q;} ng++; } printf("waits %d genomes %d\n",nl,ng);
 #pragma omp parallel for schedule(dynamic)
 for(int L=0;L<nl;L++){ St s; Rec*r=&R[i0]; memcpy(s.ram,r->ram,2048);s.a=r->a;s.x=r->x;s.y=r->y;s.s=r->s;s.p=r->p; char*w=strchr(LP[L],':')+1; int q; unsigned x; while(sscanf(w," %x%n",&x,&q)==1){step(&s,x,0,0,0,0);w+=q;} int X=w16(s.ram,0x6d,0x86),j=0; while(O[j].frame<3344||w16(O[j].ram,0x6d,0x86)<X)j++; for(;O[j].frame<3412;j++){ u8 u=O[j].p1; if(O[j].frame<3386)u=0x41; if((u&3)==3)u&=~3; step(&s,u,0,0,0,0);} ZS[L]=s; }
 FILE*o=fopen(v[5],"w"); int ok=0,cnt=0; static int hb[256]; double t0=omp_get_wtime();
 #pragma omp parallel for collapse(2) schedule(dynamic,8)
 for(int g=0;g<ng;g++)for(int L=0;L<nl;L++){ if(omp_get_wtime()-t0>45||ok>1900)continue; St s=ZS[L]; const u8*m=s.ram; int k=0; for(;k<gn[g];k++)if(!step(&s,G[g][k],0,0,0,0))break; if(g==0&&k==gn[g]){
  #pragma omp critical
  { hb[m[0x7b9]]++; if(cnt++<4)printf("sound %02X %02X %02X %02X %02X mode %02X K %02X %02X\n",m[0x7b9],m[0x7bb],m[0x7bd],m[0x7be],m[0x7bf],m[0x770],m[0x117],m[0x118]); } }
  int u=0; for(;u<3&&m[0x770]==1;u++)if(!step(&s,0,0,0,0,0))break; if(m[0x770]!=0x18)continue; int e=0; for(;e<24;e++)if(!step(&s,0x88,0x09,0,0,0)||m[0x770]!=0x18)break; if(e<24)continue; u8 sl=m[0x87]; if(sl!=0xa9&&sl!=0xaa)continue; u8 b=m[sl]; for(e=0;e<6;e++)if(!step(&s,0x20,0x86,0,0,0)||!step(&s,0x88,0x09,0,0,0))break; if(e<6||(u8)(m[sl]-b)!=6)continue;
  #pragma omp critical
  { if(ok++<5)printf("TAKEOVER wait %d genome %d, enemy %02X\n",L,g,m[0x87]); fprintf(o,"%d 3412 %d :",L,gn[g]+u); for(int i=0;i<gn[g];i++)fprintf(o," %02X",G[g][i]); for(int i=0;i<u;i++)fprintf(o," 00"); fprintf(o,"\n"); } }
 printf("takeovers %d; 7B9:",ok); for(int i=0;i<256;i++)if(hb[i])printf(" %02X:%d",i,hb[i]); printf("\n"); }
