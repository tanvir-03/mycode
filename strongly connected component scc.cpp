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

vector<int>e1[M], e2[M], component[M];
vector<bool>vis;
stack<int>stck;

void dfs1(int x){
    vis[x]=true;
    for(auto y: e1[x]){
        if(!vis[y]) dfs1(y);
    }
    stck.push(x);
}

void dfs2(int x, int y){
    component[y].pb(x);
    vis[x]=true;
    for(auto z: e2[x]){
        if(!vis[z]) dfs2(z,y);
    }
}

int main(){
    fast();
    int t=1; //cin>>t;
    while(t--){
        int n, m, i, p, q, x, nth_comp=0;
        cin>>n>>m;
        vis.clear(); vis.resize(n+1);
        for(i=0; i<=n; i++) e1[i].clear(), e2[i].clear(), component[i].clear();
        while(m--){
            cin>>p>>q;
            e1[p].pb(q);
            e2[q].pb(p);
        }
        for(i=0; i<n; i++){
            if(!vis[i]) dfs1(i);
        }
        vis.clear(); vis.resize(n+1);
        while(!stck.empty()){
            x = stck.top();
            stck.pop();
            if(!vis[x]) dfs2(x,nth_comp++);
        }
    }
}
