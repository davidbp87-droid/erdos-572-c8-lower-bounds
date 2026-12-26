#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// CNF: n vertices, C8-free, >=K edges, lex-leader consecutive transpositions
int n,K,vid[64][64],nv;
long nclauses=0; FILE*f;
void clause(int*l,int m){for(int i=0;i<m;i++)fprintf(f,"%d ",l[i]);fprintf(f,"0\n");nclauses++;}
int main(int argc,char**argv){
 n=atoi(argv[1]);K=atoi(argv[2]);f=fopen(argv[3],"w");
 // reserve header later via placeholder
 fprintf(f,"p cnf 0 0\n");
 nv=0; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)vid[i][j]=vid[j][i]=++nv;
 int E=nv;
 // C8 clauses: subsets + cycles
 int sub[8],perm[8];
 // generate cycles: fix smallest vertex s, choose ordered 7 others up to reversal
 for(int s=0;s<n;s++){
   int others[64],no=0; for(int i=s+1;i<n;i++)others[no++]=i;
   // choose 7-subsets via recursion + permutations
   // iterative combination
   int idx[7]; for(int i=0;i<7;i++)idx[i]=i;
   if(no<7)continue;
   while(1){
     int set[7]; for(int i=0;i<7;i++)set[i]=others[idx[i]];
     // permutations of set with first<last to break reversal
     int p[7]; for(int i=0;i<7;i++)p[i]=i;
     while(1){
       if(set[p[0]]<set[p[6]]){
         int cyc[8]; cyc[0]=s; for(int i=0;i<7;i++)cyc[i+1]=set[p[i]];
         int l[8]; for(int i=0;i<8;i++)l[i]=-vid[cyc[i]][cyc[(i+1)%8]];
         clause(l,8);
       }
       // next perm
       int i=5; while(i>=0&&p[i]>p[i+1])i--; if(i<0)break;
       int j=6; while(p[j]<p[i])j--; int t=p[i];p[i]=p[j];p[j]=t;
       for(int a=i+1,b=6;a<b;a++,b--){t=p[a];p[a]=p[b];p[b]=t;}
     }
     int i=6; while(i>=0&&idx[i]==no-7+i)i--; if(i<0)break;
     idx[i]++; for(int j=i+1;j<7;j++)idx[j]=idx[j-1]+1;
   }
 }
 // cardinality >=K: sequential counter for at-least-K (Sinz) on edge vars x[0..E-1]
 // s[i][j] i=0..E-2, j=0..K-1 : among first i+1 vars at least j+1 true
 int sbase=nv;
 #define S(i,j) (sbase+(i)*K+(j)+1)
 nv=sbase+(E-1)*K;
 int x[4096]; int ei=0; for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)x[ei++]=vid[i][j];
 for(int i=0;i<E-1;i++){
   int l[3];
   // x_i -> s[i][0]; s[i-1][0]->s[i][0]
   l[0]=-x[i];l[1]=S(i,0);clause(l,2);
   if(i>0){l[0]=-S(i-1,0);l[1]=S(i,0);clause(l,2);}
   for(int j=1;j<K;j++){
     if(i>0){l[0]=-S(i-1,j);l[1]=S(i,j);clause(l,2);
             l[0]=-x[i];l[1]=-S(i-1,j-1);l[2]=S(i,j);clause(l,3);}
     else {l[0]=-S(i,j);clause(l,1);} // first var at most 1
   }
   // reverse: s[i][j] -> s[i-1][j] OR (x_i AND s[i-1][j-1])
   if(i==0){int l[2]={-S(0,0),x[0]};clause(l,2);}
   else{
     int l[3]={-S(i,0),S(i-1,0),x[i]};clause(l,3);
     for(int j=1;j<K;j++){
       int l1[3]={-S(i,j),S(i-1,j),x[i]};clause(l1,3);
       int l2[3]={-S(i,j),S(i-1,j),S(i-1,j-1)};clause(l2,3);
     }
   }
 }
 // last var completes K: x_{E-1} & s[E-2][K-2] OR s[E-2][K-1]
 {int l[2];l[0]=S(E-2,K-1);l[1]=x[E-1];clause(l,2);
  l[0]=S(E-2,K-1);l[1]=S(E-2,K-2);clause(l,2);}
 // lex-leader: adjacency upper-triangle row-major vector A >=lex A∘swap(v,v+1)
 // entries are edge vars or constants? swap permutes positions; compare sequences of literals
 int pos[4096],np=0; // var id per position
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)pos[np++]=vid[i][j];
 for(int v=0;v+1<n;v++){
   // permuted sequence q[k]=var of image of edge k under swap
   int q[4096],qi=0;
   for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
     int a=i==v?v+1:i==v+1?v:i, b=j==v?v+1:j==v+1?v:j;
     q[qi++]=vid[a][b];
   }
   // A >=lex Q: prefix-equal aux e_k (k=0..np-2): e_0 = (A0==Q0) handled via clauses:
   // standard: for each k, (prefix equal up to k-1) -> (A_k >= Q_k i.e. not(A_k=0,Q_k=1))
   // aux e[k] = prefix equal through k
   int ebase=nv; nv+=np;
   #define EE(k) (ebase+(k)+1)
   for(int k=0;k<np;k++){
     int A=pos[k],Q=q[k];
     if(A==Q){ if(k==0){int l[1]={EE(0)};clause(l,1);}
       else {int l[2]={-EE(k-1),EE(k)};clause(l,2);} continue; }
     if(k==0){int l[2]={A,-Q};clause(l,2);} // not A<Q at first diff... A>=Q means A=1 or Q=0
     else {int l[3]={-EE(k-1),A,-Q};clause(l,3);}
     // e[k] -> e[k-1], e[k]->(A==Q); e[k-1]&(A==Q)->e[k]
     if(k>0){int l[2]={-EE(k),EE(k-1)};clause(l,2);}
     {int l[3]={-EE(k),-A,Q};clause(l,3); int l2[3]={-EE(k),A,-Q};clause(l2,3);}
     if(k==0){int l[3]={-A,-Q,EE(0)};clause(l,3); int l2[3]={A,Q,EE(0)};clause(l2,3);}
     else {int l[4]={-EE(k-1),-A,-Q,EE(k)};clause(l,4); int l2[4]={-EE(k-1),A,Q,EE(k)};clause(l2,4);}
   }
 }
 fclose(f);
 // patch header: rewrite first line same length? use sed externally with counts printed
 printf("vars=%d clauses=%ld edges=%d\n",nv,nclauses,E);
 return 0;
}
