#define LIMIT 120000
#include "cpu.h"
// lagmap ROM dump START routefile line : prints "p1 lag" per game frame (route with optional second pad file)
static Rec A[6000]; static char ln[60000];
int main(int c,char**v){ load_rom(v[1]); FILE*f=fopen(v[2],"rb"); int n=0; while(n<6000&&fread(&A[n],sizeof(Rec),1,f)==1)n++; int i=0; while(A[i].frame<atoi(v[3]))i++; St s; memcpy(s.ram,A[i].ram,2048);s.a=A[i].a;s.x=A[i].x;s.y=A[i].y;s.s=A[i].s;s.p=A[i].p; f=fopen(v[4],"r"); for(int k=0;k<=atoi(v[5]);k++)fgets(ln,sizeof ln,f); char*w=strchr(ln,':')+1; char tk[32]; int q; while(sscanf(w," %31s%n",tk,&q)==1){ w+=q; unsigned a=0,b=0; sscanf(tk,"%x/%x",&a,&b); int cy=0; if(!step(&s,a,b,0,&cy,0)){fprintf(stderr,"stop\n");break;} printf("%02X %02X %d\n",a,b,cy>31868); } }
