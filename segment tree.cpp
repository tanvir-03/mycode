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

vector<int>v(M),tree(4*M);
int mn;

void build(int st, int en, int node){
    if(st==en){
        tree[node]=v[st];
        return;
    }
    build(left);
    build(right);
    tree[node] = min(tree[nd],tree[nd+1]);
}

void query(int st, int en, int node, int L, int R){
    if(R<st || en<L) return;
    if(L<=st && en<=R){
        mn=min(mn,tree[node]);
        return;
    }
    query(left,L,R);
    query(right,L,R);
}

int main(){
    fast();
    int n, q, i, l, r, j=0;
    int t=1; cin>>t;
    while(t--){
        v.clear();
        cin>>n>>q;
        v.resize(n);
        rep(i,n) cin>>v[i];
        build(0,n-1,1);
        cout<<"Scenario #"<<++j<<':'<<endll;
        while(q--){
            mn=1e9+7;
            cin>>l>>r;
            query(0,n-1,1,l-1,r-1);
            cout<<mn<<endll;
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

vector<ll>tree(4*M), v(M);
ll sum;

void build(int st, int en, int node){
    if(st==en){
        tree[node]=1LL*v[st];
        return;
    }
    build(left);
    build(right);
    tree[node] = (tree[nd]+tree[nd+1]);
}

void query(int st, int en, int node, int L, int R){
    if(R<st || en<L) return;
    if(L<=st && en<=R){
        sum+=tree[node];
        return;
    }
    query(left,L,R);
    query(right,L,R);
}

void update(int st, int en, int node, int idx, int val, int type){
    if(idx<st || idx>en) return;
    if(idx==st && st==en){
        if(type==1){
            sum=1LL*v[st];
            v[st]=val;
            tree[node]=1LL*v[st];
        }
        else{
            v[st]+=val;
            tree[node]=1LL*v[st];
        }
        return;
    }
    update(left,idx,val,type);
    update(right,idx,val,type);
    tree[node] = (tree[nd]+tree[nd+1]);
}


int main(){
    fast();
    int n, q, i, j=0, tp, x, y;
    int t=1; cin>>t;
    while(t--){
        Case(++j);
        cin>>n>>q;
        rep(i,n) cin>>v[i];
        build(0,n-1,1);
        while(q--){
            cin>>tp;
            if(tp==1){
                sum=0;
                cin>>x;
                update(0,n-1,1,x,0,1);
                cout<<sum<<endll;
            }
            else if(tp==2){
                cin>>x>>y;
                update(0,n-1,1,x,y,2);
            }
            else{
                sum=0;
                cin>>x>>y;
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

vector<ll>tree(4*M);
ll sum;

void build(int st, int en, int node){
    if(st==en){
        tree[node]=0;
        return;
    }
    build(left);
    build(right);
    tree[node]=0;
}

void update(int st, int en, int node, int L, int R){
    if(R<st || en<L) return;
    if(L<=st && en<=R){
        tree[node]++;
        return;
    }
    update(left,L,R);
    update(right,L,R);
}

void query(int st, int en, int node, int idx){
    if(idx<st || idx>en) return;
    if(idx==st && st==en){
        sum+=tree[node];
        return;
    }
    if(idx>=st && idx<=en) sum+=tree[node];
    query(left,idx);
    query(right,idx);
}

int main(){
    fast();
    int n, q, l, r, x, j=0;
    string s;
    char ch;
    int t=1; cin>>t;
    while(t--){
        Case(++j);
        cin>>s;
        n=s.size();
        build(0,n-1,1);
        cin>>q;
        while(q--){
            cin>>ch;
            if(ch=='I'){
                cin>>l>>r;
                update(0,n-1,1,l-1,r-1);
            }
            else{
                sum=0;
                cin>>x;
                query(0,n-1,1,x-1);
                if(sum%2==0) cout<<s[x-1]<<endll;
                else cout<<((s[x-1]-'0')^1)<<endll;
            }
        }
    }
}
