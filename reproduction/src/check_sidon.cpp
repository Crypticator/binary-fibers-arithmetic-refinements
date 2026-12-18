#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
int main(){
 std::vector<unsigned char> f(40000000); std::vector<int>a,d;
 int x=1; int maxgap=0, maxat=0;
 for(int n=1;n<=1024;n++){
  if(n>1&&x-a.back()>maxgap){maxgap=x-a.back();maxat=n-1;}
  for(auto y:a)d.push_back(x-y);
  a.push_back(x);
  for(auto z:d)f[x+z]=1;
  int y=x+1;while(f[y])y++;
  if(n==64||n==128||n==256||n==512||n==1024)printf("%d %d %d\n",n,x,y-x);
  x=y;
 }
 printf("maximum %d at %d\n",maxgap,maxat);
}
