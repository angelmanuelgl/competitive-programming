/*  
    * The Ultimate Topic List | Data Structures (DS) | Binary Indexed Tree (BIT) 
    * 70. BIT / FenwickTree
    * URL: https://youkn0wwho.academy/topic-list/dfs
    * Problem: C. Kefa and Park
    * URL: https://codeforces.com/problemset/problem/580/C
    * Topic: DFS | dfs and similar |  graphs | trees | *1500
    * Status: COMPLETED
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


void dfs( int u, int p,  vi adylist[], vi &path_cats, vi &cats, vi &is_leaf ){
  

    // si no hay gato aqui se rommpe la cadenda consecutiva
    if( !cats[u] ) path_cats[u] = 0;
    // si si
    else
        path_cats[u] = 1 + ( (p != -1)? path_cats[p]:0 );

    // marcar hojas
    if( sz(adylist[u]) == 1 && u!=0 ) is_leaf[u] = true;

  

    for( int v: adylist[u] ){
        if( v == p) continue;
        dfs(v, u, adylist, path_cats, cats, is_leaf);
    }
   
}

void dfs_max_path_cats( int u, int p, vi adylist[],  vi &path_cats){
    if( p!= -1) 
        path_cats[u] = max( path_cats[u], path_cats[p] );

    LOGC(CYAN, u, p, path_cats[u]);
    for( int v: adylist[u] ){
        if( v == p) continue;
        dfs_max_path_cats(v, u, adylist, path_cats);
    }
}
int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    int n,k; cin >> n >> k;
    vi cats(n); for( int &x: cats) cin >> x;

    vi adylist[n];
    int u, v;
    rep(i, 0, n-1){
        cin >> u >> v, u--, v--;
        adylist[u].pb(v);
        adylist[v].pb(u);
    }

    vi path_cats(n,0);
    vi is_leaf(n,0);

    // path cats te dice la cantidad de gatos consecutivos
    dfs(0, -1, adylist, path_cats, cats, is_leaf);
    LOG(path_cats);

    // path cats te dice la cantidad maxima de gatos cosnecutivos que 
    // aparece desde la raiz al nodo
    dfs_max_path_cats(0, -1, adylist, path_cats);
    LOG(path_cats);


    SALTO;
    int ans = 0;
    rep(i, 0, n){
        LOG(i, path_cats[i], is_leaf[i]);
        if( path_cats[i] <= k && is_leaf[i] ) 
            ans++;
    }

    cout << ans << "\n";
    

}