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
#define M 10005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

vector<int>low, e[M], tin;
set<int>cutvertex;
vector<bool>vis;
int timer;

void dfs(int x, int pr){
    int child=0;
    vis[x]=true;
    tin[x]=low[x]=timer++;
    for(auto y: e[x]){
        if(y==pr) continue;
        if(vis[y]) low[x]=min(low[x],tin[y]);
        else{
            dfs(y,x);
            low[x]=min(low[x],low[y]);
            if(low[y]>=tin[x] && pr!=-1) cutvertex.insert(x);//, cout<<y<<sp<<low[y]<<sp<<tin[x]<<sp<<x<<endll;
            child++;
        }
    }
    if(pr==-1 && child>1) cutvertex.insert(x);
}

int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        int n, m, i, p, q;
        timer=0;
        cin>>n>>m;
        vis.clear(); low.clear(); vis.resize(n+1); low.resize(n+1);
        for(i=0; i<=n; i++) e[i].clear();
        cutvertex.clear(); tin.clear(); tin.resize(n+1);
        while(m--){
            cin>>p>>q;
            e[p].pb(q); e[q].pb(p);
        }
        dfs(1,-1);
        Case(++tc);
        cout<<cutvertex.size()<<endll;
        for(auto x: cutvertex) cout<<x<<sp;
        cout<<endll;
    }
}
