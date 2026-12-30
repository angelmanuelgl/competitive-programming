/*  
    * The Ultimate Topic List | Graph Theory | Depth First Search (DFS)
    * 139. Depth First Search (DFS)
    * URL: https://youkn0wwho.academy/topic-list/dfs
    * Problem: C. Mail Stamps
    * URL: https://codeforces.com/contest/29/problem/C
    * Topic: DFS | data structures | dfs and similar | graphs | implementation | *1700
    * Status: ACCEPTED
    * angelmanuelgl
*/
#include<bits/stdc++.h>
using namespace std;
// --- --- --- --- Type Aliases --- --- --- ---
typedef int64_t ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<pii> vpii;
typedef vector<vpii> vvpii;
typedef vector<pll> vpll;
// --- --- --- --- Short Macros --- --- --- ---
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define rep(i,a,b) for( int i=(a); i < (b); ++i )
#define repr(i,a,b) for( int i=(b)-1; (a) <= i; --i )
const int MOD = 1e9 + 7;
// --- --- --- --- LOGGER SETUP --- --- --- --- 
// --- Forward declarations ---
template<typename A, typename B>
ostream& operator<<(ostream &os, const pair<A, B> &p);
template<typename D, typename C>
ostream& operator<<(ostream &os, const stack<D, C> &s);
template<typename D, typename C>
ostream& operator<<(ostream &os, const queue<D, C> &q);
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream& operator<<(ostream &os, const C &v);
/// --- IMPLEMENTACIONES --- 
template<typename A, typename B> // Overload for std::pair
ostream& operator<<(ostream &os, const pair<A, B> &p ){
    return os << '(' << p.fi << ", " << p.se << ')';
}
template<typename D, typename C> // pilas
ostream& operator<<(ostream &os, const stack<D, C> &s ){
    stack<D, C> t = s; os << '[';
    while(sz(t)){os<<t.top();t.pop();if(sz(t))os<<", ";}
    return os << ']';
}
template<typename D, typename C> // colas
ostream& operator<<(ostream &os, const queue<D, C> &q ){
    queue<D, C> t = q; os << '[';
    while(sz(t)){os<<t.front();t.pop();if(sz(t))os<<", ";}
    return os << ']';
}
// Overload for Containers (excluding std::string) SFINAE
template<typename C, typename T> 
ostream& operator<<(ostream &os, const C &v ){
    os << '{'; string sep;
    for(const T &x : v) os << sep << x, sep=", "; 
    return os<<'}';
}
// Colors
#define C(n, x) constexpr auto n = "\033[1;3" #x "m"
constexpr auto RST="\033[0m";C(CYAN,6);C(GREEN,2);C(YELLOW,3);
C(MAGENTA,5);C(RED,1);C(BLUE,4); 
#undef C
// Logger Function
template<typename ...Args>
void logger(const char* col, string vars, Args&&... values){
    cerr << col << '[' << vars << "] =" << RST;
    ((cerr << " [" << values << ']'), ...); cerr << '\n';
}
// --- --- --- --- DEBUGGER SETUP --- --- --- ---    
#ifdef LOCAL
    #define DEBUG   if (true)
    #define SALTO   (cerr << '\n')  
    #define LOG(...)   logger("", #__VA_ARGS__, __VA_ARGS__)
    #define LOGC(c, ...) logger(c, #__VA_ARGS__, __VA_ARGS__)    
    #define COL(c, ...) (cerr<<c<< __VA_ARGS__ << RST << '\n')
#else
    #define DEBUG   if (false) 
    #define SALTO
    #define LOG(...)
    #define LOGC(...)
    #define COL(...)
#endif
// // // // // // // // // // // // // // // // // // // // //


void dfs( int u, int p, vi &ans, vi adylist[], int end){
    if( u == end &&  p != -1 ) return;
    ans.pb(u);

    for( int v : adylist[u] ){
        if( v == p ) continue;
        dfs( v, u, ans, adylist, end);
    }
}

int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 
    

    int n; cin >> n ;

    vpii sellos(n);
    vi vals; vals.reserve(2*n);

    rep(i, 0, n ){
        cin >> sellos[i].fi >> sellos[i].se;
        vals.pb(sellos[i].fi);
        vals.pb(sellos[i].se);
    }

    // compresion cordendas
    sort(all(vals));
    vals.erase( unique(all(vals)), vals.end() );
    auto mapeo = [&] ( int idx ) -> int {
        return lower_bound(all(vals), idx) - vals.begin();
    };

    LOG(vals);
    DEBUG{ for(int &x:vals) LOG(x, mapeo(x)); }

    int m = sz(vals);

    // grafo
    vi adylist[m];
    vi apariciones(m,0);
    rep(i, 0 , n){
        int u = mapeo(sellos[i].fi);
        int v = mapeo(sellos[i].se);
        LOG(u,v);
        adylist[u].pb(v);
        adylist[v].pb(u);
        apariciones[u]++;
        apariciones[v]++;
    }

    int ini = 1;
    LOG(apariciones);
    rep( i, 0, m){
        if( apariciones[i] != 1 ) continue;
        ini = i;
        break;
    }
    LOG(ini);

    vi ans;
    dfs(ini, -1, ans, adylist, ini);
    LOG(ans);

    rep(i, 0, sz(ans)){
        cout << vals[ ans[i] ] << " \n"[i==sz(ans)-1];
    }

}