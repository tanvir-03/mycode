#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ff first
#define ss second
#define pb push_back
#define yes "YES"<<endll
#define no "NO"<<endll
#define sp ' '
#define Case(i) cout<<"Case "<<i<<": "
#define endll '\n'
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
// Solution of lightoz 1117
int main(){
    fast();
    ll n, m, mask, i, j, k, l=0, cnt, res, ans;
    int t=1; cin>>t;
    while(t--){
        cin>>n>>m;
        vector<ll>v(m);
        rep(i,m) cin>>v[i];
        ans = 0;
        for(mask=1; mask<(1<<m); mask++){
            cnt=0; res=1;
            //way - 01:
//            for(j=0, k=0; j<m; j++, k++){
//                if(mask & (1<<j)){
//                    cnt++;
//                    res = res/(__gcd(res,v[k]))*v[k];
//                    if(res>n) break;
//                }
//            }
            //way - 02:
            for(j=mask, k=0; j>0; j=(j>>1), k++){
                if(j&1){
                    cnt++;
                    res = res/(__gcd(res,v[k]))*v[k];
                    if(res>n) break;
                }
            }
            res = n/res;
            //another way of count number of set bits:
            if(__builtin_popcount(mask)%2==1) ans += res;
            //if(cnt&1) ans += res;
            else ans -= res;
        }
        Case(++l);
        cout<<n-ans<<endll;
    }
}

