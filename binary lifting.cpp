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

vector<int>lvl, e[M], pr, up[M];
int logs;

void dfs(int x, int val){
    lvl[x]=val;
    for(auto y: e[x]){
        if(lvl[y]==-1){
            pr[y]=x;
            dfs(y,lvl[x]+1);
        }
    }
}

int get_Kth_Ancestor(int x, int k){
    if(lvl[x]<k) return -1;
    for(int i=0; i<logs; i++){
        if(k&(1<<i)){
            x = up[x][i];
        }
    }
    return x;
}

int main(){
    //fast();
    int t=1; //cin>>t;
    while(t--){
        int n, p, q, i, j, m, x, k;
        cin>>n;
        logs=__lg(n);
        lvl.clear(); pr.clear();
        for(i=0; i<=n; i++) e[i].clear(), up[i].clear(), up[i].resize(logs+1);
        lvl.resize(n+1,-1); pr.resize(n+1);
        m=n-1;
        while(m--){
            cin>>p>>q;
            e[p].pb(q);
            e[q].pb(p);
        }
        dfs(0,0);
        ///This works only when they are sorted in increasing order from root to child
//        for(i=0; i<n; i++){
//            up[i][0]=pr[i];
//            for(j=1; j<logs; j++){
//                up[i][j]=up[up[i][j-1]][j-1];
//            }
//        }
        ///This works for all
        for(i=0; i<n; i++) up[i][0]=pr[i];
        for(j=1; j<=logs; j++){
            for(i=0; i<n; i++){
                up[i][j]=up[up[i][j-1]][j-1];
            }
        }
        for(i=0; i<n; i++){
            for(j=0; j<=5; j++){
                cout<<i<<sp<<j<<sp<<get_Kth_Ancestor(i,j)<<endll;
            }
        }
//        cin>>q;
//        while(q--){
//            cin>>x>>k;
//            cout<<get_Kth_Ancestor(x,k)<<endll;
//        }
    }
}
/*
12
1 4
2 4
11 4
4 6
6 0
3 7
7 9
8 9
9 10
5 10
10 0

12
5 6
5 0
3 0
1 0
1 4
1 2
4 7
7 11
7 8
8 9
9 10
*/
