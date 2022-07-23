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
#define M 2000005
#define mem(x,y) memset(x,y,sizeof(x))
#define rep(i,n) for(i=0; i<n; i++)
#define reprev(i,n) for(i=n-1; i>=0; i--)
#define repok(i,n,ok) for(i=0; i<n && ok; i++)
#define repn(i,n) for(i=1; i<=n; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

int fail[M];
string s, p;
vector<int>ans;

void calculate_failure1(int n){ ///way-01
    int i, j;
    fail[0]=0;
    for(i=1,j=0; i<n; i++){
        while(j>=0 && s[i]!=s[j]){
            if(j>0) j=fail[j-1];
            else j=-1;
        }
        j++;
        fail[i]=j;
    }
}

void calculate_failure2(int n){ ///way-02
    int i, j;
    fail[0]=0;
    for(i=1,j=0; i<n; i++){
        j = fail[i-1];
        while(j>0 && s[i]!=s[j]) j = fail[j-1];
        if(s[i]==s[j]) j++;
        fail[i]=j;
    }
}

void calculate_failure(int m){ ///fail[] of pattern
    int i, j;
    fail[0]=0;
    for(i=1,j=0; i<m; i++){
        j = fail[i-1];
        while(j>0 && p[i]!=p[j]) j = fail[j-1];
        if(p[i]==p[j]) j++;
        fail[i]=j;
    }
}

void calculate_match(int n, int m){
    for(int i=0, j=0; i<n; ){
        if(s[i]==p[j]) i++,j++;
        if(j==m){
            j = fail[j-1];
            ans.pb(i-m+1);
        }
        if(i<n && s[i]!=p[j]){
            if(j) j=fail[j-1];
            else i++;
        }
    }
}


int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        int n, m, i, cnt=0;
        cin>>s>>p;
        ///way-01
//        {
//            s = p+'#'+s;
//            n = s.size();
//            m = p.size();
//            calculate_failure2(n);
//            for(i=0; i<n; i++){
//                if(fail[i]==m) cnt++;
//            }
//            Case(++tc);
//            cout<<cnt<<endll;
//        }
        ///way-02
        {
            ans.clear();
            m = p.size();
            calculate_failure(m);
            n = s.size();
            calculate_match(n,m);
            Case(++tc);
            cout<<(int)ans.size()<<endll;
        }
    }
}
///Lightoj 1255
