/* search <units> <state in|-> <state out> <seconds> <seed> <trace>...
 * Searches for the link order, and the padding between the outside overlay's objects, with the fewest instruction cache
 * misses: simulated annealing, scored by replaying the traces through the 16 KB direct-mapped cache. See README.md.
 * State files have a line "<object> <padding before it>" for each object, in link order.
 * Environment: FIXLAST and FIXLAST1 = comma-separated objects that stay last in core and in the overlay, PADMAX = most
 * padding in bytes, TEMP = starting temperature in misses, EUSH = also score EU's layout, 0x30 later after 53F0.c. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef struct{char p[120];uint32_t a,n;int seg;int hot;}O;
static O o[400];static int no;typedef struct{uint16_t o;uint16_t len;uint32_t off;}R;static R*T;static long NT;
static int ord[2][400],n[2];static int pad[400];static uint32_t base[2],nb[400];
static int CF;static int i53=-1;
static uint32_t tags[512];
static void place(int cf){for(int s=0;s<2;s++){uint32_t c=base[s]+(cf&&s==1?0x30:0);for(int k=0;k<n[s];k++){int x=ord[s][k];c+=pad[x];nb[x]=c;c+=o[x].n;if(cf&&x==i53)c+=0x30;}}}
static uint64_t replay(void){memset(tags,0xff,sizeof tags);uint64_t m=0;const R*r=T,*e=T+NT;for(;r<e;r++){uint32_t s=nb[r->o]+r->off,l=s>>5,h=(s+r->len-1)>>5;do{uint32_t*t=&tags[l&511];if(*t!=l){*t=l;m++;}}while(++l<=h);}return m;}
static double cost(void){double c=0;for(int cf=0;cf<=CF;cf++){place(cf);c+=replay();}return c/(CF+1);}
static int find(const char*p){for(int i=0;i<no;i++)if(!strcmp(o[i].p,p))return i;return -1;}
static void save(const char*f){FILE*g=fopen(f,"w");for(int s=0;s<2;s++)for(int k=0;k<n[s];k++)fprintf(g,"%s %d\n",o[ord[s][k]].p,pad[ord[s][k]]);fclose(g);}
int main(int c,char**v){FILE*f=fopen(v[1],"r");char L[400],p[120],nm[200];uint32_t a,b;
 while(fgets(L,400,f)){if(sscanf(L,"%x %x %119s %199s",&a,&b,p,nm)!=4)continue;int i=no?no-1:-1;if(i<0||strcmp(o[i].p,p)){i=no++;strcpy(o[i].p,p);o[i].a=a;o[i].seg=a<0x8006f000?0:a<0x80200000?1:2;}o[i].n=b-o[i].a;}fclose(f);
 base[0]=base[1]=~0u;for(int i=0;i<no;i++){if(o[i].seg<2){if(o[i].a<base[o[i].seg])base[o[i].seg]=o[i].a;int s=o[i].seg;ord[s][n[s]++]=i;}else nb[i]=o[i].a;
   if(i+1<no&&o[i+1].seg==o[i].seg&&o[i].a+o[i].n!=o[i+1].a)pad[i+1]=o[i+1].a-o[i].a-o[i].n;}
 i53=find("src/core/53F0.c.o");CF=getenv("EUSH")!=NULL;
 static int16_t own[1<<19];memset(own,0xff,sizeof own);for(int i=0;i<no;i++)for(uint32_t l=(o[i].a&0x7fffff)>>4;l<=((o[i].a+o[i].n-1)&0x7fffff)>>4;l++)own[l]=i;
 long cap=1<<22,unk=0;T=malloc(cap*sizeof(R));
 for(int q=6;q<c;q++){f=fopen(v[q],"rb");fseek(f,2080,SEEK_SET);static uint32_t B[3*65536];size_t g;
  R w[8];int nw=0;
  while((g=fread(B,12,65536,f))>0)for(size_t i=0;i<g;i++){uint32_t s=B[3*i]&0x7fffff,e=B[3*i+1]&0x7fffff,t=B[3*i+2]>>28;if(t)continue;
   while(s<e){int x=own[s>>4];if(x<0){unk++;break;}uint32_t oe=(o[x].a&0x7fffff)+o[x].n,ee=e<oe?e:oe;R r={x,(uint16_t)(ee-s),s-(o[x].a&0x7fffff)};
    /* always-hit filter */int drop=0;uint32_t lo=r.off,hi=r.off+r.len;for(int k=nw-1;k>=0;k--){if(w[k].o!=r.o)break;uint32_t wl=w[k].off,wh=wl+w[k].len;if(wl<lo)lo=wl;if(wh>hi)hi=wh;if(hi-lo>16384-64)break;if(wl<=r.off&&wh>=r.off+r.len){drop=1;break;}}
    if(!drop){if(NT==cap){cap*=2;T=realloc(T,cap*sizeof(R));}T[NT++]=r;o[x].hot++;}
    if(nw==8){memmove(w,w+1,sizeof(R)*7);nw=7;}w[nw++]=r;s=ee;}}
  fclose(f);}
 if(strcmp(v[2],"-")){f=fopen(v[2],"r");int k[2]={0,0},pd;while(fgets(L,400,f)){if(sscanf(L,"%119s %d",p,&pd)!=2)continue;int i=find(p);if(i<0){fprintf(stderr,"? %s\n",p);continue;}if(o[i].seg>1)continue;ord[o[i].seg][k[o[i].seg]++]=i;pad[i]=pd;}fclose(f);if(k[0]!=n[0]||k[1]!=n[1]){fprintf(stderr,"state mismatch %d/%d %d/%d\n",k[0],n[0],k[1],n[1]);return 1;}}
 int nlast=0;if(getenv("FIXLAST")){char*z=strdup(getenv("FIXLAST"));for(char*t=strtok(z,",");t;t=strtok(NULL,",")){int i=find(t),k;for(k=0;ord[0][k]!=i;k++);memmove(&ord[0][k],&ord[0][k+1],sizeof(int)*(n[0]-k-1));ord[0][n[0]-1]=i;nlast++;}}
 int nl1=0;if(getenv("FIXLAST1")){char*z=strdup(getenv("FIXLAST1"));for(char*t=strtok(z,",");t;t=strtok(NULL,",")){int i=find(t),k;for(k=0;ord[1][k]!=i;k++);memmove(&ord[1][k],&ord[1][k+1],sizeof(int)*(n[1]-k-1));ord[1][n[1]-1]=i;nl1++;}}
 if(pad[ord[1][1]]<0x100)pad[ord[1][1]]=0x100;
 int padmax=getenv("PADMAX")?atoi(getenv("PADMAX")):0x1500;
 clock_t t0=clock();double cur=cost(),st=cur,best=cur;double one=(clock()-t0)/(double)CLOCKS_PER_SEC;
 printf("records %ld unk %ld start %.0f  (%.1f ms/eval)\n",NT,unk,cur,one*1e3);fflush(stdout);if(atof(v[4])<=0){return 0;}
 srand(atoi(v[5]));double bud=atof(v[4]);static int hot[400];int nh=0;for(int i=0;i<no;i++)if(o[i].seg<2&&o[i].hot&&strcmp(o[i].p,"src/core/1050.c.o"))hot[nh++]=i;
 long it=0;double T0=getenv("TEMP")?atof(getenv("TEMP")):cur*0.003;double t;struct timespec A0,A1;clock_gettime(CLOCK_MONOTONIC,&A0);
 while(clock_gettime(CLOCK_MONOTONIC,&A1),(t=(A1.tv_sec-A0.tv_sec)+(A1.tv_nsec-A0.tv_nsec)*1e-9)<bud){double temp=T0*pow(0.01,t/bud);int so[2][400],sp[400];memcpy(so,ord,sizeof so);memcpy(sp,pad,sizeof sp);
  int x=hot[rand()%nh],s=o[x].seg,k=rand()%100;int lim=s==0?n[0]-nlast:n[1]-nl1;if(s==1&&x==ord[1][0])continue;int from;for(from=0;ord[s][from]!=x;from++);
  if(from>=lim&&!(s==1&&k<55))continue;
  if(s==1&&k<55){int tot=0;for(int j=0;j<n[1];j++)tot+=pad[ord[1][j]];int d=(rand()%64+1)*16*(rand()%2?1:-1);if(rand()%2)d=(d/16>0?1:-1)*16*(rand()%6+1);
    if(pad[x]+d<0)d=-pad[x];if(!d)continue;
    if(rand()%2){/* keep later objects */int y=from+1+rand()%4;if(y<n[1]){int z=ord[1][y];if(pad[z]-d<0)d=pad[z];pad[z]-=d;tot-=d;}}
    if(tot+d>padmax)continue;pad[x]+=d;if(!d)continue;}
  else if(k<80){int to=rand()%lim;if(to==0)to=1;if(to==from)continue;if(from<to)memmove(&ord[s][from],&ord[s][from+1],sizeof(int)*(to-from));else memmove(&ord[s][to+1],&ord[s][to],sizeof(int)*(from-to));ord[s][to]=x;}
  else{int to=rand()%lim;if(to==0)to=1;if(to==from)continue;int y=ord[s][to];ord[s][to]=x;ord[s][from]=y;}
  if(pad[ord[1][1]]<0x100){memcpy(ord,so,sizeof so);memcpy(pad,sp,sizeof sp);continue;}double nc=cost();it++;if(nc<=cur||exp((cur-nc)/temp)>rand()/(double)RAND_MAX){cur=nc;if(nc<best){best=nc;save(v[3]);}}else{memcpy(ord,so,sizeof so);memcpy(pad,sp,sizeof sp);}}
 printf("iters %ld best %.0f of %.0f (%.1f%%)\n",it,best,st,100*best/st);return 0;}
