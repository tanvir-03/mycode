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
#define M 100005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define repn(i,n) for(i=1; i<=n; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

ll dp[M], dpDerange[M];

ll func(ll n){
    if(n==1) return 0;
    if(n==0 || n==2) return 1;
    if(dp[n]!=-1) return dp[n];
    dp[n] = (n%mod * func(n-1))%mod;
    if(n&1) dp[n] = (dp[n]-1)%mod;
    else dp[n] = (dp[n]+1)%mod;
    return dp[n];
}

long long Derange(int n){
    if(n==1) return 0;
    if(n==2 || n==0) return 1;

    long long &ret = dpDerange[n];

    if(ret!=-1) return ret;

    ret = ((n-1)%mod * (Derange(n-1)%mod+Derange(n-2)%mod)%mod)%mod;

    return ret;
}

int main(){
    fast();
    int t=1, tc=0; //cin>>t;
    while(t--){
        mem(dp,-1);
        mem(dpDerange,-1);
        int n, i;
        cin>>n;
        for(i=0; i<=n; i++) cout<<i<<sp<<func(i)<<sp<<Derange(i)<<endll;
    }
}

