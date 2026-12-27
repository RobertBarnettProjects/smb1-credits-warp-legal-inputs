// Minimal SMB (NROM) stepper: one call = one NMI handler = one game frame. Checked against Mesen RAM dumps.
#ifndef LIMIT
#define LIMIT 60000
#endif
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64;
#ifndef HOOK
#define HOOK
#endif
static u8 PRG[32768];
typedef struct { u8 ram[2048]; u8 a,x,y,s,p; } St;
typedef struct { St *z; u16 pc; u8 sh[2],pad[2],strobe,flip; int cyc,ramexec,dead; } M;
enum {C=1,Z=2,I=4,D=8,B=16,U=32,V=64,N=128};
static inline u8 rd(M*m,u16 a){
  if(a<0x2000) return m->z->ram[a&0x7ff];
  if(a>=0x8000) return PRG[a&0x7fff];
  if(a<0x4000){ if((a&7)==2){m->flip^=0x40; return 0x80|m->flip;} return 0; }
  if(a==0x4016||a==0x4017){int k=a&1; if(m->strobe) return 0x40|(m->pad[k]>>7); u8 r=m->sh[k]>>7; m->sh[k]=(m->sh[k]<<1)|1; return 0x40|r;}
  return a>>8;
}
static inline void wr(M*m,u16 a,u8 v){
  if(a<0x2000){m->z->ram[a&0x7ff]=v;return;}
  if(a==0x4014){m->cyc+=513;return;}
  if(a==0x4016){ if(v&1) m->strobe=1; else { if(m->strobe){m->sh[0]=m->pad[0];m->sh[1]=m->pad[1];} m->strobe=0;} }
}
#define z_ (m->z)
#define NZ(v) (z_->p=(z_->p&~(N|Z))|((v)&N)|((v)?0:Z))
static inline void push(M*m,u8 v){z_->ram[0x100+z_->s--]=v;}
static inline u8 pull(M*m){return z_->ram[0x100+(u8)++z_->s];}
static inline void adc(M*m,u8 v){int t=z_->a+v+(z_->p&C);z_->p=(z_->p&~(C|V))|(t>255?C:0)|((~(z_->a^v)&(z_->a^t)&0x80)?V:0);z_->a=t;NZ(z_->a);}
static inline void cmp(M*m,u8 r,u8 v){z_->p=(z_->p&~C)|(r>=v?C:0);u8 t=r-v;NZ(t);}
static inline u8 sh(M*m,int k,u8 v){int c=z_->p&C,n; u8 r; if(k==0){n=v>>7;r=v<<1;}else if(k==1){n=v>>7;r=(v<<1)|c;}else if(k==2){n=v&1;r=v>>1;}else{n=v&1;r=(v>>1)|(c<<7);} z_->p=(z_->p&~C)|n; NZ(r); return r;}
// returns 1 ok (reached idle loop), 0 dead/timeout
static int run_frame(M*m,int limit){
  for(;;){
    if(m->pc==0x8057) return 1;
    if(m->cyc>limit){m->dead=2;return 0;}
    if(m->pc>=0x2000&&m->pc<0x8000){m->dead=3;return 0;}
    if(m->pc<0x2000) m->ramexec++;
    HOOK u8 op=rd(m,m->pc++); int cc=op&3,aaa=op>>5,bbb=(op>>2)&7; u16 ea=0; m->cyc+=3;
#define ABS() (m->pc+=2, rd(m,m->pc-2)|(rd(m,m->pc-1)<<8))
#define ZP() rd(m,m->pc++)
    switch(op){
      case 0x00:{m->pc++;push(m,m->pc>>8);push(m,m->pc);push(m,z_->p|B|U);z_->p|=I;m->pc=PRG[0x7ffe]|(PRG[0x7fff]<<8);m->cyc+=4;continue;}
      case 0x20:{u8 lo=rd(m,m->pc++);push(m,m->pc>>8);push(m,m->pc);m->pc=lo|(rd(m,m->pc)<<8);m->cyc+=3;continue;}
      case 0x40:{z_->p=(pull(m)&~B)|U;m->pc=pull(m);m->pc|=pull(m)<<8;m->cyc+=3;continue;}
      case 0x60:{m->pc=pull(m);m->pc|=pull(m)<<8;m->pc++;m->cyc+=3;continue;}
      case 0x4c:{m->pc=ABS();continue;}
      case 0x6c:{u16 t=ABS();m->pc=rd(m,t)|(rd(m,(t&0xff00)|((t+1)&0xff))<<8);m->cyc+=2;continue;}
      case 0x08:push(m,z_->p|B|U);continue; case 0x28:z_->p=(pull(m)&~B)|U;continue;
      case 0x48:push(m,z_->a);continue; case 0x68:z_->a=pull(m);NZ(z_->a);continue;
      case 0x18:z_->p&=~C;continue; case 0x38:z_->p|=C;continue; case 0x58:z_->p&=~I;continue; case 0x78:z_->p|=I;continue;
      case 0xb8:z_->p&=~V;continue; case 0xd8:z_->p&=~D;continue; case 0xf8:z_->p|=D;continue;
      case 0x88:z_->y--;NZ(z_->y);continue; case 0xc8:z_->y++;NZ(z_->y);continue; case 0xca:z_->x--;NZ(z_->x);continue; case 0xe8:z_->x++;NZ(z_->x);continue;
      case 0x8a:z_->a=z_->x;NZ(z_->a);continue; case 0x98:z_->a=z_->y;NZ(z_->a);continue; case 0xa8:z_->y=z_->a;NZ(z_->y);continue; case 0xaa:z_->x=z_->a;NZ(z_->x);continue;
      case 0xba:z_->x=z_->s;NZ(z_->x);continue; case 0x9a:z_->s=z_->x;continue;
      case 0xea: case 0x1a: case 0x3a: case 0x5a: case 0x7a: case 0xda: case 0xfa: continue;
      case 0x02: case 0x12: case 0x22: case 0x32: case 0x42: case 0x52: case 0x62: case 0x72: case 0x92: case 0xb2: case 0xd2: case 0xf2: m->dead=1;return 0;
      case 0x80: case 0x82: case 0x89: case 0xc2: case 0xe2: m->pc++;continue;
      case 0x24: case 0x2c:{u8 v=rd(m,op==0x24?ZP():ABS());z_->p=(z_->p&~(N|V|Z))|(v&(N|V))|((v&z_->a)?0:Z);continue;}
      case 0x0b: case 0x2b:{z_->a&=rd(m,m->pc++);NZ(z_->a);z_->p=(z_->p&~C)|(z_->a>>7);continue;}
      case 0x4b:{z_->a&=rd(m,m->pc++);z_->a=sh(m,2,z_->a);continue;}
      case 0xcb:{u8 v=rd(m,m->pc++),t=z_->a&z_->x;z_->p=(z_->p&~C)|(t>=v?C:0);z_->x=t-v;NZ(z_->x);continue;}
      case 0x6b: case 0x8b: case 0xab: case 0x93: case 0x9b: case 0x9c: case 0x9e: case 0x9f: case 0xbb: m->dead=4;return 0; // unstable: never relied on
      case 0xeb: adc(m,~rd(m,m->pc++));continue;
    }
    if((op&0x1f)==0x10){ int f=(int[]){N,V,C,Z}[op>>6]; int8_t d=rd(m,m->pc++); if(((z_->p&f)!=0)==((op>>5)&1)){m->pc+=d;m->cyc++;} continue; }
    // addressing
    int imm=0,acc=0; u8 ix=((op&0xc0)==0x80&&(cc>=2))?z_->y:z_->x; // LDX/STX/LAX/SAX use Y
    if(cc==1||cc==3) switch(bbb){
      case 0:{u8 t=ZP()+z_->x;ea=rd(m,t)|(rd(m,(u8)(t+1))<<8);m->cyc+=3;break;}
      case 1:ea=ZP();break; case 2:ea=m->pc++;imm=1;break; case 3:ea=ABS();m->cyc++;break;
      case 4:{u8 t=ZP();ea=(rd(m,t)|(rd(m,(u8)(t+1))<<8))+z_->y;m->cyc+=2;break;}
      case 5:ea=(u8)(ZP()+(cc==3?ix:z_->x));m->cyc++;break; case 6:ea=ABS()+z_->y;m->cyc++;break; case 7:ea=ABS()+(cc==3?ix:z_->x);m->cyc++;break; }
    else switch(bbb){
      case 0:ea=m->pc++;imm=1;break; case 1:ea=ZP();break; case 2:acc=1;break; case 3:ea=ABS();m->cyc++;break;
      case 5:ea=(u8)(ZP()+(cc==2?ix:z_->x));m->cyc++;break; case 7:ea=ABS()+(cc==2?ix:z_->x);m->cyc++;break; default:m->dead=5;return 0; }
    if(cc==0){ switch(aaa){
        case 4:wr(m,ea,z_->y);break; case 5:z_->y=rd(m,ea);NZ(z_->y);break;
        case 6:if(bbb==5||bbb==7){rd(m,ea);break;}cmp(m,z_->y,rd(m,ea));break; case 7:if(bbb==5||bbb==7){rd(m,ea);break;}cmp(m,z_->x,rd(m,ea));break;
        default:rd(m,ea);} continue; }
    if(cc==1){ if(aaa==4){wr(m,ea,z_->a);continue;} u8 v=rd(m,ea); switch(aaa){
        case 0:z_->a|=v;NZ(z_->a);break; case 1:z_->a&=v;NZ(z_->a);break; case 2:z_->a^=v;NZ(z_->a);break; case 3:adc(m,v);break;
        case 5:z_->a=v;NZ(v);break; case 6:cmp(m,z_->a,v);break; case 7:adc(m,~v);break;} continue; }
    if(cc==2){ if(aaa==4){wr(m,ea,z_->x);continue;} if(aaa==5){z_->x=rd(m,ea);NZ(z_->x);continue;}
        if(acc){z_->a=sh(m,aaa,z_->a);continue;} u8 v=rd(m,ea); m->cyc+=2; if(aaa<4)v=sh(m,aaa,v);else{v+=aaa==6?-1:1;NZ(v);} wr(m,ea,v); continue; }
    if(aaa==4){wr(m,ea,z_->a&z_->x);continue;} if(aaa==5){z_->a=z_->x=rd(m,ea);NZ(z_->a);continue;}
    { u8 v=rd(m,ea); m->cyc+=3; if(aaa<4)v=sh(m,aaa,v);else v+=aaa==6?-1:1; wr(m,ea,v);
      switch(aaa){case 0:z_->a|=v;NZ(z_->a);break;case 1:z_->a&=v;NZ(z_->a);break;case 2:z_->a^=v;NZ(z_->a);break;case 3:adc(m,v);break;case 6:cmp(m,z_->a,v);break;case 7:adc(m,~v);break;} }
  }
}
// state is "at $8082, return address pushed". Advances to the same point next frame.
static int step(St*s,u8 p1,u8 p2,int *ramexec,int *cyc,int *dead){
  M m; memset(&m,0,sizeof m); m.z=s; m.pc=0x8082; m.pad[0]=p1; m.pad[1]=p2;
  int ok=run_frame(&m,LIMIT); if(ramexec)*ramexec=m.ramexec; if(cyc)*cyc=m.cyc; if(dead)*dead=m.dead;
  if(ok){M*mm=&m; (void)mm; s->ram[0x100+s->s--]=0x80; s->ram[0x100+s->s--]=0x57; s->ram[0x100+s->s--]=(s->p&~B)|U; s->p|=I;}
  return ok; }
static void load_rom(const char*f){FILE*h=fopen(f,"rb");if(!h){perror(f);exit(1);}fseek(h,16,0);if(fread(PRG,1,32768,h)!=32768)exit(1);fclose(h);}
typedef struct {u32 frame;u8 a,x,y,s,p,p1,p2,pad;u8 ram[2048];} Rec;
