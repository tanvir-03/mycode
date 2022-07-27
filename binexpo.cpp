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
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

ll binexpo(ll b, ll c, ll d, ll ans){ ///(a^b)%mod
    ans %= d;
    while(c){
        if(c&1LL) ans = (ans*b)%d;
        b = (b*b)%d;
        c /= 2LL;
    }
    return ans;
}
///another
ll binexpo(ll a, ll b){ ///(a^b)%mod
    ll ans = 1LL;
    while(b){
        if(b&1LL) ans = (ans*a)%mod;
        a = (a*a)%mod;
        b /= 2LL;
    }
    return ans;
}

ll binexpoMultiplication(ll a, ll b){ ///(a*b)%mod
    ll ans = 0LL;
    while(b){
        if(b&1LL) ans = (ans+a)%mod;
        a = (2LL*a)%mod;
        b /= 2LL;
    }
    return ans;
}

int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        ll a, b, c, d;
        cin>>a>>b;
        cout<<binexpoMultiplication(a,b)<<endll;
//        while(cin>>a>>b>>c>>d){
//            if(a==0 && b==0 && c==0 && d==0) break;
//            cout<<binexpo(b,c,d,a)<<endll;
//        }
    }
}
