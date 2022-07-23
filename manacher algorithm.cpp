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
#define M 1000005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define repn(i,n) for(i=1; i<=n; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

int d1[M], d2[M];
string s;

void manacher(int n) {
    for(int i=0, left=0, right=-1; i<n; i++){
        int k=(i>right ? 1 : min(d1[left+right-i],right-i));
        while(i-k>=0 && i+k<n && s[i-k]==s[i+k]) k++;
        d1[i]=k--;
        if(i+k>right) left=i-k, right=i+k;
    }
    for(int i=0, left=0, right=-1; i<n; i++){
        int k=(i>right? 0: min(d2[left+right-i+1],right-i+1))+1;
        while(i-k>=0 && i+k-1<n && s[i-k]==s[i+k-1]) k++;
        d2[i] = --k;
        if(i+k-1>right) left=i-k, right=i+k-1;
    }
}

int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        int i, n, mx=0;
        cin>>s;
        n = s.size();
        manacher(n);
//        reprev(i,n){
//            if(d1[i]==n-i) mx = max(mx,d1[i]*2-1);
//            if(d2[i]==n-i) mx = max(mx,d2[i]*2);
//        }
//        Case(++tc);
//        cout<<n+(n-mx)<<endll;
        rep(i,n) mx = max(mx,max(d1[i]*2-1,d2[i]*2));
        cout<<mx<<endll;
    }
}
