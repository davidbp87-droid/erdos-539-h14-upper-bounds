#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static unsigned long long rngstate=88172645463325252ULL;
static unsigned rnd(){rngstate^=rngstate<<13;rngstate^=rngstate>>7;rngstate^=rngstate<<17;return rngstate>>32;}
int main(int argc,char**argv){
 rngstate+=atol(getenv("SEED")?getenv("SEED"):"0")*2654435761ULL; int d=atoi(argv[1]), sz=atoi(argv[2]), coord=atoi(argv[3]); long iters=atol(argv[4]);
 int P=1; for(int i=0;i<d;i++)P*=coord;
 int *pts=malloc(P*d*sizeof(int));
 for(int i=0;i<P;i++){int t=i;for(int j=0;j<d;j++){pts[i*d+j]=t%coord;t/=coord;}}
 // diff index between point i,j -> D index in coord^d
 int *diff=malloc(P*P*sizeof(int));
 for(int i=0;i<P;i++)for(int j=0;j<P;j++){int idx=0,mult=1;for(int t=0;t<d;t++){int v=pts[i*d+t]-pts[j*d+t];if(v<0)v=0;idx+=v*mult;mult*=coord;}diff[i*P+j]=idx;}
 int *F=malloc(sz*sizeof(int)), *inF=calloc(P,sizeof(int));
 int best=1e9; int *bestF=malloc(sz*sizeof(int));
 int *cnt=calloc(P,sizeof(int));
 for(long restart=0;;restart++){
   memset(inF,0,P*sizeof(int));
   for(int i=0;i<sz;i++){int p;do{p=rnd()%P;}while(inF[p]);inF[p]=1;F[i]=p;}
   memset(cnt,0,P*sizeof(int));
   for(int i=0;i<sz;i++)for(int j=0;j<sz;j++)cnt[diff[F[i]*P+F[j]]]++;
   int cur=0; for(int i=0;i<P;i++)if(cnt[i])cur++;
   double T=1.5;
   for(long it=0;it<iters;it++){
     int i=rnd()%sz, old=F[i], nw=rnd()%P;
     if(inF[nw])continue;
     // apply tentatively: remove old pairs, add nw pairs (excluding self pair handled: diff[x][x]=0)
     for(int j=0;j<sz;j++){if(j==i)continue;cnt[diff[old*P+F[j]]]--;cnt[diff[F[j]*P+old]]--;}
     cnt[diff[old*P+old]]--;
     for(int j=0;j<sz;j++){if(j==i)continue;cnt[diff[nw*P+F[j]]]++;cnt[diff[F[j]*P+nw]]++;}
     cnt[diff[nw*P+nw]]++;
     int val=0; for(int t=0;t<P;t++)if(cnt[t])val++;
     if(val<=cur||(rnd()/(double)4294967296.0)<exp(-(val-cur)/T)){
       inF[old]=0;inF[nw]=1;F[i]=nw;cur=val;
       if(val<best){best=val;memcpy(bestF,F,sz*sizeof(int));printf("restart %ld it %ld best %d F:",restart,it,best);for(int t=0;t<sz;t++){printf(" (");for(int j=0;j<d;j++)printf("%d%s",pts[bestF[t]*d+j],j+1<d?",":"");printf(")");}printf("\n");fflush(stdout);if(best<=10)return 0;}
     }else{
       for(int j=0;j<sz;j++){if(j==i)continue;cnt[diff[nw*P+F[j]]]--;cnt[diff[F[j]*P+nw]]--;}
       cnt[diff[nw*P+nw]]--;
       for(int j=0;j<sz;j++){if(j==i)continue;cnt[diff[old*P+F[j]]]++;cnt[diff[F[j]*P+old]]++;}
       cnt[diff[old*P+old]]++;
     }
     T*=0.99995; if(T<0.02)T=0.02;
   }
   printf("restart %ld done best %d\n",restart,best);fflush(stdout);
   if(restart>200)break;
 }
 return 0;
}
