// decremental weighted tabu local search. usage: rwls v k t secs seed in.txt out.txt   (points 0-based; writes best full cover)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
typedef uint64_t u64;typedef int32_t i32;typedef unsigned __int128 u128;
static u64 s[2];static inline u64 rn(){u64 a=s[0],b=s[1];s[0]=b;a^=a<<23;s[1]=a^b^(a>>17)^(b>>26);return s[1]+b;}static inline int ri(int n){return (int)(((rn()>>32)*(u64)n)>>32);}
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
int v,k,t,b;i32 C[101][10];i32 *own,*w,*pos,*unc;uint16_t*cnt;int nu;int(*blk)[32];long(*loss)[100];long(*tabu)[100];u128*M;
int*ct,nt,*cs,ns;
static int*combs(int n,int r,int*m){int c=C[n][r];int*a=malloc(4l*c*r+64),q[10];for(int i=0;i<r;i++)q[i]=i;*m=0;while(1){memcpy(a+*m*r,q,4*r);++*m;int i=r-1;while(i>=0&&q[i]==n-r+i)i--;if(i<0)break;q[i]++;for(int j=i+1;j<r;j++)q[j]=q[j-1]+1;}return a;}
static void unrank(i32 r,int*x){int p=v-1;for(int i=t;i>0;i--){while(C[p][i]>r)p--;x[i-1]=p;r-=C[p][i];p--;}}
static inline void add(i32 r,const int*T,int i){int c=cnt[r]++;if(c==0){int p=pos[r];unc[p]=unc[--nu];pos[unc[p]]=p;for(int a=0;a<t;a++)loss[i][T[a]]+=w[r];}else if(c==1){int o=own[r];for(int a=0;a<t;a++)loss[o][T[a]]-=w[r];}own[r]+=i;}
static inline void del(i32 r,const int*T,int i){int c=cnt[r]--;own[r]-=i;if(c==1){pos[r]=nu;unc[nu++]=r;for(int a=0;a<t;a++)loss[i][T[a]]-=w[r];}else if(c==2){int o=own[r];for(int a=0;a<t;a++)loss[o][T[a]]+=w[r];}}
static void blkop(int i,int x,int ad){for(int a=0;a<nt;a++){int T[10],h=x<0;i32 r=0;for(int j=0;j<t;j++){T[j]=blk[i][ct[a*t+j]];h|=T[j]==x;r+=C[T[j]][j+1];}if(h){if(ad)add(r,T,i);else del(r,T,i);}}}
static void save(char*f){FILE*o=fopen(f,"w");for(int i=0;i<b;i++){for(int j=0;j<k;j++)fprintf(o,"%d ",blk[i][j]);fprintf(o,"\n");}fclose(o);}
int main(int ac,char**av){v=atoi(av[1]);k=atoi(av[2]);t=atoi(av[3]);double secs=atof(av[4]);s[0]=atoll(av[5])*0x9E3779B97F4A7C15ull+1;s[1]=88172645463325252ull;for(int i=0;i<20;i++)rn();
 for(int n=0;n<=100;n++){C[n][0]=1;for(int j=1;j<10;j++){double d=n?(double)C[n-1][j-1]+C[n-1][j]:0;C[n][j]=d>2e9?2000000000:(i32)d;}}
 i32 N=C[v][t];own=calloc(N,4);w=malloc(4l*N);pos=malloc(4l*N);unc=malloc(4l*N);cnt=calloc(N,2);for(i32 r=0;r<N;r++){w[r]=1;pos[r]=unc[r]=r;}nu=N;
 blk=malloc(8192*sizeof*blk);loss=calloc(8192,sizeof*loss);tabu=calloc(8192,sizeof*tabu);M=calloc(8192,16);ct=combs(k,t,&nt);cs=combs(k,t-1,&ns);
 FILE*f=fopen(av[6],"r");while(1){int j;for(j=0;j<k;j++)if(fscanf(f,"%d",&blk[b][j])!=1)break;if(j<k)break;for(j=0;j<k;j++)M[b]|=(u128)1<<blk[b][j];b++;}fclose(f);for(int i=0;i<b;i++)blkop(i,-1,1);
 printf("start b=%d unc=%d\n",b,nu);int b0=b;double st=now();long it=0,best=nu;
 for(;;it++){if(!(it&15)&&now()-st>secs)break;
  if(!nu){save(av[7]);printf("cover b=%d t=%.1f it=%ld\n",b,now()-st,it);fflush(stdout);int bi=0;long bl=1l<<60;for(int i=0;i<b;i++){long l=0;for(int j=0;j<k;j++)l+=loss[i][blk[i][j]];if(l<bl||(l==bl&&(rn()&1)))bl=l,bi=i;}
   blkop(bi,-1,0);b--;if(bi!=b){/* move last to bi */int l=b;blkop(l,-1,0);memcpy(blk[bi],blk[l],sizeof blk[0]);M[bi]=M[l];blkop(bi,-1,1);}best=nu;if(!nu)continue;}
  int T[10];unrank(unc[ri(nu)],T);u128 m=0;for(int j=0;j<t;j++)m|=(u128)1<<T[j];long bs=-(1l<<60);int bi=-1,bx=0,by=0,nb=0;
  for(int i=0;i<b;i++){u128 a=m&~M[i];u64 lo=a,hi=a>>64;if(__builtin_popcountll(lo)+__builtin_popcountll(hi)!=1)continue;int y=lo?__builtin_ctzll(lo):64+__builtin_ctzll(hi);if(tabu[i][y]>it)continue;
   int*x=blk[i];int p=0;while(p<k&&x[p]<y)p++;long g=0,gx[32]={0};for(int a=0;a<ns;a++){int*c=cs+a*(t-1);i32 r=0;int j=0;for(;j<t-1&&c[j]<p;j++)r+=C[x[c[j]]][j+1];r+=C[y][j+1];for(;j<t-1;j++)r+=C[x[c[j]]][j+2];if(!cnt[r]){int q=w[r];g+=q;for(j=0;j<t-1;j++)gx[c[j]]+=q;}}
   for(int j=0;j<k;j++){if(m>>x[j]&1)continue;if(tabu[i][x[j]]>it)continue;long sc=g-gx[j]-loss[i][x[j]];if(sc>bs)bs=sc,nb=1,bi=i,bx=j,by=y;else if(sc==bs&&!ri(++nb))bi=i,bx=j,by=y;}}
  if(bi<0)continue;
  if(bs<=0)for(int a=0;a<nu;a++)w[unc[a]]++;
  int ox=blk[bi][bx];blkop(bi,ox,0);int*x=blk[bi];/* survivors keep loss */
  int j=bx;while(j>0&&x[j-1]>by){x[j]=x[j-1];j--;}while(j<k-1&&x[j+1]<by){x[j]=x[j+1];j++;}x[j]=by;M[bi]^=((u128)1<<ox)|((u128)1<<by);blkop(bi,by,1);
  tabu[bi][ox]=it+5+ri(10);tabu[bi][by]=it+2+ri(4);if(nu<best)best=nu;}
 printf("end %d,%d,%d start=%d best_cover=%d working b=%d min_unc=%ld it=%ld t=%.1f\n",v,k,t,b0,nu?b+1:b,b,best,it,now()-st);}
