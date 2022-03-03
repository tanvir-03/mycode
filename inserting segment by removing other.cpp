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

int main(){
    fast();
    int t=1; //cin>>t;
    while(t--){
        int n, q, l, r, i=0, x, y;
        cin>>n>>q;
        set<pair<int,int>>st;
        st.insert({1,n});
        /// please comment out one of  loop
//        while(q--){
//            cin>>l>>r; ///here [l,r] must contain in a single segment
//            auto it = st.lower_bound({l,-1});
//            if(it==st.end()) it--; ///st has [1,10], query[2,8] then it==st.end()
//            else if(it->ff>l) it--;///st has [1,1],[2,8],[9,10], query[4,6] then it will point to [9,10] which is not the required one
//            x=it->ff; y=it->ss;
//            st.erase(it);///erase the previous segment
//            if(x==l) st.insert({l,r}), st.insert({r+1,y}); ///st has [1,1],[2,8],[9,10], query[2,5] then insert [2,5],[6,8]
//            else st.insert({x,l-1}), st.insert({l,r}), st.insert({r+1,y});///st has [1,1],[2,8],[9,10], query[4,6] then insert [2,3][4,6],[7,8]
//            Case(++i);
//            for(auto z: st) cout<<z.ff<<sp<<z.ss<<endll;///print to see if your code is working
//        }
        while(q--){
            cin>>l>>r; /// can be any boundary you want from 1 to n
            auto it = st.lower_bound({l,-1});
            if(it==st.end()) it--;///st has [1,10], query[2,8] then it==st.end()
            else if(it->ff>l) it--;///st has [1,1],[2,8],[9,10], query[4,6] then it will point to [9,10] which is not the required one
            x=it->ff; y=it->ss;
            st.erase(it);///erase the previous segment
            if(x!=l) st.insert({x,l-1});
            while(1){
                if(y>r){
                    st.insert({l,r});
                    st.insert({r+1,y});
                    break;
                }
                else if(y==r){
                    st.insert({l,r});
                    break;
                }
                auto it = st.lower_bound({y+1,-1});
                if(it==st.end()) it--;
                else if(it->ff>y+1) it--;
                y=it->ss;
                st.erase(it);
            }
            Case(++i);
            for(auto z: st) cout<<z.ff<<sp<<z.ss<<endll;
        }
    }
}
/*
input:
demo#01
10 6
2 8
4 6
5 5
3 9
6 7
1 10
demo#02
15 8
2 8
4 6
5 5
3 9
6 7
3 10
6 15
1 15
*/

