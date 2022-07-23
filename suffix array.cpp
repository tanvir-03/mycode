///1)
///from shadman shakib
///O(nlogn) or O(n)
#include <bits/stdc++.h>
using namespace std;
#define MAX 1000006
#define ll long long
#define MOD 1000000007
#define sn(n) scanf("%d",&n)
#define pr(n) printf("%d\n",n)
#define NL puts("")
#define clr(ar) memset(ar,0,sizeof ar)

char str[MAX];

int s0[(MAX/3)+10],sa0[(MAX/3)+10];
int n,ar[MAX],sa[MAX],lcp[MAX],bucket[MAX],mem[MAX<<2];

void radixsort(int* source, int* dest, int* val, int n, int lim)
{
    int i, s = 0, x;
    memset(bucket, 0, lim << 2);
    for (i = 0; i < n; i++)
        bucket[val[source[i]]]++;

    for (i = 0; i < lim; i++)
    {
        x = bucket[i];
        bucket[i] = s, s += x;
    }
    for (i = 0; i < n; i++)
        dest[bucket[val[source[i]]]++] = source[i];
}

void DC3(int* ar, int* sa, int n, int lim, int ptr)
{
    int *s12, *sa12;
    int allc = (n / 3) << 1, n0 = (n + 2) / 3;
    int i, j, k, l, c, d, p, t, m, r, counter;
    s12 = &mem[ptr], ptr += (allc + 5), sa12 = &mem[ptr], ptr += (allc + 5);

    c = 0, m = 0, r = n + ((n % 3) == 1);
    for (i = 0; i < r; i++, m++)
    {
        if (m == 3)
            m = 0;
        if (m)
            s12[c++] = i;
    }
    s12[c] = sa12[c] = s12[c + 1] = sa12[c + 1] = s12[c + 2] = sa12[c + 2] = 0;
    radixsort(s12, sa12, ar + 2, c, lim + 1);
    radixsort(sa12, s12, ar + 1, c, lim + 1);
    radixsort(s12, sa12, ar, c, lim + 1);

    counter = 0, j = -1;
    for (i = 0; i < c; i++)
    {
        if ((ar[sa12[i]] != j) || (ar[sa12[i] + 1] != k) || (ar[sa12[i] + 2] != l))
        {
            counter++;
            j = ar[sa12[i]], k = ar[sa12[i] + 1], l = ar[sa12[i] + 2];
        }
        if((sa12[i] % 3) == 1)
            s12[sa12[i] / 3] = counter;
        else
            s12[(sa12[i] / 3) + n0] = counter;
    }

    if (counter == c)
    {
        for(i = 0; i < c; i++)
            sa12[s12[i] - 1] = i;
    }
    else
    {
        DC3(s12, sa12, c, counter, ptr);
        for (i = 0; i < c; i++)
            s12[sa12[i]] = i + 1;
    }

    for (i = 0, d = 0; i < c; i++)
    {
        if (sa12[i] < n0)
            s0[d++] = (sa12[i] * 3);
    }
    radixsort(s0, sa0, ar, d, lim + 1);
    for (k = 0, l = ((n % 3) == 1), r = 0; r < n; r++)
    {
        j = sa0[k];
        i = ((sa12[l] < n0) ? (sa12[l] * 3) + 1 : ((sa12[l] - n0) * 3) + 2);
        if (l == c)
            sa[r] = sa0[k++];
        else if (k == d)
            sa[r] = i, l++;
        else
        {
            if (sa12[l] < n0)
            {
                if ((ar[i] < ar[j]) || (ar[i] == ar[j] && s12[sa12[l] + n0] <= s12[j / 3]))
                    sa[r] = i, l++;
                else
                    sa[r] = j, k++;
            }
            else
            {
                if ((ar[i] < ar[j]) || (ar[i] == ar[j] && ar[i + 1] < ar[j + 1]) || (ar[i] == ar[j] && ar[i + 1] == ar[j + 1] && s12[sa12[l] - n0 + 1] <= s12[(j /3) + n0]) )
                    sa[r] = i, l++;
                else
                    sa[r] = j, k++;
            }
        }
    }
}

void LcpArray()
{
    int i, j, k;
    for (i = 0; i < n; i++)
        ar[sa[i]] = i;
    for (k = 0, i = 0; i < n; i++, k?k--:0)
    {
        if (ar[i] == (n - 1))
            k = 0;
        else
        {
            j = sa[ar[i] + 1];
            while(((i + k) < n) && ((j + k) < n) && (str[i + k] == str[j + k]))
                k++;
        }
        lcp[ar[i]] = k;
    }
}

void Generate()
{
    int i, j, lim = 0;
    for (i = 0; i < n; i++)
    {
        ar[i] = str[i];
        if (ar[i] > lim)
            lim = ar[i];
    }

    ar[n] = ar[n + 1] = ar[n + 2] = 0;
    DC3(ar, sa, n, lim, 0);
}

int main()
{
    scanf("%s",str);
    n = strlen(str);
    Generate();
    LcpArray();
    return 0;
}


///2)
///
///o(nlogn)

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

int n ;
string str ;
vector<int> SA, RA, lcp ;

void count_sort(){
    vector<int> cnt(n) ;
    for(int i: RA) cnt[i]++ ;
    vector<int> SA_new(n), left_idx(n) ;
    left_idx[0] = 0 ;
    for(int i=1; i<n; i++) left_idx[i] = left_idx[i-1] + cnt[i-1] ;
    for(int i: SA){
        int id = RA[i] ;
        SA_new[ left_idx[id] ] = i ;
        left_idx[id]++ ;
    }
    SA = SA_new ;
}

void build_suffix_array(){
    vector<pair<char, int> > arr(n) ;
    for(int i=0; i<n; i++) arr[i] = {str[i], i} ;
    sort(arr.begin(), arr.end()) ;
    for(int i=0; i<n; i++) SA[i] = arr[i].second ;
    RA[ SA[0] ] = 0 ;
    for(int i=1; i<n; i++){
        RA[ SA[i] ] = RA[ SA[i-1] ] ;
        if(arr[i].first != arr[i-1].first) RA[ SA[i] ]++ ;
    }
    for(int k=0; (1<<k) < n; k++){
        for(int i=0; i<n; i++) SA[i] = ( SA[i] - (1<<k) + n ) % n ;
        count_sort() ;
        vector<int> rank_new(n) ;
        rank_new[ SA[0] ] = 0 ;
        for(int i=1; i<n; i++){
            pair<int,int> prev = { RA[ SA[i-1] ], RA[ (SA[i-1] + (1<<k))%n ] } ;
            pair<int,int> cur = { RA[ SA[i] ], RA[ (SA[i] + (1<<k))%n ] } ;
            rank_new[ SA[i] ] = rank_new[ SA[i-1] ] ;
            if(cur != prev) rank_new[ SA[i] ]++ ;
        }
        RA = rank_new ;
    }
}

void build_lcp(){
    int k = 0 ;
    for(int i=0; i<n; i++){
        if(RA[i] <= 0) continue ;
        int j = SA[ RA[i]-1 ] ;
        while(i+k<n && j+k<n && str[ i+k ] == str[ j+k ]) k++ ;
        lcp[ RA[i] ] = k ;
        if(k > 0) k-- ;
    }
}

void init(string _str){
    str = _str + "#" ;
    n = str.size() ;
    SA.assign(n, 0) ;
    RA.assign(n, 0) ;
    lcp.assign(n, 0) ;
    build_suffix_array() ;
    build_lcp() ;
}

int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        int m, i, x, y, l1, l2, r1, r2, mid;
        string s, tmp, tmp1;
        bool ok;
        cin>>m>>s;
        init(s);
//        for(auto x: SA) cout<<x<<sp;
//        cout<<endll;
//        for(auto x: lcp) cout<<x<<sp;
//        cout<<endll;
///for lcp of string we should traverse for(i=2; i<=n; i++)
        Case(++tc);
        while(m--){
            cin>>tmp;
            x = tmp.size();
            l1=0; r1=n;
            while(l1+1<r1){
                mid = l1+(r1-l1)/2;
                ok=true;
                tmp1 = s.substr(SA[mid],x);
                y = n-SA[mid];
                for(i=0; i<min(x,y); i++){
                    if(tmp1[i]<tmp[i]){
                        ok=false;
                        break;
                    }
                    else if(tmp1[i]>tmp[i]) break;
                }
                if(i==min(x,y)){
                    if(tmp.size()>tmp1.size()) ok=false;
                }
                if(ok) r1=mid;
                else l1=mid;
            }
            l2=0; r2=n;
            while(l2+1<r2){
                mid = l2+(r2-l2)/2;
                ok=true;
                tmp1 = s.substr(SA[mid],x);
                y = n-SA[mid];
                for(i=0; i<min(x,y); i++){
                    if(tmp1[i]>tmp[i]){
                        ok=false;
                        break;
                    }
                    else if(tmp1[i]<tmp[i]) break;
                }
                if(i==min(x,y)){
                    if(tmp.size()<tmp1.size()) ok=false;
                }
                if(ok) l2=mid;
                else r2=mid;
            }
            cout<<r2-r1<<endll;
        }
    }
}



///3)
///
///O(n)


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

const int N = 1e6 + 9;

void induced_sort(const vector<int> &vec, int val_range, vector<int> &SA, const vector<bool> &sl, const vector<int> &lms_idx) {
  vector<int> l(val_range, 0), r(val_range, 0);
  for (int c : vec) {
    if (c + 1 < val_range) ++l[c + 1];
    ++r[c];
  }
  partial_sum(l.begin(), l.end(), l.begin());
  partial_sum(r.begin(), r.end(), r.begin());
  fill(SA.begin(), SA.end(), -1);
  for (int i = lms_idx.size() - 1; i >= 0; --i)
    SA[--r[vec[lms_idx[i]]]] = lms_idx[i];
  for (int i : SA)
    if (i >= 1 && sl[i - 1]) {
      SA[l[vec[i - 1]]++] = i - 1;
    }
  fill(r.begin(), r.end(), 0);
  for (int c : vec)
    ++r[c];
  partial_sum(r.begin(), r.end(), r.begin());
  for (int k = SA.size() - 1, i = SA[k]; k >= 1; --k, i = SA[k])
    if (i >= 1 && !sl[i - 1]) {
      SA[--r[vec[i - 1]]] = i - 1;
    }
}

vector<int> SA_IS(const vector<int> &vec, int val_range) {
  const int n = vec.size();
  vector<int> SA(n), lms_idx;
  vector<bool> sl(n);
  sl[n - 1] = false;
  for (int i = n - 2; i >= 0; --i) {
    sl[i] = (vec[i] > vec[i + 1] || (vec[i] == vec[i + 1] && sl[i + 1]));
    if (sl[i] && !sl[i + 1]) lms_idx.push_back(i + 1);
  }
  reverse(lms_idx.begin(), lms_idx.end());
  induced_sort(vec, val_range, SA, sl, lms_idx);
  vector<int> new_lms_idx(lms_idx.size()), lms_vec(lms_idx.size());
  for (int i = 0, k = 0; i < n; ++i)
    if (!sl[SA[i]] && SA[i] >= 1 && sl[SA[i] - 1]) {
      new_lms_idx[k++] = SA[i];
    }
  int cur = 0;
  SA[n - 1] = cur;
  for (size_t k = 1; k < new_lms_idx.size(); ++k) {
    int i = new_lms_idx[k - 1], j = new_lms_idx[k];
    if (vec[i] != vec[j]) {
      SA[j] = ++cur;
      continue;
    }
    bool flag = false;
    for (int a = i + 1, b = j + 1;; ++a, ++b) {
      if (vec[a] != vec[b]) {
        flag = true;
        break;
      }
      if ((!sl[a] && sl[a - 1]) || (!sl[b] && sl[b - 1])) {
        flag = !((!sl[a] && sl[a - 1]) && (!sl[b] && sl[b - 1]));
        break;
      }
    }
    SA[j] = (flag ? ++cur : cur);
  }
  for (size_t i = 0; i < lms_idx.size(); ++i)
    lms_vec[i] = SA[lms_idx[i]];
  if (cur + 1 < (int)lms_idx.size()) {
    auto lms_SA = SA_IS(lms_vec, cur + 1);
    for (size_t i = 0; i < lms_idx.size(); ++i) {
      new_lms_idx[i] = lms_idx[lms_SA[i]];
    }
  }
  induced_sort(vec, val_range, SA, sl, new_lms_idx);
  return SA;
}
vector<int> suffix_array(const string &s, const int LIM = 128) {
  vector<int> vec(s.size() + 1);
  copy(begin(s), end(s), begin(vec));
  vec.back() = '$';
  auto ret = SA_IS(vec, LIM);
  ret.erase(ret.begin());
  return ret;
}
struct SuffixArray {
  int n;
  string s;
  vector<int> sa, rank, lcp;
  static const int LG = 18;
  vector<vector<int>> t;
  vector<int> lg;
  SuffixArray() {}
  SuffixArray(string _s) {
    n = _s.size();
    s = _s;
    sa = suffix_array(s);
    rank.resize(n);
    for (int i = 0; i < n; i++) rank[sa[i]] = i;
    costruct_lcp();
    prec();
    build();
  }
  void costruct_lcp() {
    int k = 0;
    lcp.resize(n - 1, 0);
    for (int i = 0; i < n; i++) {
      if (rank[i] == n - 1) {
        k = 0;
        continue;
      }
      int j = sa[rank[i] + 1];
      while (i + k < n && j + k < n && s[i + k] == s[j + k])  k++;
      lcp[rank[i]] = k;
      if (k)  k--;
    }
  }
  void prec() {
    lg.resize(n, 0);
    for (int i = 2; i < n; i++) lg[i] = lg[i / 2] + 1;
  }
  void build() {
    int sz = n - 1;
    t.resize(sz);
    for (int i = 0; i < sz; i++) {
      t[i].resize(LG);
      t[i][0] = lcp[i];
    }
    for (int k = 1; k < LG; ++k) {
      for (int i = 0; i + (1 << k) - 1 < sz; ++i) {
        t[i][k] = min(t[i][k - 1], t[i + (1 << (k - 1))][k - 1]);
      }
    }
  }
  int query(int l, int r) { // minimum of lcp[l], ..., lcp[r]
    int k = lg[r - l + 1];
    return min(t[l][k], t[r - (1 << k) + 1][k]);
  }
  int get_lcp(int i, int j) { // lcp of suffix starting from i and j
    if (i == j) return n - i;
    int l = rank[i], r = rank[j];
    if (l > r) swap(l, r);
    return query(l, r - 1);
  }
  int lower_bound(string &t) {
    int l = 0, r = n - 1, k = t.size(), ans = n;
    while (l <= r) {
      int mid = l + r >> 1;
      if (s.substr(sa[mid], min(n - sa[mid], k)) >= t) ans = mid, r = mid - 1;
      else l = mid + 1;
    }
    return ans;
  }
  int upper_bound(string &t) {
    int l = 0, r = n - 1, k = t.size(), ans = n;
    while (l <= r) {
      int mid = l + r >> 1;
      if (s.substr(sa[mid], min(n - sa[mid], k)) > t) ans = mid, r = mid - 1;
      else l = mid + 1;
    }
    return ans;
  }
  // occurrences of s[p, ..., p + len - 1]
  pair<int, int> find_occurrence(int p, int len) {
    p = rank[p];
    pair<int, int> ans = {p, p};
    int l = 0, r = p - 1;
    while (l <= r) {
      int mid = l + r >> 1;
      if (query(mid, p - 1) >= len) ans.first = mid, r = mid - 1;
      else l = mid + 1;
    }
    l = p + 1, r = n - 1;
    while (l <= r) {
      int mid = l + r >> 1;
      if (query(p, mid - 1) >= len) ans.second = mid, l = mid + 1;
      else r = mid - 1;
    }
    return ans;
  }

};


int main(){
    fast();
    int t=1, tc=0; cin>>t;
    while(t--){
        int n, m, i, x, y, l1, l2, r1, r2, mid;
        string s, tmp, tmp1;
        bool ok;
        cin>>m>>s;
        SuffixArray arr(s);
        n = s.size();
        //vector<int>SA=arr.sa;
        for(auto x: arr.lcp) cout<<x<<sp;
        cout<<endll;
        Case(++tc);
        while(m--){
            cin>>tmp;
            x = tmp.size();
            ///way-01
            //cout<<arr.upper_bound(tmp)-arr.lower_bound(tmp)<<endll;
            ///way-02
            l1=-1; r1=n;
            while(l1+1<r1){
                mid = l1+(r1-l1)/2;
                ok=true;
                tmp1 = s.substr(arr.sa[mid],x);
                y = n-arr.sa[mid];
                for(i=0; i<min(x,y); i++){
                    if(tmp1[i]<tmp[i]){
                        ok=false;
                        break;
                    }
                    else if(tmp1[i]>tmp[i]) break;
                }
                if(i==min(x,y)){
                    if(tmp.size()>tmp1.size()) ok=false;
                }
                if(ok) r1=mid;
                else l1=mid;
            }
            l2=-1; r2=n;
            while(l2+1<r2){
                mid = l2+(r2-l2)/2;
                ok=true;
                tmp1 = s.substr(arr.sa[mid],x);
                y = n-arr.sa[mid];
                for(i=0; i<min(x,y); i++){
                    if(tmp1[i]>tmp[i]){
                        ok=false;
                        break;
                    }
                    else if(tmp1[i]<tmp[i]) break;
                }
                if(i==min(x,y)){
                    if(tmp.size()<tmp1.size()) ok=false;
                }
                if(ok) l2=mid;
                else r2=mid;
            }
            cout<<r2-r1<<endll;
        }
    }
}
