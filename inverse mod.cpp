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


ll binexpo(ll a, ll b){
    ll ans = 1;
    while(b){
        if(b&1) ans = (ans*a)%mod;
        a = (a*a)%mod;
        b /= 2;
    }
    return ans;
}

///find (a/b)%mod
///equation: (a*invmod(b))%mod
///invmod(b): binexpo(b,mod-2) -> fermat little theorem (a^(mod-2)%mod)
///if b^x or b! or something like that, then first minimize it by using mod

int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        ll a, b;
        cin>>a>>b;
        cout<<(a*binexpo(b,mod-2))%mod<<endll;
    }
}

