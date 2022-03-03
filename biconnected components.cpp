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

vector<int>low, tin, cmp_id, bridge_tree[M];
vector<pair<int,int>>e[M], edge;
vector<bool>vis, bridge;
int timer, id;

void dfs1(int x, int pr){
    vis[x]=true;
    tin[x]=low[x]=timer++;
    for(auto y: e[x]){
        if(y.ff==pr) continue;
        if(vis[y.ff]) low[x]=min(low[x],tin[y.ff]);
        else{
            dfs1(y.ff,x);
            low[x]=min(low[x],low[y.ff]);
            if(low[y.ff]>tin[x]) bridge[y.ss]=1;// cout<<x<<sp<<y.ff<<sp<<y.ss<<endll;
        }
    }
}

void dfs2(int x, int p){
    vis[x]=true;
    cmp_id[x]=id;
    for(auto y: e[x]){
        if(bridge[y.ss]) continue;
        if(vis[y.ff]) continue;
        dfs2(y.ff,x);
    }
}

void extra(int x){
    vis.clear();  vis.resize(x+1);
    low.clear(); low.resize(x+1);
    cmp_id.clear(); cmp_id.resize(x+1);
    edge.clear(); edge.resize(x+1);
    tin.clear(); tin.resize(x+1);
    bridge.clear(); bridge.resize(x+1);
    for(int i=0; i<=x; i++) e[i].clear(), bridge_tree[i].clear();
}

int main(){
    //fast();
    int t=1, tc=0; //cin>>t;
    while(t--){
        int n, m, i, p, q;
        timer=id=0;
        cin>>n>>m;
        extra(max(n,m));
        for(i=0; i<m; i++){
            cin>>p>>q;
            e[p].pb({q,i});
            e[q].pb({p,i});
            edge[i]={p,q};
        }
        dfs1(1,-1);
        vis.clear(); vis.resize(n+1);
        for(i=1; i<=n; i++){
            if(!vis[i]){
                dfs2(i,-1);
                id++;
            }
        }
        for(i=0; i<m; i++){
            if(bridge[i]){
                p = edge[i].ff; q = edge[i].ss;
                bridge_tree[cmp_id[p]].pb(cmp_id[q]);
                bridge_tree[cmp_id[q]].pb(cmp_id[p]);
                //cout<<i<<sp<<cmp_id[p]<<sp<<cmp_id[q]<<endll;
            }
        }
    }
}

///Lightoj 1291 real life traffic
/*
12 14
0 1
1 2
1 3
2 3
2 4
3 4
1 5
0 6
5 6
5 7
5 8
7 8
8 9
10  11

7 8
1 2
2 3
2 8
3 4
3 7
4 5
4 6
6 7

9 10
1 2
1 3
2 4
3 4
4 5
5 6
6 7
5 7
5 9
7 8

6 7
1 2
3 2
3 1
6 1
4 6
4 5
6 5
*/
