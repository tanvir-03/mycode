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
#define repn(i,n) for(i=1; i<=n; i++)
#define all(v) v.begin(),v.end()

void fast(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
}

struct aho_corasick{
    const int max_c = 26 ;
    int N, P ;
    vector< vector<int> > next, out, GO ;
    vector<int> link, out_link ;

    aho_corasick() : N(0), P(0){ node(); }

    int node(){
        next.emplace_back(max_c, 0) ;
        GO.emplace_back(max_c, -1) ;
        link.emplace_back(0) ;
        out_link.emplace_back(0) ;
        out.emplace_back(0) ;
        return N++ ;
    }

    inline int get(char c){ return c-'a'; }

    int add_pattern(const string& pat){
        int u = 0 ;
        for(char c: pat){
            if(!next[u][ get(c) ]) next[u][ get(c) ] = node() ;
            u = next[u][ get(c) ] ;
        }
        out[u].push_back(P) ;

        return P++ ;
    }

    void compute(){
        queue<int> q ;
        q.push(0) ;

        while(!q.empty()){
            int u = q.front(); q.pop() ;
            for(int c = 0; c < max_c; c++){
                int v = next[u][c] ;
                if(!v) next[u][c] = next[ link[u] ][c] ;
                else{
                    link[v] = u ? next[ link[u] ][c] : 0 ;
                    out_link[v] = out[ link[v] ].empty() ? out_link[ link[v] ] : link[v] ;
                    q.push(v) ;
                }
            }
        }
    }

    int go(int u,char c){
        if(GO[u][ get(c) ] != -1) return GO[u][ get(c) ] ;
        if(u && !next[u][ get(c) ]) GO[u][ get(c) ] = go(link[u], c) ;
        else GO[u][ get(c) ] = next[u][ get(c) ] ;
        return GO[u][ get(c) ] ;
    }

    vector<int> search_pattern(const string& text,int n){
        int u = 0 ;
        vector<int> freq(n) ;
        for(char c: text){
            u = go(u, c) ;
            for(int v = u; v; v = out_link[v]){
                for(int id: out[v]) freq[id]++ ;
            }
        }
        return freq ;
    }

} ;


int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        aho_corasick x;
        int n, i;
        string s;
        cin>>n>>s;
        rep(i,n){
            string p;
            cin>>p;
            x.add_pattern(p);
        }
        x.compute();
        vector<int>ans = x.search_pattern(s,n);
        Case(++tc);
        for(auto x: ans) cout<<x<<endll;
    }
}




///from AK. don't understand it
//#include<bits/stdc++.h>
//using namespace std;
//#define ll long long
//#define ff first
//#define ss second
//#define pb push_back
//#define yes "YES"<<endll
//#define no "NO"<<endll
//#define sp ' '
//#define Case(i) cout<<"Case #"<<i<<": "
//#define endll '\n'
//#define ub upper_bound
//#define lb lower_bound
//#define mod 1000000007
//#define M 100005
//#define mem(x,y) memset(x,y,sizeof(x))
//#define rep(i,n) for(i=0; i<n; i++)
//#define reprev(i,n) for(i=n-1; i>=0; i--)
//#define repok(i,n,ok) for(i=0; i<n && ok; i++)
//#define repn(i,n) for(i=1; i<=n; i++)
//#define all(v) v.begin(),v.end()
//
//void fast(){
//    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
//}
//
//const int N = 1e6+7;        ///Number of characters in dictionary
//const int K = 27;           ///Alphabet size
//
//int nxt[N][K];              ///Children
//int go[N][K];               ///automaton
//
//int link[N];                ///Suffix link
//bool leaf[N];               ///isLeaf
//int par[N];                 ///Parent
//char ch[N];                 ///character of incoming edge
//int ex[N];                  ///exit link
//int sz;
//
//void init() {
//    memset(nxt, -1, sizeof nxt);
//    memset(go, -1, sizeof go);
//    memset(link, -1, sizeof link);
//    memset(leaf, 0, sizeof leaf);
//    memset(ex, -1, sizeof ex);
//    sz = 0;
//}
//
//void addString(const string &s) {
//    int cur = 0;
//    for (char c: s) {
//        int cc = c-'0';
//        if (nxt[cur][cc] == -1) {
//            nxt[cur][cc] = ++sz;
//            ch[sz] = c;
//            par[sz] = cur;
//        }
//        cur = nxt[cur][cc];
//    }
//    leaf[cur] = 1;
//}
//
//int Go(int v, char ch);
//
/////Amortized O(1)
//int getlink(int v) {
//    if (link[v] != -1)  return link[v];
//    if (v==0 || par[v] == 0)    return link[v] = 0;
//    else return link[v] = Go(getlink(par[v]), ch[v]);
//}
//
/////Amortized O(1)
//int Go (int v, char c) {
//    int cc = c-'0';
//    if (go[v][cc] != -1)     return go[v][cc];
//    if (nxt[v][cc] != -1)    return go[v][cc] = nxt[v][cc];
//    else return go[v][cc] = (v ? Go(getlink(v), c) : 0);
//}
//
/////Amortized O(1)
//int exitlink(int v) {
//    if (ex[v] != -1)             return ex[v];
//    int nxt = getlink(v);
//    if (nxt==0 || leaf[nxt])     return ex[v] = nxt;
//    return ex[v] = exitlink(nxt);
//}
//
//
/////returns number of matches (including multiple matches)
/////O(no of matches + length of s)
//int match(string s) {
//    int cur = 0;
//    int ans = 0;
//    for (auto c: s) {
//        cur = Go(cur, c);
//        int e = (leaf[cur] ? cur : exitlink(cur));
//        while (e)
//            ans++,
//            e = exitlink(e);
//    }
//    return ans;
//}
//
//int main(){
//    fast();
//    int t=1, tc=0; cin>>t;
//    while(t--){
//
//    }
//}

