#include <bits/stdc++.h>
using namespace std;
using ll=long long;
int main(){ freopen("KPM.inp", "r", stdin); freopen("KPM.out", "w", stdout); 
    ios::sync_with_stdio(false);cin.tie(nullptr);
    int n,m;if(!(cin>>n>>m))return 0;
    vector<int>a(n*m),row(n),col(m);ll original=0;int mx=0;
    for(int i=0;i<n;++i)for(int j=0;j<m;++j){
        int &v=a[i*m+j];cin>>v;original+=v;mx=max(mx,v);row[i]=max(row[i],v);col[j]=max(col[j],v);
    }
    vector<ll> cost(n*m,0);
    // Each quadrant contributes a rectangle sum of corner-prefix maxima.
    // Work in reflected coordinates, reusing O(m) storage in all four passes.
    for(int flipI=0;flipI<2;++flipI)for(int flipJ=0;flipJ<2;++flipJ){
        vector<int> maxima(m,0);vector<ll>sums(m+1,0);
        for(int ii=0;ii<n;++ii){
            int i=flipI?n-1-ii:ii, leftMax=0;ll rowSum=0,oldDiagonal=0;
            for(int jj=0;jj<m;++jj){
                int j=flipJ?m-1-jj:jj;
                // Before the update, oldDiagonal is the sum over ii x jj.
                ll oldAbove=sums[jj+1];
                cost[i*m+j]+=oldDiagonal;oldDiagonal=oldAbove;
                leftMax=max({leftMax,maxima[jj],a[i*m+j]});maxima[jj]=leftMax;
                rowSum+=leftMax;sums[jj+1]=oldAbove+rowSum;
            }
        }
    }
    vector<ll> rowCost(n,0),colCost(m,0);
    ll s=0;int v=0;
    for(int i=0;i<n;++i){rowCost[i]+=s;v=max(v,row[i]);s+=v;}
    s=0;v=0;for(int i=n-1;i>=0;--i){rowCost[i]+=s;v=max(v,row[i]);s+=v;}
    s=0;v=0;for(int j=0;j<m;++j){colCost[j]+=s;v=max(v,col[j]);s+=v;}
    s=0;v=0;for(int j=m-1;j>=0;--j){colCost[j]+=s;v=max(v,col[j]);s+=v;}
    ll opt=LLONG_MAX;int p=0,q=0;
    for(int i=0;i<n;++i)for(int j=0;j<m;++j){
        ll total=cost[i*m+j]+rowCost[i]+colCost[j]+mx;
        if(total<opt){opt=total;p=i;q=j;}
    }
    cout << opt-original << '\n';
}
