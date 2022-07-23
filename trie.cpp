#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ff first
#define ss second
#define pb push_back
#define yes "YES"<<endll
#define no "NO"<<endll
#define sp ' '
#define Case(i) cout<<"Case #"<<i<<": "
#define endll '\n'
#define ub upper_bound
#define lb lower_bound
#define mod 1000000007
#define M 100005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define repn(i,n) for(i=1; i<=n; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

struct node{
    bool endmark;
    node* next[27];
    node(){
        endmark = false;
        for(int i=0; i<26; i++) next[i]=NULL;
    }
}*root;

void insert(string s){
    node* curr = root;
    int i, id;
    for(i=0; i<s.size(); i++){
        id = s[i]-'a';
        if(curr->next[id]==NULL) curr->next[id] = new node();
        curr = curr->next[id];
    }
    curr->endmark = 1;
}

bool search(string s){
    node* curr = root;
    int i, id;
    for(i=0; i<s.size(); i++){
        id = s[i]-'a';
        if(curr->next[id]==NULL) return false;
        curr = curr->next[id];
    }
    return curr->endmark;
}

void del(node*curr){
    for(int i=0; i<26; i++){
        if(curr->next[i]) del(curr->next[i]);
    }
    delete(curr);
}

int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        root = new node();
        string s;
        int n, i;
        cin>>n;
        rep(i,n) cin>>s, insert(s);
        del(root);
    }
}
