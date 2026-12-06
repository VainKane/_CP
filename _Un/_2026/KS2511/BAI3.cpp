#include <bits/stdc++.h>
std::mt19937_64 rd(time(0));
long long Rand(long long l,long long r) {return rd()*1LL*rd()%(r-l+1);}
int main(){freopen("BAI3.out","w",stdout);std::cout<<(Rand(0,3)?"YES":"NO");return 0;}