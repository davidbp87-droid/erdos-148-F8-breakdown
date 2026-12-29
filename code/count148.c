// Exact count of 1 = sum 1/n_i, n_1<...<n_k, split by first two denominators.
// DFS on remainder a/b; last two terms counted by divisors u of b^2:
// 1/x+1/y=a/b, x<y  <=>  u=ax-b, v=ay-b, uv=b^2, u<b, u=-b (mod a), x>=mind.
// (then a | v+b automatically since gcd(a,b)=1; verifier checks this separately)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef __int128 i128; typedef unsigned __int128 u128;
long long nodes=0, divgen=0, sols=0;
u128 maxb=0;
typedef struct { int nf; long long p[24]; int e[24]; } Fac;
static u128 ugcd(u128 a,u128 b){while(b){u128 t=a%b;a=b;b=t;}return a;}
static Fac mergefac(Fac F,long long d,u128 g){
 long long dd=d;
 for(long long p=2;p*p<=dd;p++) if(dd%p==0){int c=0;while(dd%p==0){dd/=p;c++;}
   int i; for(i=0;i<F.nf;i++) if(F.p[i]==p){F.e[i]+=c;break;} if(i==F.nf){F.p[F.nf]=p;F.e[F.nf]=c;F.nf++;}}
 if(dd>1){int i; for(i=0;i<F.nf;i++) if(F.p[i]==dd){F.e[i]++;break;} if(i==F.nf){F.p[F.nf]=dd;F.e[F.nf]=1;F.nf++;}}
 for(int i=0;i<F.nf;i++) while(F.e[i]>0 && g%(u128)F.p[i]==0){g/=F.p[i];F.e[i]--;}
 int w=0; for(int i=0;i<F.nf;i++) if(F.e[i]>0){F.p[w]=F.p[i];F.e[w]=F.e[i];w++;} F.nf=w;
 // sort by p descending for pruning
 for(int i=0;i<F.nf;i++) for(int j=i+1;j<F.nf;j++) if(F.p[j]>F.p[i]){long long tp=F.p[i];F.p[i]=F.p[j];F.p[j]=tp;int te=F.e[i];F.e[i]=F.e[j];F.e[j]=te;}
 return F;
}
static u128 Aglob,Bglob,Ulob; static unsigned long long Amod,Target;
static void gen(int idx,u128 u,unsigned long long umod,const Fac*F){
 if(u>=Bglob) return;
 if(idx==F->nf){ divgen++; if(umod==Target && u>=Ulob) sols++; return; }
 long long p=F->p[idx]; int e=2*F->e[idx];
 u128 cur=u; unsigned long long cm=umod;
 for(int i=0;i<=e;i++){ gen(idx+1,cur,cm,F); if(cur>=Bglob/(u128)p && i<e){ /* next exceeds */ if(i+1<=e){ /* still need loop end */ } break; } cur*=p; cm=(unsigned long long)((u128)cm*p%Amod); }
}

#ifndef MITM_THRESH
#define MITM_THRESH 2000
#endif
typedef struct { u128 u; unsigned long long r; } Div;
static Div *buf1=NULL,*buf2=NULL; static size_t cap1=0,cap2=0,n1,n2;
static int cmpdiv(const void*x,const void*y){const Div*A=x,*B=y; if(A->r!=B->r)return A->r<B->r?-1:1; if(A->u!=B->u)return A->u<B->u?-1:1; return 0;}
static long long egcd_inv(unsigned long long a,unsigned long long mod){ // gcd=1
 i128 old_r=a,r=mod,old_s=1,s=0;
 while(r){i128 q=old_r/r,t; t=r;r=old_r-q*r;old_r=t; t=s;s=old_s-q*s;old_s=t;}
 long long res=(long long)(old_s%(i128)mod); if(res<0)res+=mod; return res;
}
// generate divisors for fac indices in mask group
static Fac *gF; static int gidx[24],gn;
static void genlist(int pos,u128 u,unsigned long long umod,Div**buf,size_t*cap,size_t*n){
 if(u>=Bglob) return;
 if(pos==gn){ if(*n>=*cap){*cap=*cap?*cap*2:1024; *buf=realloc(*buf,*cap*sizeof(Div));} (*buf)[*n].u=u; (*buf)[*n].r=umod; (*n)++; return; }
 int i=gidx[pos]; long long pr=gF->p[i]; int e=2*gF->e[i];
 u128 cur=u; unsigned long long cm=umod;
 for(int j=0;j<=e;j++){ genlist(pos+1,cur,cm,buf,cap,n); if(cur>=Bglob/(u128)pr) break; cur*=pr; cm=(unsigned long long)((u128)cm*pr%Amod); }
}
static void count_mitm(Fac F){
 // split balancing log(2e+1)
 int idx1[24],idx2[24],m1=0,m2=0; double l1=0,l2=0;
 for(int i=0;i<F.nf;i++){ double w=log(2*F.e[i]+1); if(l1<=l2){idx1[m1++]=i;l1+=w;}else{idx2[m2++]=i;l2+=w;} }
 gF=&F; gn=m2; memcpy(gidx,idx2,sizeof(int)*m2); n2=0; genlist(0,1,1%Amod,&buf2,&cap2,&n2);
 qsort(buf2,n2,sizeof(Div),cmpdiv);
 gn=m1; memcpy(gidx,idx1,sizeof(int)*m1); n1=0; genlist(0,1,1%Amod,&buf1,&cap1,&n1);
 divgen+=n1+n2;
 for(size_t i=0;i<n1;i++){
   unsigned long long u1mod=buf1[i].r;
   unsigned long long need=(unsigned long long)((u128)Target*egcd_inv(u1mod,Amod)%Amod);
   u128 umax=(Bglob-1)/buf1[i].u;
   u128 umin= Ulob? (Ulob+buf1[i].u-1)/buf1[i].u : 0;
   // lower bound (need,umin), upper bound (need,umax] 
   size_t lo=0,hi=n2;
   while(lo<hi){size_t mid=(lo+hi)/2; if(buf2[mid].r<need||(buf2[mid].r==need&&buf2[mid].u<umin))lo=mid+1;else hi=mid;}
   size_t start=lo; lo=start;hi=n2;
   while(lo<hi){size_t mid=(lo+hi)/2; if(buf2[mid].r<need||(buf2[mid].r==need&&buf2[mid].u<=umax))lo=mid+1;else hi=mid;}
   sols+=lo-start;
 }
}
static void dfs(u128 a,u128 b,long long mind,int terms,Fac F){
 nodes++; if(b>maxb)maxb=b;
 if(terms==2){
   if(a>=(u128)1<<63){fprintf(stderr,"a too large\n");exit(1);}
   Aglob=a;Bglob=b;Amod=(unsigned long long)a;Target=(Amod-(unsigned long long)(b%a))%Amod;
   i128 lo=(i128)a*mind-(i128)b; Ulob= lo>0?(u128)lo:0;
   long long D=1; for(int i=0;i<F.nf;i++){D*=2*F.e[i]+1; if(D>100000000LL)break;}
   if(D>=MITM_THRESH) count_mitm(F); else gen(0,1,1%Amod,&F); return;
 }
 long long lo=(long long)(b/a)+1; if(lo<mind)lo=mind;
 long long hi=(long long)((u128)terms*b/a);
 for(long long d=lo;d<=hi;d++){ u128 na=a*d-b,nb=b*d,g=ugcd(na,nb); dfs(na/g,nb/g,d+1,terms-1,mergefac(F,d,g)); }
}
static int Kglob,Pglob; static FILE* ckf;
static unsigned long long donekeys[100000]; static int ndone=0;
static unsigned long long keyof(long long*pre,int P){unsigned long long k=0;for(int i=0;i<P;i++)k=k*1024+(unsigned long long)pre[i];return k;}
static void taskgen(int depth,u128 a,u128 b,long long mind,Fac F,long long*pre){
 if(depth==Pglob){
   unsigned long long key=keyof(pre,Pglob);
   for(int i=0;i<ndone;i++) if(donekeys[i]==key){printf("skip");for(int j=0;j<Pglob;j++)printf(" %lld",pre[j]);printf("\n");fflush(stdout);return;}
   {const char* sf=getenv("SKIP_PREFIX"); if(sf){long long want[8];int nw=0;char buf[128];strncpy(buf,sf,127);buf[127]=0;char*tok=strtok(buf,",");while(tok&&nw<8){want[nw++]=atol(tok);tok=strtok(NULL,",");}int match=1;for(int j=0;j<nw&&j<Pglob;j++)if(pre[j]!=want[j])match=0; if(match)return;}}
   {const char* pf=getenv("PREFIX_FILTER"); if(pf){long long want[8];int nw=0;char buf[128];strncpy(buf,pf,127);buf[127]=0;char*tok=strtok(buf,",");while(tok&&nw<8){want[nw++]=atol(tok);tok=strtok(NULL,",");}int match=1;for(int j=0;j<nw&&j<Pglob;j++)if(pre[j]!=want[j])match=0; if(!match)return;}}
   nodes=divgen=sols=0; maxb=0;
   dfs(a,b,mind,Kglob-Pglob,F);
   for(int j=0;j<Pglob;j++)fprintf(ckf,"%lld ",pre[j]);
   fprintf(ckf,"%lld %lld %lld\n",sols,nodes,divgen); fflush(ckf);
   printf("k=%d",Kglob);for(int j=0;j<Pglob;j++)printf(" %lld",pre[j]);
   printf(" sols=%lld nodes=%lld divgen=%lld\n",sols,nodes,divgen);fflush(stdout);
   return;
 }
 int terms=Kglob-depth;
 long long lo=(long long)(b/a)+1; if(lo<mind)lo=mind;
 long long hi=(long long)((u128)terms*b/a);
 if(depth==0 && getenv("LO1")) lo=atol(getenv("LO1"));
 if(depth==0 && getenv("HI1")) hi=atol(getenv("HI1"));
 for(long long d=lo;d<=hi;d++){
   u128 na=a*d-b,nb=b*d,g=ugcd(na,nb);
   pre[depth]=d;
   taskgen(depth+1,na/g,nb/g,d+1,mergefac(F,d,g),pre);
 }
}
int main(int argc,char**argv){
 Kglob=atoi(argv[1]); const char* ckpt=argv[2]; Pglob=argc>3?atoi(argv[3]):3;
 FILE* f=fopen(ckpt,"r"); if(f){char line[512]; while(fgets(line,sizeof line,f)){long long pre[8]; char*ptr=line; int ok=1; for(int i=0;i<Pglob;i++){char*end;pre[i]=strtoll(ptr,&end,10); if(end==ptr)ok=0; ptr=end;} if(ok&&ndone<100000)donekeys[ndone++]=keyof(pre,Pglob);} fclose(f);}
 ckf=fopen(ckpt,"a"); if(!ckf){perror("ckpt");return 1;}
 long long pre[8]={0}; Fac F={0};
 taskgen(0,1,1,2,F,pre);
 fclose(ckf); return 0;
}
