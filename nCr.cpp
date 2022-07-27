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
#define M 15
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define repn(i,n) for(i=1; i<=n; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

ll dp[M][M], dpArrange[M][M], dp0[M], dp1[M], dpn[M];

ll ncr(ll n, ll r){
    if(r==n || r==0) return 1;
    if(r==1 || r==n-1) return n;
    if(dp[n][r]!=-1) return dp[n][r];
    dp[n][r] = (ncr(n-1,r-1)%mod+ncr(n-1,r)%mod)%mod;
    return dp[n][r];
}

long long nCr(int n,int r){ ///taken from online
    if(r==1) return n;
    if(r==0 || r==n) return 1;
    long long &ret = dpArrange[n][r];
    if(ret!=-1) return ret;
    ret = ((nCr(n-1,r-1)%mod) + (nCr(n-1,r)%mod))%mod;
    return ret;
}

void precal2d(){ ///iterative space complexity: O(n^2)
    mem(dp,0);
    dp[0][0]=1;
    for(int i=1; i<M; i++){
        dp[i][0]=1;
        for(int j=1; j<=i; j++) dp[i][j] = (dp[i-1][j]+dp[i-1][j-1])%mod;
    }
}

void precal1d(){ ///iterative space complexity: O(n)
    mem(dp0,0);
    mem(dp1,0);
    dp0[0]=1;
    cout<<1<<endll;
    for(int i=1; i<M; i++){
        cout<<1<<sp;
        if(i&1){
            dp1[0]=1;
            for(int j=1; j<=i; j++) dp1[j] = (dp0[j]+dp0[j-1])%mod, cout<<dp1[j]<<sp;
        }
        else{
            dp0[0]=1;
            for(int j=1; j<=i; j++) dp0[j] = (dp1[j]+dp1[j-1])%mod, cout<<dp0[j]<<sp;
        }
        cout<<endll;
    }
}

ll binexpo(ll a, ll b){
    ll ans = 1LL;
    while(b){
        if(b&1LL) ans = (ans*a)%mod;
        a = (a*a)%mod;
        b /= 2LL;
    }
    return ans;
}

void findncr(int n, int r){ /// nCr = nC(r-1) * (n-r+1)/r most efficient one
    dpn[0]=1;
    for(int i=1; i<=r; i++) dpn[i] = ((dpn[i-1]*(n-i+1))%mod*binexpo(i,mod-2))%mod;
}

int main(){
    fast();
    int t=1, tc=0; //cin>>t;
    while(t--){
        mem(dp,-1);
        mem(dpArrange,-1);
        precal2d(); ///for way-02
        precal1d(); ///for way-03
        ll n, r, i, j;
        for(i=0; i<=10; i++){
            for(j=0; j<=i; j++){
                ///way-01
                ///cout<<i<<sp<<j<<sp<<ncr(i,j)<<sp<<nCr(i,j)<<endll;
                ///way-02 && way-04
                cout<<i<<sp<<j<<sp<<dp[i][j]<<sp;
                ///way-03
                ///can't print here, have to print in precal1d()
                ///way-04
                findncr(i,j);
                cout<<dpn[j]<<endll;
            }
        }
    }
}

