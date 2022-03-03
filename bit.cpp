#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ff first
#define ss second
#define pb push_back
#define yes "YES"<<endll
#define no "NO"<<endll
#define sp ' '
#define Case(i) cout<<"Case "<<i<<":\n"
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

vector<int>bit_tree;
int n;

void update(int idx, int val){
    while(idx<=n){
        bit_tree[idx] += val;
        idx += (idx&-idx);
    }
}

int query(int idx){
    int sum=0;
    while(idx>0){
        sum += bit_tree[idx];
        idx ^= (idx&-idx);
    }
    return sum;
}

int main(){
    fast();
    int j=0;
    int t=1; cin>>t;
    while(t--){
        Case(++j);
        string s; char ch;
        int q, l, r, x, y, z;
        cin>>s>>q;
        n=s.size();
        bit_tree.clear();
        bit_tree.resize(n+1);
        while(q--){
            cin>>ch;
            if(ch=='I'){
                cin>>l>>r;
                update(l,1);
                update(r+1,-1);
            }
            else{
                cin>>x;
                y = query(x);
//                z = query(x-1);
//                y -= z;
                if(y&1) cout<<((s[x-1]-'0')^1)<<endll;
                else cout<<s[x-1]<<endll;
            }
        }
    }
}

