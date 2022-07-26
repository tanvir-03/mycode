#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ff first
#define ss second
#define pb push_back
#define yes "YES"<<endll
#define no "NO"<<endll
#define sp ' '
#define Case(i) cout<<"Case #"<<i<<": "
#define endll '\n'
#define ub upper_bound
#define lb lower_bound
#define mod 1000000007
#define M 1005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define repn(i,n) for(i=1; i<=n; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

ll dp[M][M], dpArrange[M][M];

ll ncr(ll n, ll r){
    if(r==n || r==0) return 1;
    if(r==1 || r==n-1) return n;
    if(dp[n][r]!=-1) return dp[n][r];
    dp[n][r] = (ncr(n-1,r-1)%mod+ncr(n-1,r)%mod)%mod;
    return dp[n][r];
}

long long nCr(int n,int r){
    if(r==1) return n;
    if(r==0 || r==n) return 1;

    long long &ret = dpArrange[n][r];

    if(ret!=-1) return ret;

    ret = ((nCr(n-1,r-1)%mod) + (nCr(n-1,r)%mod))%mod;

    return ret;
}

int main(){
    fast();
    int t=1, tc=0; //cin>>t;
    while(t--){
        mem(dp,-1);
        mem(dpArrange,-1);
        ll n, r, i, j;
        for(i=0; i<=10; i++){
            for(j=0; j<=i; j++) cout<<i<<sp<<j<<sp<<ncr(i,j)<<sp<<nCr(i,j)<<endll;
        }
    }
}

