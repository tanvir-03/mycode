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
#define M 100005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

struct S{
    int st, en;
};

vector<S>ett;
vector<int>e[M];
vector<bool>vis;
int timer;

void dfs(int x){
    ett[x].st=timer++;
    vis[x]=1;
    for(auto y: e[x]){
        if(!vis[y]){
            dfs(y);
        }
    }
    ett[x].en=timer++;
}

int main(){
    fast();
    int t=1; //cin>>t;
    while(t--){
        int n, m, i, p, q;
        timer=0;
        cin>>n;
        vis.clear(); ett.clear(); vis.resize(n+1); ett.resize(n+1);
        for(i=1; i<=n; i++) e[i].clear();
        m=n-1;
        while(m--) cin>>p>>q, e[p].pb(q), e[q].pb(p);
        dfs(1);
        for(i=1; i<=n; i++) cout<<i<<sp<<ett[i].st<<sp<<ett[i].en<<endll;
    }
}

