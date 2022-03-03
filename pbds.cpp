#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/pb_ds/detail/standard_policies.hpp>
using namespace __gnu_pbds;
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

typedef tree<pair<int,int>, null_type, less<pair<int,int>>, rb_tree_tag,tree_order_statistics_node_update> new_data_set1;
typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> new_data_set2; ///single value
typedef tree<int, int, less<int>, rb_tree_tag,tree_order_statistics_node_update> new_data_set3; ///map
///rb_tree_tag, splay_tree_tag, ov_tree_tag
template <class T> using order_set1 = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template <class T> using order_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;
template <class T> using order_set2 = tree<T, null_type, greater<T>, rb_tree_tag, tree_order_statistics_node_update>;

///comparatpr sort
template <class T> using order_set_comp1 = tree<T, null_type, greater<T>, rb_tree_tag, tree_order_statistics_node_update>;
template <class T> using order_set_comp2 = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

///multiset
typedef tree<int, null_type, less_equal<int>, rb_tree_tag,tree_order_statistics_node_update> order_set;

struct S{
    int cnt, pnlt, id;
};
 bool operator>(S const&aa, S const&xyz){ ///bool operator<(S const&aa, S const&xyz) ///for less
        if(aa.cnt==xyz.cnt && aa.pnlt==xyz.pnlt) return aa.id<xyz.id;
        if(aa.cnt==xyz.cnt) return aa.pnlt<xyz.pnlt;
        return aa.cnt>xyz.cnt;
}///if we write this function in struct S it won't work, idk why.

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

int main(){
    fast();
    int n, q, i, x, y, z;
    int t=1; cin>>t;
    while(t--){
        cin>>n>>q;
        new_data_set1 st;
        order_set_comp1<S>sst;///for struct and comp for more see kattis gcpc problem
        rep(i,n) cin>>x, st.insert({i,x});
        cout<<st.begin()->ff<<sp<<st.begin()->ss<<endll;
        for(auto y: st){
            cout<<y.ff<<sp<<y.ss<<endll;
        }
        cout<<st.rbegin()->ff<<sp<<st.rbegin()->ss<<endll;
        while(q--){
            cin>>x;
            y=st.find_by_order(x)->ff;
            z=st.find_by_order(x)->ss;
            cout<<st.find_by_order(x)->ff<<sp<<st.find_by_order(x)->ss<<endll;
            cin>>x>>y;
            cout<<st.order_of_key({x,y})<<endll; ///lower_bound
            ///st.erase({y,z});
            ///erase value x from multiset:
///            x = st.order_of_key(x);
///            st.erase(st.find_by_order(x));
        }
    }
}

