/* Shortest cyclic word over 1..n such that every permutation is a subsequence of a rotation of the word
   or of the reversed word (mode 2), or of a rotation of the word only (mode 1). Brute force. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int n, L, mode, np; static int perms[5040][8]; static int w[32];
static void gen(int *a,int k){ if(k==n){memcpy(perms[np++],a,n*sizeof(int));return;} for(int i=k;i<n;i++){int t=a[k];a[k]=a[i];a[i]=t;gen(a,k+1);t=a[k];a[k]=a[i];a[i]=t;} }
static int covers_p(const int *p){
  for(int r=0;r<L;r++){ int j=0; for(int t=0;t<L&&j<n;t++) if(w[(r+t)%L]==p[j]) j++; if(j==n) return 1;
    if(mode==2){ j=0; for(int t=0;t<L&&j<n;t++) if(w[((r-t)%L+L)%L]==p[j]) j++; if(j==n) return 1; } }
  return 0; }
static int covers_all(void){ for(int i=0;i<np;i++) if(!covers_p(perms[i])) return 0; return 1; }
static long found; static int first[32];
static void rec(int k){ if(k==L){ if(covers_all()){ if(!found) memcpy(first,w,sizeof w); found++; } return; }
  for(int a=1;a<=n;a++){ if(a==w[k-1]) continue; if(k==L-1&&a==w[0]) continue; w[k]=a; rec(k+1);} }
int main(int c,char**v){ n=atoi(v[1]); mode=atoi(v[2]); int Lmax=atoi(v[3]); int a[8]; for(int i=0;i<n;i++)a[i]=i+1; gen(a,0);
  if(c>4){ L=strlen(v[4]); for(int i=0;i<L;i++) w[i]=v[4][i]-'0'; printf("word %s length %d mode %d covers all: %d\n",v[4],L,mode,covers_all()); return 0; }
  for(L=n;L<=Lmax;L++){ found=0; w[0]=1; rec(1); printf("n=%d mode=%d L=%d covers (first letter 1): %ld",n,mode,L,found);
    if(found){ printf("  e.g. "); for(int i=0;i<L;i++) printf("%d",first[i]); printf("\n"); break;} printf("\n"); fflush(stdout);} return 0; }
