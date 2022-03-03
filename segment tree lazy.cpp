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
#define nd node+node
#define left st,(st+en)/2,nd
#define right (st+en)/2+1,en,nd+1
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

vector<ll>tree(4*M), lazy(4*M);
ll sum;

void build(ll st, ll en, ll node){
    if(st==en){
        tree[node]=lazy[node]=0;
        return;
    }
    build(left);
    build(right);
    tree[node]=lazy[nd]=lazy[nd+1]=0;
}

void query(ll st, ll en, ll node, ll L, ll R){
    if(lazy[node]!=0){
        tree[node] += lazy[node]*(en-st+1LL);
        if(st!=en){
            lazy[nd] += lazy[node];
            lazy[nd+1] += lazy[node];
        }
        lazy[node]=0;
    }
    if(R<st || en<L) return;
    if(L<=st && en<=R){
        sum += tree[node];
        return;
    }
    query(left,L,R);
    query(right,L,R);
    tree[node] = (tree[nd]+tree[nd+1]);
}

void update(ll st, ll en, ll node, ll L, ll R, ll val){
    if(lazy[node]!=0){
        tree[node] += lazy[node]*(en-st+1LL);
        if(st!=en){
            lazy[nd] += lazy[node];
            lazy[nd+1] += lazy[node];
        }
        lazy[node]=0;
    }
    if(R<st || en<L) return;
    if(L<=st && en<=R){
        tree[node] += val*(en-st+1LL);
        if(st!=en){
            lazy[nd] += val;
            lazy[nd+1] += val;
        }
        return;
    }
    update(left,L,R,val);
    update(right,L,R,val);
    tree[node] = (tree[nd]+tree[nd+1]);
}


int main(){
    fast();
    ll n, q, i, j=0, tp, x, y, z;
    int t=1; cin>>t;
    while(t--){
        Case(++j);
        cin>>n>>q;
        build(0,n-1,1);
        while(q--){
            cin>>tp;
            if(tp==0){
                cin>>x>>y>>z;
                update(0,n-1,1,x,y,z);
            }
            else{
                cin>>x>>y;
                sum=0;
                query(0,n-1,1,x,y);
                cout<<sum<<endll;
            }
        }
    }
}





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
#define M 200005
#define nd node+node
#define left st,(st+en)/2,nd
#define right (st+en)/2+1,en,nd+1
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

vector<ll>seg_tree(4*M), lazy(4*M);
ll mn;
vector<int>v, qr;

void build(int st, int en, int node){
    if(st==en){
        seg_tree[node]=1LL*v[st];
        return;
    }
    build(left);
    build(right);
    seg_tree[node]=min(seg_tree[nd+1],seg_tree[nd]);
}

void query(int st, int en, int node, int L, int R){
    if(lazy[node]!=0){
        seg_tree[node]+=lazy[node];
        if(st!=en){
            lazy[nd] += lazy[node];
            lazy[nd+1] += lazy[node];
        }
        lazy[node]=0;
    }
    if(L>en || R<st) return;
    if(L<=st && en<=R){
        mn = min(mn,seg_tree[node]);
        return;
    }
    query(left,L,R);
    query(right,L,R);
}

void update(int st, int en, int node, int L, int R, int val){
    if(lazy[node]!=0){
        seg_tree[node]+=lazy[node];
        if(st!=en){
            lazy[nd] += lazy[node];
            lazy[nd+1] += lazy[node];
        }
        lazy[node]=0;
    }
    if(L>en || R<st) return;
    if(L<=st && en<=R){
        seg_tree[node]+=1LL*val;
        if(st!=en){
            lazy[nd] += 1LL*val;
            lazy[nd+1] += 1LL*val;
        }
        return;
    }
    update(left,L,R,val);
    update(right,L,R,val);
    seg_tree[node]=min(seg_tree[nd+1],seg_tree[nd]);
}

void extract(string str)
{
   stringstream str1;
   str1<<str;
   string temp;
   int a;
   while(!str1.eof()){
     str1>>temp;
     if(stringstream(temp)>>a)
       qr.push_back(a);
       temp = "";
   }
}

int main(){
    fast();
    int t=1; //cin>>t;
    while(t--){
        int n, q, i;
        cin>>n;
        v.resize(n);
        string s;
        rep(i,n) cin>>v[i];
        build(0,n-1,1);
        cin>>q;
        cin.ignore();
        while(q--){
            getline(cin,s);
            extract(s);
            if(qr.size()==2){
                mn=1e18;
                if(qr[0]<=qr[1]) query(0,n-1,1,qr[0],qr[1]);
                else query(0,n-1,1,qr[0],n-1), query(0,n-1,1,0,qr[1]);
                cout<<mn<<endll;
            }
            else{
                if(qr[0]<=qr[1]) update(0,n-1,1,qr[0],qr[1],qr[2]);
                else update(0,n-1,1,qr[0],n-1,qr[2]), update(0,n-1,1,0,qr[1],qr[2]);
            }
            qr.clear();
        }
    }
}
