#define LIMIT 120000
#include "cpu.h"
#include <omp.h>
#include <math.h>
// full GA: from each good post1b goal, our run's inputs (3345-3551) mutated; goal = kills 28/8D/70, upper hit, takeover with Mario E6, slot0 A9, $88=60, add-1 working.
// args ROM base.bin post1file SECONDS out line...
static Rec R[6000],O[6000]; static int w16(const u8*m,int h,int l){return m[h]<<8|m[l];} static char ln[9000];
#define H 235
typedef struct{u8 a[H];int cd;double s;int k0,k1,t,x,e;}Ind; static St ST[64]; static int JO[64],nc,LNO[64]; static Ind SEED[64]; static int A0=3412; static St SA[64];
static double ev(Ind*q){ St s=SA[q->cd]; const u8*m=s.ram; int hit=0; double p=0,nr=99; q->k0=q->k1=-1;q->t=0;q->x=q->e=0; int paused=0;
 for(int k=0;k<H-4;k++){ u8 u=q->a[k]; if((u&3)==3)u&=~3; if((u&12)==12)u&=~12; q->a[k]=u; if(!step(&s,u,0,0,0,0)||m[0xe]!=8||m[0x756]!=2||(m[0x770]!=1&&!(hit==2)))return 4000-k*4;
  if(!hit&&m[0x3ee]!=0x47){ if(m[0x3ee]!=0x46||m[0xce]>0x34)return 2500-k; hit=1; q->k0=m[0x117];q->k1=m[0x118]; if(m[0x118]!=0x8d&&m[0x118]!=0x9d)p+=200; if(m[0x119]!=0x70||m[0x11b]!=0x40)p+=400; if(!(m[0x0f]&&m[0x1e]>=0x20))p+=60; else p+=(m[0x117]!=0x28)*6+3*fmin(20,abs(m[0x117]-0x28)); }
  else if(hit==1&&m[0x3ee]!=0x46){ q->t=k+1; int X=w16(m,0x6d,0x86),E=w16(m,0x6e,0x87); q->x=X;q->e=E; p+=1.5*fmin(20,abs(X-0x4e6))+1.5*fmin(20,abs(E-0x4aa)); if(m[0x88]!=0x60)p+=10; if(m[0x1d]!=0x40&&m[0x1d]!=0xc0)return 100+p; for(int g=1;g<4;g++){ q->a[k+g]=0; } { int bd=abs(m[0x7bd]-0x20),bf=abs(m[0x7bf]-0x19),be=m[0x7be]!=0x17; s.ram[0x7b9]=4; if(bd||bf||be)return 10+fmin(20,bd*1.2)+fmin(14,bf*2)+be*10+p; int b1=m[0x7bb]; if(b1!=0x11&&b1!=0x12&&b1!=0x14&&b1!=0x15&&b1!=0x17&&b1!=0xa&&b1!=7)return 8+fmin(6,abs(b1-0x11))+p; if(!step(&s,0,0,0,0,0)||m[0x770]!=0x18)return 7+p; } p-=1.5*fmin(20,abs(E-0x4aa)); p+=1.5*fmin(20,fmin(abs(m[0x87]-0xa9),abs(m[0x87]-0xaa))); q->t=k+2; int g=0; for(;g<24;g++)if(!step(&s,0x88,0x09,0,0,0)||m[0x770]!=0x18)break; if(g<24)return p+20-g*.5; u8 b=m[m[0x87]]; for(int i=0;i<6;i++)if(!step(&s,0x20,0x86,0,0,0)||!step(&s,0x88,0x09,0,0,0)||m[0x770]!=0x18)return p+6; if((u8)(m[m[0x87]]-b)!=6)return p+4; return p; }
  if(hit==1){ double d=abs(w16(m,0x6d,0x86)-0x4e6)+.4*abs(m[0xce]-0x4b)+.7*abs(w16(m,0x6e,0x87)-0x4aa); if(d<nr)nr=d; } else { double d=hypot(w16(m,0x6d,0x86)-0x544,m[0xce]-0x2d); if(d<nr)nr=d; } }
 return (hit?150:900)+p+nr; }
static Ind BV[20000]; static int nb;
int main(int c,char**v){ load_rom(v[1]); FILE*f=fopen(v[2],"rb"); int n=0; while(fread(&R[n],sizeof(Rec),1,f)==1)n++; f=fopen("../last7/v2.bin","rb"); int nv=0; while(fread(&O[nv],sizeof(Rec),1,f)==1)nv++; int i0=0,j0=0; while(R[i0].frame<3321)i0++; double TL=atof(v[4]);
 for(int a=6;a<c;a++){ int L=atoi(v[a]); f=fopen(v[3],"r"); for(int i=0;i<=L;i++)fgets(ln,sizeof ln,f); fclose(f); St s; Rec*r=&R[i0]; memcpy(s.ram,r->ram,2048);s.a=r->a;s.x=r->x;s.y=r->y;s.s=r->s;s.p=r->p; char*w=strchr(ln,':')+1; int q; unsigned x; while(sscanf(w," %x%n",&x,&q)==1){step(&s,x,0,0,0,0);w+=q;} int X=w16(s.ram,0x6d,0x86),j=0; while(O[j].frame<3344||w16(O[j].ram,0x6d,0x86)<X)j++; for(;O[j].frame<A0;j++){ u8 u=O[j].p1; if(O[j].frame<3386)u=0x41; if((u&3)==3)u&=~3; step(&s,u,0,0,0,0); } SA[nc]=s; LNO[nc]=L; Ind*z=&SEED[nc]; memset(z,0,sizeof*z); z->cd=nc; for(int k=0;k<H&&O[j+k].frame<3552;k++)z->a[k]=O[j+k].p1; z->s=ev(z); printf("line %d seed %.1f k0 %02X k1 %02X t %d x %X e %X\n",L,z->s,z->k0,z->k1,z->t,z->x,z->e); nc++; }
 static Ind GQ; { char*rs=getenv("RESUME"); if(rs&&(f=fopen(rs,"rb"))){ Ind b; nb=0; while(fread(&b,sizeof b,1,f)==1){ if(nb<20000)BV[nb++]=b; } fclose(f);
#pragma omp parallel for schedule(dynamic,4)
for(int i=0;i<nb;i++)BV[i].s=ev(&BV[i]);
 for(int i=0;i<64&&i<nb;i++){int w=i;for(int j=i+1;j<nb;j++)if(BV[j].s<BV[w].s)w=j; Ind t=BV[i];BV[i]=BV[w];BV[w]=t;} for(int i=0;i<6;i++)printf("variant %.1f k0 %02X t%d x %X e %X\n",BV[i].s,BV[i].k0,BV[i].t,BV[i].x,BV[i].e);} } double t0=omp_get_wtime(),GB=1e9; long evs=0; int saved=0; FILE*o=fopen(v[5],"w");
 #pragma omp parallel reduction(+:evs)
 { unsigned z=omp_get_thread_num()*7919+(getenv("SEED")?atoi(getenv("SEED")):0)*3001+13;
#define RN (z=z*1103515245u+12345u,(z>>16)&32767)
 static __thread Ind P[64]; while(omp_get_wtime()-t0<TL){ int cs=omp_get_thread_num()%nc; for(int i=0;i<64;i++)P[i]=nb>=64?BV[i]:SEED[cs]; double bs=1e9,tb=omp_get_wtime(); while(omp_get_wtime()-t0<TL&&omp_get_wtime()-tb<25){ int a=RN%64,b=RN%64; Ind q=P[P[a].s<=P[b].s?a:b]; int nm=1+RN%4; for(int u=0;u<nm;u++){ int t=RN%140; if(t>62&&t<110&&(RN&7))t=RN%62; int w=1+RN%5,ty=RN%12,d=RN%3; if(ty<4){for(int i=t;i<t+w;i++)q.a[i]=(q.a[i]&~3)|d;} else if(ty<6){int h=t+RN%50;if(h>138)h=138;if(t+1<h)memmove(q.a+t,q.a+t+1,h-t-1);} else if(ty<8){int h=t+RN%50;if(h>138)h=138;if(t+1<h)memmove(q.a+t+1,q.a+t,h-t-1);} else if(ty==8)for(int i=t;i<t+w;i++)q.a[i]^=0x80; else if(ty==9)for(int i=t;i<t+w;i++)q.a[i]^=0x40; else if(ty==10)memmove(q.a+t+1,q.a+t,H-1-t); else memmove(q.a+t,q.a+t+1,H-1-t); } q.s=ev(&q); evs++; if(q.s<bs-.01){bs=q.s;tb=omp_get_wtime();} int w=RN%64; for(int k=0;k<3;k++){int r=RN%64;if(P[r].s>P[w].s)w=r;} if(q.s<=P[w].s)P[w]=q;
 if(q.s<GB){
#pragma omp critical
 if(q.s<GB){GB=q.s;GQ=q;printf("%.1f line %d k0 %02X k1 %02X t%d x %X e %X %.0fs\n",q.s,LNO[q.cd],q.k0,q.k1,q.t,q.x,q.e,omp_get_wtime()-t0);fflush(stdout);} }
 if(q.s<.5){
#pragma omp critical
 if(saved<300){ saved++; fprintf(o,"%d %d %d :",LNO[q.cd],A0,q.t); for(int k=0;k<q.t;k++)fprintf(o," %02X",q.a[k]); fprintf(o,"\n"); fflush(o);} } } } }
 { char fn[200]; sprintf(fn,"%s.best",v[5]); f=fopen(fn,"ab"); fwrite(&GQ,sizeof GQ,1,f); fclose(f);} printf("evals %ld solutions %d best %.1f\n",evs,saved,GB); }
