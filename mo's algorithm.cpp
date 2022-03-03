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
#define ub upper_bound
#define lb lower_bound
#define mod 1000000007
#define M 1000005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

struct S{
    int l, r, id;
};
int len=180, uv;
vector<int>v,cnt(M);

bool comp(S a,S b){
    int x=a.l/len, y=b.l/len;
    if(x==y){
        if(x&1) return a.r>b.r;
        return a.r<b.r;
    }
    return x<y;
}

void add(int idx){
    cnt[v[idx]]++;
    if(cnt[v[idx]]==1) uv++;
}
void rmv(int idx){
    cnt[v[idx]]--;
    if(cnt[v[idx]]==0) uv--;
}

int main(){
    fast();
    int n, left, right, i, q;
    int t=1; //cin>>t;
    while(t--){
        cin>>n;
        v.resize(n);
        rep(i,n) cin>>v[i];
        cin>>q;
        vector<S>qr(q);
        vector<int>ans(q);
        rep(i,q) cin>>qr[i].l>>qr[i].r, qr[i].id=i, qr[i].l--, qr[i].r--;
        sort(all(qr),comp);
        left=0; right=-1;
        rep(i,q){
            while(left<qr[i].l) rmv(left++);
            while(left>qr[i].l) add(--left);
            while(right<qr[i].r) add(++right);
            while(right>qr[i].r) rmv(right--);
            ans[qr[i].id]=uv;
        }
        rep(i,q) cout<<ans[i]<<endll;
    }
}
