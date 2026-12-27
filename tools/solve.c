#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
typedef unsigned char u8; typedef unsigned u32; typedef struct{int from,ad,to,fc,o8,txt,done;}E;
// solve table maxt fc0... : best plan for each start fc (start $08=05)
static E*T; static int ne,nc,*st,*en; static u32 SG[4096]; static int D8[256][256];
typedef struct{int c,fc,o8,t,par,e,at;}N;
static int O8=5; static void solve(int fc0,int MT,int w){ int KN=nc*65536; int*bt=malloc(4L*KN); for(long i=0;i<KN;i++)bt[i]=1<<30; int cap=1<<24,n=1; N*q=malloc(sizeof(N)*(long)cap); int*nx=malloc(4L*cap),*hd=malloc(4*(MT+600)); for(int i=0;i<MT+600;i++)hd[i]=-1; q[0]=(N){0,fc0,O8,0,-1,-1,0}; nx[0]=-1; hd[0]=0; bt[(0*256+fc0)*256+O8]=0; int best=1<<30,bp=-1,be=0,bd=1<<30,dp=-1,de=0;
 for(int t=0;t<=MT&&t<best+w;t++)for(int i=hd[t];i>=0;i=nx[i]){ N a=q[i]; if(bt[(a.c*256+a.fc)*256+a.o8]<t)continue; int x7=SG[a.c]&1; for(int k=st[a.c];k<en[a.c];k++){ E*e=&T[k]; int lo=e->ad&255,pg=e->ad>>8; int need; if(x7)need=2*D8[a.o8][lo]; else if(lo==a.o8)need=0; else if(lo==6)need=1; else continue; int wt=(pg-1-a.fc)&255; if(wt<need)wt+=256; int tc=t+wt; if(tc>MT)continue; if(e->to<0){ if(tc+1<best){best=tc+1;bp=i;be=k;} if(tc+1+e->done<bd){bd=tc+1+e->done;dp=i;de=k;} continue; } int fc=e->fc<0?(pg+1)&255:e->fc,t2=tc+2; if(t2>MT)continue; int*b=&bt[(e->to*256+fc)*256+e->o8]; if(*b<=t2)continue; *b=t2; if(n>=cap)continue; q[n]=(N){e->to,fc,e->o8,t2,i,k,tc}; nx[n]=hd[t2]; hd[t2]=n++; } }
 char o[900]; int p=0; for(int z=0;z<2;z++){ int i=z?dp:bp,k=z?de:be; if(i<0)continue; int c[60],m=0; int tt=z?bd-1-T[k].done:best-1; for(int j=i;q[j].par>=0;j=q[j].par)c[m++]=j; p+=sprintf(o+p," %s",z?"| text:":""); while(m--)p+=sprintf(o+p,"%04X@%d ",T[q[c[m]].e].ad,q[c[m]].at); p+=sprintf(o+p,"%04X@%d",T[k].ad,tt); }
 #pragma omp critical
 { printf("fc0 %02X: mode2 +%d text done +%d nodes %d:%s\n",fc0,best,bd,n,p?o:" none"); fflush(stdout);} free(bt);free(q);free(nx);free(hd); }
int main(int c,char**v){ FILE*f=fopen(v[1],"rb"); fseek(f,0,2); ne=ftell(f)/sizeof(E); rewind(f); T=malloc(ne*sizeof(E)); fread(T,sizeof(E),ne,f); f=fopen("tab.ctx","rb"); fread(&nc,4,1,f); fread(SG,4,nc,f); st=calloc(nc+1,4);en=calloc(nc+1,4); for(int i=0;i<ne;i++){ if(!i||T[i].from!=T[i-1].from)st[T[i].from]=i; en[T[i].from]=i+1; }
 for(int a=0;a<256;a++){ int*d=D8[a]; for(int i=0;i<256;i++)d[i]=99; int q[256],h=0,n=0; d[a]=0;q[n++]=a; while(h<n){int x=q[h++]; int y[]={(x+1)&255,(x-1)&255,(x<<1)&255,x>>1,6,0x32}; for(int k=0;k<6;k++)if(d[y[k]]==99){d[y[k]]=d[x]+1;q[n++]=y[k];}} }
 int MT=atoi(v[2]); if(getenv("O8"))O8=strtol(getenv("O8"),0,16);
 #pragma omp parallel for schedule(dynamic,1) num_threads(8)
 for(int i=3;i<c;i++)solve(strtol(v[i],0,16),MT,200); }
