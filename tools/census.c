#include "stdio.h"
static int TR=0; static int FIRST=0; static unsigned char RA,RX,RY,RS; 
#define HOOK if(m->pc==0x6fc&&!FIRST){FIRST=1;RA=m->z->a;RX=m->z->x;RY=m->z->y;RS=m->z->s;} if(TR)printf("%04X ",m->pc);
#define LIMIT 120000
#include "cpu.h"
// census ROM base route(START 2600) frame : legal pairs at that frame, effect vs idle after 1 idle frame
static Rec R[9000]; static char ln[60000];
static int lg(int b){return (b&3)!=3&&(b&12)!=12;}
int main(int c,char**v){ load_rom(v[1]); FILE*f=fopen(v[2],"rb"); int n=0; while(n<9000&&fread(&R[n],sizeof(Rec),1,f)==1)n++; int S=2600,i=0; while(R[i].frame<S)i++; St s; memcpy(s.ram,R[i].ram,2048);s.a=R[i].a;s.x=R[i].x;s.y=R[i].y;s.s=R[i].s;s.p=R[i].p; f=fopen(v[3],"r"); fgets(ln,60000,f); char*w=strchr(ln,':')+1; unsigned a,b; int q,t=S,T=atoi(v[4]); 
 while(t<T&&sscanf(w," %x/%x%n",&a,&b,&q)==2){ w+=q; if(a==0x20&&b==0xaa){ printf("t=%d call ($08)=%02X%02X\n",t,s.ram[9],s.ram[8]); } FIRST=0; step(&s,a,b,0,0,0); t++; if(t>3895&&t<3901){printf("t %d regs at 06FC: %d A%02X X%02X Y%02X S%02X mode %02X\n",t,FIRST,RA,RX,RY,RS,s.ram[0x770]);} }
 printf("06FC.. :"); for(int k=0x6f8;k<0x712;k++)printf(" %02X",s.ram[k]); printf("\nzp:"); for(int k=0;k<256;k++)printf("%s%02X",k%16?" ":"\n",s.ram[k]); printf("\nstack:"); for(int k=0x100;k<0x200;k++)printf("%s%02X",k%16?" ":"\n",s.ram[k]); printf("\n");
 St I=s; if(!step(&I,0x88,9,0,0,0)){printf("idle dies\n");return 0;} FIRST=0; St I2=I; step(&I2,0x88,9,0,0,0); printf("next regs A%02X X%02X Y%02X\n",RA,RX,RY); int al=0; 
 for(int A=0;A<256;A++)if(lg(A))for(int BB=0;BB<256;BB++)if(lg(BB)){ St z=s; if(!step(&z,A,BB,0,0,0))continue; St z1=z; if(!step(&z1,0x88,9,0,0,0))continue; al++; char o[4000]; int p=0,cnt=0; for(int k=0;k<2048;k++){ if(k==0x6fc||k==0x6fd||k==0x74a||k==0x74b||(k>=0x1e0&&k<0x200)||(k>=0x100&&k<0x110))continue; if(z1.ram[k]!=I2.ram[k]){ cnt++; if(cnt<9)p+=sprintf(o+p," %03X:%02X>%02X",k,I2.ram[k],z1.ram[k]); } } if(cnt)printf("EFF %02X/%02X n%d%s\n",A,BB,cnt,o); }
 printf("alive pairs %d\n",al); }
