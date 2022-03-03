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

vector<int>table[20], v, logs(M), pow2(20);

void computelog(){
    for(int i=2; i<M; i++) logs[i]=logs[i/2]+1;
}
void PowTwo(){
    pow2[0]=1;
    for(int i=1; i<20; i++) pow2[i]=2*pow2[i-1];
}

void build_sparse_table(int n){
    int i, j;
    for(i=0; i<=logs[n]; i++){
        for(j=1; j+pow2[i]-1<=n; j++){
            if(i==0) table[i][j]=v[j-1];
            else table[i][j]=min(table[i-1][j],table[i-1][j+pow2[i-1]]);
        }
    }
}

int min_query(int l, int r){
    int length = r-l+1;
    int k=logs[length];
    return min(table[k][l],table[k][r-pow2[k]+1]);
}

int main(){
    fast();
    computelog();
    PowTwo();
    int n, q, i, j=0, l, r;
    int t=1; cin>>t;
    while(t--){
        v.clear();
        cin>>n>>q;
        for(i=0; i<20; i++) table[i].clear(), table[i].resize(n+5);
        v.resize(n+5);
        rep(i,n) cin>>v[i];
        build_sparse_table(n);
        cout<<"Scenario #"<<++j<<':'<<endll;
        while(q--){
            cin>>l>>r;
            cout<<min_query(l,r)<<endll;
        }
    }
}

