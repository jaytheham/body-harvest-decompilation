/* prof <trace> <units.tsv> <updates> [top]: per-function instructions and direct-mapped icache misses per update */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define NL (1u<<18)
typedef struct { uint32_t a,b; char obj[160], name[120]; uint64_t ins, miss; } U;
static U *u; static int nu; static int32_t owner[NL]; static uint32_t dm[512];
static int cmp(const void*x,const void*y){const U*a=*(U**)x,*b=*(U**)y; double ca=a->ins+40.0*a->miss, cb=b->ins+40.0*b->miss; return ca<cb?1:ca>cb?-1:0;}
int main(int c, char**v){ double upd=atof(v[3]); int top=c>4?atoi(v[4]):60;
  memset(owner,0xff,sizeof owner); u=calloc(20000,sizeof(U));
  FILE*f=fopen(v[2],"r"); char line[512];
  while(fgets(line,sizeof line,f)){U*x=&u[nu]; if(sscanf(line,"%x\t%x\t%159s\t%119s",&x->a,&x->b,x->obj,x->name)==4){for(uint32_t l=(x->a&0x7fffff)>>5;l<=((x->b-1)&0x7fffff)>>5;l++) if(owner[l]<0) owner[l]=nu; nu++;}}
  fclose(f); U*unk=&u[nu]; strcpy(unk->name,"?"); strcpy(unk->obj,"?");
  f=fopen(v[1],"rb"); fseek(f,32,SEEK_SET); uint32_t init[512]; fread(init,4,512,f);
  for(int i=0;i<512;i++) dm[i]= init[i]!=0xffffffffu ? ((init[i]&0x7fffff)>>5)+1 : 0;
  fseek(f,2080,SEEK_SET); static uint32_t buf[3*65536]; size_t got; uint64_t ti=0,tm=0;
  while((got=fread(buf,12,65536,f))>0) for(size_t i=0;i<got;i++){
    uint32_t a=buf[3*i],b=buf[3*i+1],t=buf[3*i+2]>>28,cn=buf[3*i+2]&0x0fffffff; if(t!=0) continue;
    uint32_t l0=(a&0x7fffff)>>5,l1=((b-1)&0x7fffff)>>5;
    for(uint32_t k=0;k<cn;k++) for(uint32_t l=l0;l<=l1;l++){ uint32_t idx=l&511; if(dm[idx]!=l+1){dm[idx]=l+1; tm++; int32_t o=owner[l]; (o>=0?&u[o]:unk)->miss++;} }
    /* instructions: attribute per line owner */
    for(uint32_t l=l0;l<=l1;l++){ uint32_t s=l==l0?a:(l<<5)|(a&0xff800000), e=l==l1?b:((l+1)<<5)|(a&0xff800000); int32_t o=owner[l]; uint64_t n=(uint64_t)(e-s)/4*cn; (o>=0?&u[o]:unk)->ins+=n; ti+=n; }
  }
  printf("per update: instr %.0f  icache misses %.0f\n", ti/upd, tm/upd);
  U**p=malloc((nu+1)*sizeof(U*)); for(int i=0;i<=nu;i++)p[i]=&u[i]; qsort(p,nu+1,sizeof(U*),cmp);
  printf("%-44s %9s %7s %9s  obj\n","function","instr/u","miss/u","est cyc/u");
  for(int i=0;i<top;i++) printf("%-44s %9.0f %7.0f %9.0f  %s\n",p[i]->name,p[i]->ins/upd,p[i]->miss/upd,(p[i]->ins+40.0*p[i]->miss)/upd,p[i]->obj);
}
