// Positive control: solvers for 575-letter German ciphertexts.
// Usage: solvers model.bin plaintexts.txt targets.txt line_lengths.txt PART   (0 = substitution and shift ciphers, 1 = columnar)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#define N 575
static float Q[26*26*26*26]; static double F[26]; static uint64_t S=88172645463325252ULL;
static inline uint64_t rn(){S^=S<<13;S^=S>>7;S^=S<<17;return S;}
static inline int ri(int n){return (rn()>>11)%n;} static inline double ru(){return (rn()>>11)*(1.0/9007199254740992.0);}
static double sc(const uint8_t*t){int x=t[0]*676+t[1]*26+t[2];float s=0;for(int i=3;i<N;i++){x=(x%17576)*26+t[i];s+=Q[x];}return s/(N-3);}
static double ic(const uint8_t*t){int c[26]={0};for(int i=0;i<N;i++)c[t[i]]++;double s=0;for(int i=0;i<26;i++)s+=c[i]*(c[i]-1.);return s/N/(N-1);}
static double acc(const uint8_t*a,const uint8_t*b){int k=0;for(int i=0;i<N;i++)k+=a[i]==b[i];return (double)k/N;}
// best agreement over all offsets: a columnar solution may read the text shifted by a few columns
static double accshift(const uint8_t*a,const uint8_t*b){double B=0;for(int d=-30;d<=30;d++){int k=0;for(int i=0;i<N;i++)if(i+d>=0&&i+d<N)k+=a[i+d]==b[i];if((double)k/N>B)B=(double)k/N;}return B;}
// ---- mono
static double mono(const uint8_t*c,uint8_t*out,int R,int IT){double B=-99;uint8_t k[26],p[N];
 for(int r=0;r<R;r++){for(int i=0;i<26;i++)k[i]=i;for(int i=25;i;i--){int j=ri(i+1);uint8_t t=k[i];k[i]=k[j];k[j]=t;}
  for(int i=0;i<N;i++)p[i]=k[c[i]];double s=sc(p);
  for(int it=0;it<IT;it++){double T=0.03*pow(0.01,(double)it/IT);int a=ri(26),b=ri(25);if(b>=a)b++;uint8_t t=k[a];k[a]=k[b];k[b]=t;for(int i=0;i<N;i++)p[i]=k[c[i]];double n=sc(p);
   if(n>=s||ru()<exp((n-s)/T)){s=n;if(s>B){B=s;memcpy(out,p,N);}}else{t=k[a];k[a]=k[b];k[b]=t;}}}
 return B;}
// ---- shift families. mode 0 vig,1 beaufort,2 plaintext autokey. slot[] = key column
static void dec(int m,int L,const int*slot,const int*k,const uint8_t*c,uint8_t*p){
 for(int i=0;i<N;i++){if(m==2)p[i]=(c[i]-(i<L?k[i]:p[i-L])+26)%26;else if(m==1)p[i]=(k[slot[i]]-c[i]+26)%26;else p[i]=(c[i]-k[slot[i]]+26)%26;}}
static double shiftsolve(int m,int L,const int*slot,const uint8_t*c,uint8_t*out,int polish){
 int k[64]={0};uint8_t p[N];static uint8_t P[26][N];
 for(int v=0;v<26;v++){for(int j=0;j<L;j++)k[j]=v;dec(m,L,slot,k,c,P[v]);}
 for(int j=0;j<L;j++){double b=1e18;int bv=0;for(int v=0;v<26;v++){int h[26]={0},n=0;for(int i=0;i<N;i++)if((m==2?i%L:slot[i])==j){h[P[v][i]]++;n++;}
   double x=0;for(int q=0;q<26;q++){double e=F[q]*n;x+=(h[q]-e)*(h[q]-e)/e;}if(x<b){b=x;bv=v;}}k[j]=bv;}
 dec(m,L,slot,k,c,p);double s=sc(p);memcpy(out,p,N);
 if(polish)for(int g=1;g;){g=0;for(int j=0;j<L;j++){int o=k[j],bv=o;for(int v=0;v<26;v++){k[j]=v;dec(m,L,slot,k,c,p);double n=sc(p);if(n>s+1e-9){s=n;bv=v;memcpy(out,p,N);g=1;}}k[j]=bv;}}
 return s;}
// ---- columnar: written in rows width W, columns read in order o
static void cenc(const uint8_t*p,int W,const int*o,uint8_t*c){int n=0;for(int j=0;j<W;j++)for(int i=o[j];i<N;i+=W)c[n++]=p[i];}
static void cdec(const uint8_t*c,int W,const int*o,uint8_t*p){int n=0;for(int j=0;j<W;j++)for(int i=o[j];i<N;i+=W)p[i]=c[n++];}
static double col(const uint8_t*c,int W,uint8_t*out,int R,int IT){double B=-99;int o[32],q[32];uint8_t p[N];
 for(int r=0;r<R;r++){for(int i=0;i<W;i++)o[i]=i;for(int i=W-1;i;i--){int j=ri(i+1),t=o[i];o[i]=o[j];o[j]=t;}
  cdec(c,W,o,p);double s=sc(p);if(s>B){B=s;memcpy(out,p,N);}
  for(int it=0;it<IT;it++){double T=0.06*pow(0.03,(double)it/IT);memcpy(q,o,sizeof o);int a=ri(W),b=ri(W);
   int mv=ri(3);if(mv==0){int t=q[a];q[a]=q[b];q[b]=t;}
   else if(mv==1){ // cyclic shift of labels in reading order segment
     int len=1+ri(W/2>0?W/2:1),tmp[32],m=0,x=ri(W-len+1),y=ri(W-len+1);int seg[32];for(int i=0;i<len;i++)seg[i]=o[x+i];for(int i=0;i<W;i++)if(i<x||i>=x+len)tmp[m++]=o[i];int z=0;for(int i=0;i<y;i++)q[z++]=tmp[i];for(int i=0;i<len;i++)q[z++]=seg[i];for(int i=y;i<m;i++)q[z++]=tmp[i];}
   else { // move a block of plaintext columns
     int inv[32],v2[32],tmp[32],seg[32],m=0,len=1+ri(W/2>0?W/2:1);for(int i=0;i<W;i++)inv[o[i]]=i;int x=ri(W-len+1),y=ri(W-len+1);for(int i=0;i<len;i++)seg[i]=inv[x+i];for(int i=0;i<W;i++)if(i<x||i>=x+len)tmp[m++]=inv[i];int z=0;for(int i=0;i<y;i++)v2[z++]=tmp[i];for(int i=0;i<len;i++)v2[z++]=seg[i];for(int i=y;i<m;i++)v2[z++]=tmp[i];for(int i=0;i<W;i++)q[v2[i]]=i;}
   cdec(c,W,q,p);double n=sc(p);if(n>=s||ru()<exp((n-s)/T)){s=n;memcpy(o,q,sizeof o);if(s>B){B=s;memcpy(out,p,N);}}}}
 return B;}
static int slotp[N],slotl[N],Lmax=0;
static void rd(FILE*f,uint8_t*t){char b[700];if(!fgets(b,700,f))exit(3);for(int i=0;i<N;i++)t[i]=b[i]-'a';}
static void mkslot(int L){for(int i=0;i<N;i++)slotp[i]=i%L;}
int main(int ac,char**av){ // model plains targets lens part
 FILE*f=fopen(av[1],"rb");if(fread(Q,4,456976,f)!=456976||fread(F,8,26,f)!=26)return 2;fclose(f);
 f=fopen(av[4],"r");int l,n=0;while(fscanf(f,"%d",&l)==1){for(int i=0;i<l;i++)slotl[n++]=i;if(l>Lmax)Lmax=l;}fclose(f);if(n!=N)return 4;
 int part=atoi(av[5]);uint8_t P[20][N],C[N],O[N];f=fopen(av[2],"r");for(int i=0;i<20;i++)rd(f,P[i]);fclose(f);S+=part*7919;for(int i=0;i<50;i++)rn();
 uint8_t X[64][N];char nm[64][32];int nx=0;f=fopen(av[3],"r");while(fscanf(f,"%31s ",nm[nx])==1)rd(f,X[nx++]);fclose(f);
 if(part==0){ // mono + shifts control + targets
  for(int i=0;i<20;i++)printf("PLAIN %d %.4f ic %.4f\n",i,sc(P[i]),ic(P[i]));
  for(int i=0;i<20;i++){int k[26];for(int j=0;j<26;j++)k[j]=j;for(int j=25;j;j--){int q=ri(j+1),t=k[j];k[j]=k[q];k[q]=t;}for(int j=0;j<N;j++)C[j]=k[P[i][j]];double s=mono(C,O,32,60000);printf("CTRL mono 0 %d %.4f %.4f\n",i,s,acc(O,P[i]));fflush(stdout);}
  for(int m=0;m<3;m++)for(int L=1;L<=20;L++)for(int i=0;i<20;i++)for(int pol=0;pol<2;pol++){static uint8_t cc[N];if(!pol){int k[20];for(int j=0;j<L;j++)k[j]=ri(26);for(int j=0;j<N;j++)cc[j]=m==2?(P[i][j]+(j<L?k[j]:P[i][j-L]))%26:m==1?(k[j%L]-P[i][j]+26)%26:(P[i][j]+k[j%L])%26;}
    // blind: scan all lengths, take the best score
    double B=-99;uint8_t BO[N];for(int l2=1;l2<=20;l2++){mkslot(l2);double s=shiftsolve(m,l2,slotp,cc,O,pol);if(s>B){B=s;memcpy(BO,O,N);}}
    printf("CTRL %s%s %d %d %.4f %.4f\n",m==0?"vig":m==1?"beau":"autokey",pol?"+pol":"",L,i,B,acc(BO,P[i]));}
  for(int i=0;i<20;i++){int k[32];for(int j=0;j<Lmax;j++)k[j]=ri(26);for(int j=0;j<N;j++)C[j]=(P[i][j]+k[slotl[j]])%26;for(int pol=0;pol<2;pol++){double s=shiftsolve(0,Lmax,slotl,C,O,pol);printf("CTRL linereset%s 0 %d %.4f %.4f\n",pol?"+pol":"",i,s,acc(O,P[i]));}}
  for(int x=0;x<nx;x++){printf("TGT %s raw %.4f\n",nm[x],sc(X[x]));for(int m=0;m<3;m++)for(int pol=0;pol<2;pol++){double B=-99;int bl=0;for(int l2=1;l2<=20;l2++){mkslot(l2);double s=shiftsolve(m,l2,slotp,X[x],O,pol);if(s>B){B=s;bl=l2;}}printf("TGT %s %s%s %.4f L=%d\n",nm[x],m==0?"vig":m==1?"beau":"autokey",pol?"+pol":"",B,bl);}
   if(strcmp(nm[x],"interleaved")&&strcmp(nm[x],"reversed")) /* line lengths are in block order */
   for(int m=0;m<2;m++)for(int pol=0;pol<2;pol++){double s=shiftsolve(m,Lmax,slotl,X[x],O,pol);printf("TGT %s linereset%s%s %.4f\n",nm[x],m?"B":"",pol?"+pol":"",s);}
   printf("TGT %s mono %.4f\n",nm[x],mono(X[x],O,32,60000));fflush(stdout);}
 } else { int Ws[]={5,10,15,18,20,22,24,25};
  for(int w=0;w<8;w++)for(int i=0;i<20;i++){int W=Ws[w],o[32];for(int j=0;j<W;j++)o[j]=j;for(int j=W-1;j;j--){int q=ri(j+1),t=o[j];o[j]=o[q];o[q]=t;}cenc(P[i],W,o,C);double s=col(C,W,O,12,15000);printf("CTRL col %d %d %.4f %.4f\n",W,i,s,accshift(O,P[i]));fflush(stdout);}
  for(int x=0;x<nx;x++){double B=-99;int bw=0;for(int W=2;W<=25;W++){double s=col(X[x],W,O,12,15000);if(s>B){B=s;bw=W;}}printf("TGT %s col %.4f L=%d\n",nm[x],B,bw);fflush(stdout);}
 }}
