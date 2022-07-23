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
#define M 1000005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define repn(i,n) for(i=1; i<=n; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

struct Hash {
	ll val1 = 0, val2 = 0;
	ll base1 = 1827017, base2 = 5195977;
	ll mod1 = 100888001, mod2 = 133767331;
	void push(int num) {
		val1 *= base1; val1 += num; val1 %= mod1;
		val2 *= base2; val2 += num; val2 %= mod2;
	}
	bool operator < (const Hash& p) const {
		if(val1 == p.val1) return val2 < p.val2;
		return val1 < p.val1;
	}
	bool operator == (const Hash &p) const {
		return val1 == p.val1 && val2 == p.val2;
	}
};

vector<pair<ll,ll>>hsh(M), pow_base(M), invmod(M);

void power_base(){
    Hash x;
    pow_base[0].ff=pow_base[0].ss=1;
    for(int i=1; i<M; i++){
        pow_base[i].ff=(pow_base[i-1].ff*x.base1)%x.mod1;
        pow_base[i].ss=(pow_base[i-1].ss*x.base2)%x.mod2;
    }
}

void prefixhash(string s){
    Hash x;
    int n=s.size(), i;
    hsh[0].ff=hsh[0].ss=s[0]-'a'+1;
    for(i=1; i<n; i++){
        hsh[i].ff = (hsh[i-1].ff+(s[i]-'a'+1)*pow_base[i].ff)%x.mod1;
        hsh[i].ss = (hsh[i-1].ss+(s[i]-'a'+1)*pow_base[i].ss)%x.mod2;
    }
}

void suffixhash(string s){
    Hash x;
    int n=s.size(), i;
    hsh[n-1].ff=hsh[n-1].ss=s[n-1]-'a'+1;
    for(i=n-2; i>=0; i--){
        hsh[i].ff = (hsh[i+1].ff+(s[i]-'a'+1)*pow_base[n-i-1].ff)%x.mod1;
        hsh[i].ss = (hsh[i+1].ss+(s[i]-'a'+1)*pow_base[n-i-1].ss)%x.mod2;
    }
}

void findprefixhash(string s){
    int n=s.size(), i;
    Hash x;
    for(i=0; i<n; i++){
        x.push(s[i]-'a'+1);
        hsh[i]={x.val1,x.val2};
    }
}

void findsuffixhash(string s){
    int n=s.size(), i;
    Hash x;
    for(i=n-1; i>=0; i--){
        x.push(s[i]-'a'+1);
        hsh[i]={x.val1,x.val2};
    }
}

ll binexpo(ll a, ll b, ll mm){
    ll ans = 1;
    while(b){
        if(b&1) ans = (ans*a)%mm;
        a = (a*a)%mm;
        b /= 2;
    }
    return ans;
}

void inversemod(){
    Hash x;
    ll inv_mod1 = binexpo(x.base1,x.mod1-2,x.mod1);
    ll inv_mod2 = binexpo(x.base2,x.mod2-2,x.mod2);
    invmod[0].ff=invmod[0].ss=1;
    for(int i=1; i<M; i++){
        invmod[i].ff = (invmod[i-1].ff*inv_mod1)%x.mod1;
        invmod[i].ss = (invmod[i-1].ss*inv_mod2)%x.mod2;
    }
}

int main(){
    fast();
    power_base();///mandatory
    inversemod();///mandatory
    int t=1, tc=0, n; //cin>>t;
    while(cin>>n){
        ll a, b, c, d, y, z, i;
        string s, str;
        cin>>s>>str;
        if(str.size()<n){
            cout<<endll;
            continue;
        }
        ///way:01
        {
            prefixhash(s);
            y=hsh[n-1].ff; z=hsh[n-1].ss;
            prefixhash(str);
            Hash x;
            if(hsh[n-1].ff==y && hsh[n-1].ss==z) cout<<0<<endll;
            ///way: i
//            for(i=n; i<str.size(); i++){
//                a = (((hsh[i].ff-hsh[i-n].ff+x.mod1+x.mod1)%x.mod1)*binexpo(pow_base[i-n+1].ff,x.mod1-2,x.mod1))%x.mod1;
//                b = (((hsh[i].ss-hsh[i-n].ss+x.mod2+x.mod2)%x.mod2)*binexpo(pow_base[i-n+1].ss,x.mod2-2,x.mod2))%x.mod2;
//                if(a==y && b==z) cout<<i-n+1<<endll;
//            }
            ///way: ii
            for(i=n; i<str.size(); i++){
                a = (((hsh[i].ff-hsh[i-n].ff+x.mod1+x.mod1)%x.mod1)*invmod[i-n+1].ff)%x.mod1;
                b = (((hsh[i].ss-hsh[i-n].ss+x.mod2+x.mod2)%x.mod2)*invmod[i-n+1].ss)%x.mod2;
                if(a==y && b==z) cout<<i-n+1<<endll;
            }
        }
        ///way:02
//        {
//            findsuffixhash(s);
//            y=hsh[0].ff; z=hsh[0].ss;
//            prefixhash(str);
//            Hash x;
//            if(hsh[n-1].ff==y && hsh[n-1].ss==z) cout<<0<<endll;
//            for(i=n; i<str.size(); i++){
//                a = (((hsh[i].ff-hsh[i-n].ff+x.mod1+x.mod1)%x.mod1)*binexpo(pow_base[i-n+1].ff,x.mod1-2,x.mod1))%x.mod1;
//                b = (((hsh[i].ss-hsh[i-n].ss+x.mod2+x.mod2)%x.mod2)*binexpo(pow_base[i-n+1].ss,x.mod2-2,x.mod2))%x.mod2;
//                if(a==y && b==z) cout<<i-n+1<<endll;
//            }
//        }
    }
}

///spoj nhay




///leetcode 1044 (TLE)
class Solution {
public:
    #define ll long long
    #define M 30005
    #define ff first
    #define ss second
    struct Hash {
        int val1 = 0, val2 = 0;
	    int base1 = 1827017, base2 = 5195977;
	    int mod1 = 100888001, mod2 = 133767331;
    };

    vector<pair<int,int>>hsh, pow_base, invmod;

    void power_base(){
        pow_base.resize(M);
        Hash x;
        pow_base[0].ff=pow_base[0].ss=1;
        for(int i=1; i<M; i++){
            pow_base[i].ff=(1LL*pow_base[i-1].ff*x.base1)%x.mod1;
            pow_base[i].ss=(1LL*pow_base[i-1].ss*x.base2)%x.mod2;
        }
    }

    int binexpo(int a, int b, int mm){
        int ans = 1;
        while(b){
            if(b&1) ans = (1LL*ans*a)%mm;
            a = (1LL*a*a)%mm;
            b /= 2;
        }
        return ans;
    }

    void inversemod(){
        invmod.resize(M);
        Hash x;
        int inv_mod1 = binexpo(x.base1,x.mod1-2,x.mod1);
        int inv_mod2 = binexpo(x.base2,x.mod2-2,x.mod2);
        invmod[0].ff=invmod[0].ss=1;
        for(int i=1; i<M; i++){
            invmod[i].ff = (1LL*invmod[i-1].ff*inv_mod1)%x.mod1;
            invmod[i].ss = (1LL*invmod[i-1].ss*inv_mod2)%x.mod2;
        }
    }

    void prefixhash(string s){
        hsh.resize(M);
        Hash x;
        int n=s.size(), i;
        hsh[0].ff=hsh[0].ss=s[0]-'a'+1;
        for(i=1; i<n; i++){
            hsh[i].ff = (hsh[i-1].ff+1LL*(s[i]-'a'+1)*pow_base[i].ff)%x.mod1;
            hsh[i].ss = (hsh[i-1].ss+1LL*(s[i]-'a'+1)*pow_base[i].ss)%x.mod2;
        }
    }
    string longestDupSubstring(string s) {
        power_base();
        prefixhash(s);
        inversemod();
        Hash x;
        int n=s.size(), l=0, r=n+1, i, mid, a, b, ansl=0;
        bool ok;
        map<pair<int,int>,int>cnt;
        while(l+1<r){
            cnt.clear();
            ok=false;
            mid = l+(r-l)/2;
            for(i=0; i<=n-mid; i++){
                if(i){
                    a = (((hsh[i+mid-1].ff-hsh[i-1].ff+x.mod1+x.mod1)%x.mod1)*1LL*invmod[i].ff)%x.mod1;
                    b = (((hsh[i+mid-1].ss-hsh[i-1].ss+x.mod2+x.mod2)%x.mod2)*1LL*invmod[i].ss)%x.mod2;
                }
                else{
                    a = hsh[i+mid-1].ff;
                    b = hsh[i+mid-1].ss;
                }
                cnt[{a,b}]++;
                if(cnt[{a,b}]>1){
                    ansl=i;
                    l=mid;
                    ok=true;
                    break;
                }
            }
            if(!ok) r=mid;
        }
        if(l) return s.substr(ansl,l);
        else return "";
    }
};

