#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define K 9
#define OFF 400
#define SZ 1200
int A[K];
unsigned long long rngstate;
unsigned long long rnd(){rngstate^=rngstate<<13;rngstate^=rngstate>>7;rngstate^=rngstate<<17;return rngstate;}
int sidon(int*A){
  int seen[2000]={0};
  for(int i=0;i<K;i++)for(int j=i;j<K;j++){int s=A[i]+A[j]+500; if(s<0||s>=2000||seen[s])return 0; seen[s]=1;}
  return 1;
}
// score: contiguous blocked run containing hull, plus small bonus for blocked in [lo-20,hi+20]
double score(int*A,int*run,int*lo,int*hi){
  static unsigned char B[SZ];
  memset(B,0,SZ);
  for(int i=0;i<K;i++)B[A[i]+OFF]=1;
  for(int i=0;i<K;i++)for(int j=0;j<K;j++){
    if(((A[i]+A[j])&1)==0)B[(A[i]+A[j])/2+OFF]=1;
    for(int t=0;t<K;t++){int x=A[i]+A[j]-A[t]+OFF; if(x>=0&&x<SZ)B[x]=1;}
  }
  int mn=A[0],mx=A[K-1];
  int l=mn; while(l-1+OFF>=0&&B[l-1+OFF])l--;
  int h=l; while(h+1+OFF<SZ&&B[h+1+OFF])h++;
  if(h<mx){ // hole in hull: penalize by holes in hull
    int holes=0; for(int x=mn;x<=mx;x++) if(!B[x+OFF])holes++;
    *run=0;*lo=l;*hi=h;
    return -holes*2.0 + (h-l+1)*0.01;
  }
  *run=h-l+1;*lo=l;*hi=h;
  int bonus=0; for(int x=l-30;x<=h+30;x++) if(x+OFF>=0&&x+OFF<SZ&&B[x+OFF])bonus++;
  return *run + bonus*0.001;
}
int cmp(const void*a,const void*b){return *(int*)a-*(int*)b;}
int main(int argc,char**argv){
  rngstate=strtoull(argv[1],0,10)*2654435761ULL+1;
  long iters=atol(argv[2]);
  int bestrun=0; int bestA[K];
  for(long restart=0;restart<iters/200000+1;restart++){
    // random sidon
    int tries=0; A[0]=0; int cnt=1;
    while(cnt<K&&tries++<100000){
      int x=rnd()%220; int dup=0; for(int i=0;i<cnt;i++)if(A[i]==x)dup=1;
      if(dup)continue;
      int B[K]; memcpy(B,A,sizeof(A)); B[cnt]=x; qsort(B,cnt+1,4,cmp);
      // sidon check partial
      int ok=1; int seen[2000]={0};
      for(int i=0;i<=cnt&&ok;i++)for(int j=i;j<=cnt;j++){int s=B[i]+B[j]+500; if(seen[s])ok=0; seen[s]=1;}
      if(ok){memcpy(A,B,sizeof(A));cnt++;}
    }
    if(cnt<K)continue;
    int run,lo,hi; double cur=score(A,&run,&lo,&hi);
    for(long it=0;it<200000;it++){
      double T=2.0*(1.0-(double)it/200000)+0.01;
      int B[K]; memcpy(B,A,sizeof(A));
      int i=rnd()%K;
      int delta=(int)(rnd()%41)-20; if(delta==0)delta=1;
      if(rnd()%10==0) B[i]=rnd()%240; else B[i]+=delta;
      if(B[i]<-50||B[i]>300)continue;
      qsort(B,K,4,cmp);
      int dup=0; for(int j=1;j<K;j++)if(B[j]==B[j-1])dup=1;
      if(dup||!sidon(B))continue;
      int r2,l2,h2; double s2=score(B,&r2,&l2,&h2);
      if(s2>=cur|| (rnd()%1000000)/1e6 < exp((s2-cur)/T)){
        memcpy(A,B,sizeof(A));cur=s2;run=r2;lo=l2;hi=h2;
        if(run>bestrun){bestrun=run;memcpy(bestA,A,sizeof(A));
          printf("run=%d [%d,%d] A=",run,lo,hi); for(int j=0;j<K;j++)printf("%d ",A[j]); printf("\n");fflush(stdout);}
      }
    }
  }
  printf("BEST run=%d A=",bestrun); for(int j=0;j<K;j++)printf("%d ",bestA[j]); printf("\n");
  return 0;
}
