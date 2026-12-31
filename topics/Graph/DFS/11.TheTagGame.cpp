/*  
    * The Ultimate Topic List | Graph Theory | Depth First Search (DFS)
    * 139. Depth First Search (DFS)
    * URL: https://youkn0wwho.academy/topic-list/dfs
    * Problem: C. The Tag Game
    * URL: https://codeforces.com/contest/813/problem/C
    * Topic: DFS | dfs and similar | graphs| *1700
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

void dfs( int u, int p, vi &depth, vi &padre, vi &loMasProfundo, vi listAdy[]){
    padre[u] = p;
    if( u != 1 )depth[u] = depth[p] +1;
    loMasProfundo[u] = depth[u];

    for( int v: listAdy[u] ){
        if( v == p) continue;
        dfs(v, u, depth, padre, loMasProfundo, listAdy);
        loMasProfundo[u] = max( loMasProfundo[u], loMasProfundo[v]);
    }

}


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 
    
    int n, x; cin >> n >> x;
    vi listAdy[n+1];
    int u,v;
    rep(i, 0, n-1){
        cin >> u >> v;
        listAdy[u].pb(v);
        listAdy[v].pb(u);
    }

    vi loMasProfundo(n+1);
    vi padre(n+1);
    vi depth(n+1,0);
    dfs(1,0, depth, padre, loMasProfundo ,listAdy);

    // en el camino de u a v nos tomamso el mas lejos
    LOG(loMasProfundo);
    LOGC(MAGENTA, depth);

    // buscamos en el camino de el ndo x a la raiz
    int nodo = x, root = 1, dist = 0, ans =0;
    while( nodo != root){
        if( dist >= depth[nodo] ) break;
        ans = max( ans, loMasProfundo[nodo]);
        
        // subir
        dist++;
        nodo = padre[nodo];
    }

    cout <<  ( ans*2) << "\n";

}