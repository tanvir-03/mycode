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

int z[M];
string s;

void calculate_z(int n){
    int left=0, right=0;
    z[0]=0;
    for(int i=1; i<n; i++) {
        if(i>right){
            left=right=i;
            while(right<n && s[right]==s[right-left]) right++;
            z[i]=right-left;
            right--;
        }
        else{
            int j=i-left;
            if(z[j]<right-i+1) z[i]=z[j];
            else{
                left=i;
                while(right<n && s[right]==s[right-left]) right++;
                z[i]=right-left;
                right--;
            }
        }
    }
}

int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        int n, m, i, cnt=0;
        string p;
        cin>>s>>p;
        s = p+'#'+s;
        n = s.size();
        m = p.size();
        calculate_z(n);
        for(i=0; i<n; i++){
            if(z[i]==m) cnt++;
        }
        Case(++tc);
        cout<<cnt<<endll;
    }
}

///Lightoj 1255
