/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: Codeforces | Cycle Free Flow
    * URL: https://codeforces.com/gym/102694/problem/D
    * Topic: LCA | graph | Tree | Binary Lifting | Sparse Table
    * Complexity: O( Nlog N + Q log N)
    * Puedes hacer Binary Lifting guardando mas info no solo el 2^i ancestro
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
// Daclare before   
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream& operator<<(ostream &os, const C &v);
// Overload for std::pair
template<typename A, typename B>
ostream& operator<<(ostream &os, const pair<A, B> &p) {
    return os << '(' << p.fi << ", " << p.se << ')';
}
// Overload for Containers (excluding std::string) SFINAE
template<typename C, typename T>
ostream& operator<<(ostream &os, const C &v) {
    string sep;
    for(const T &x : v) os << sep << x, sep = " ";
    return os;
}
// Colors
constexpr const char *RST="\033[0m", *GREEN="\033[1;32m", 
*YELLOW="\033[1;33m",*CYAN="\033[1;36m",*RED="\033[1;31m";
// Logger Function
template<typename ...Args>
void logger(const char* col, string vars, Args&&... values){
    cerr << col << '[' << vars << "] =" << RST;
    ((cerr << " [" << values << ']'), ...);
    cerr << '\n';
}

// --- --- --- --- DEBUGGER SETUP --- --- --- ---    
#ifdef LOCAL
    #define DEBUG   if (true)
    #define SALTO   (cerr << '\n')  
    #define LOG(...)   logger("", #__VA_ARGS__, __VA_ARGS__)
    #define LOGC(c, ...) logger(c, #__VA_ARGS__, __VA_ARGS__)    
    #define COL(c, ...) (cerr << c << __VA_ARGS__ << RST << '\n')
#else
    #define DEBUG   if (false) 
    #define SALTO
    #define LOG(...)
    #define LOGC(...)
    #define COL(...)
#endif

// // // // // // // // // // // // // // // // // // // // //
#define is_on(S,j) (S&(1<<(j)))
const int MAXN = 300005;
const int LOGN = 20;
vpii T[ MAXN+1 ];  // lista de adyacencia del arbol
int depth[MAXN+1];
int P[LOGN+1][MAXN+1];

// M[0][u] = cada nodo guarda el valor de la arista hacia su padre
int M[LOGN+1][MAXN+1]; // M[u][k] = el maximo en [u y P[u][k] )



void precalcP( int u,  int p = 0){
    depth[u] = depth[p] + 1;
    P[0][u] = p;

    rep(k, 1, LOGN+1)
        P[k][u] = P[k-1][ P[k-1][u] ];

    for( auto [v,w]:  T[u] ) if( v != p )
        precalcP(v,u);
}
void precalcM( int u, int w = INT_MAX,  int p = 0){    
    M[0][u] = w;

    rep(k, 1, LOGN+1){
        M[k][u]  = min( M[k-1][u], M[k-1][ P[k-1][u] ] ) ;
    }

    for( auto [v,w]: T[u] ) if( v != p )
        precalcM( v, w, u);
}

int LCA(int a, int b){
    if( depth[b] < depth[a] ) swap(a,b);
    int diff = depth[b] - depth[a]; 
    
    repr(k,0, LOGN+1) if( is_on(diff,k) )
        b = P[k][b];
    
    if( a== b ) return a;

    repr(k, 0, LOGN+1)
        if( P[k][a] != P[k][b] ){
            a = P[k][a];
            b = P[k][b];
        }

    return P[0][a];
}
int min_in_path_nth_ancestor(int u, int n){
    int mini = INT_MAX;
    repr(k, 0, LOGN+1){
        if( is_on(n,k) ){ 
            mini = min( mini, M[k][u]);
            u = P[k][u];
        }
    }
    return mini;
}


// // // // // // // // // // // // // // // // // // // // //


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif
    

    int n, m; cin >> n >> m;

    int u,v,w;
    rep(i,0,m){
        cin >> u >> v >> w;
        T[u].pb({v,w});
        T[v].pb({u,w});
    }
    precalcP(1);
    precalcM(1);

    rep(u, 1, n+1) LOG(u, M[0][u]);

    int q; cin >> q;
    while( q--){
        cin >> u >> v;
        int lca = LCA( u,v);
        int dist_u = depth[u] - depth[lca]; 
        int dist_v = depth[v] - depth[lca]; 
        LOG(u,v,lca);
        LOG(dist_u, dist_v);
        int mini_u = min_in_path_nth_ancestor(u, dist_u); 
        int mini_v = min_in_path_nth_ancestor(v, dist_v);
        LOG( mini_u, mini_v  );
        int ans = min(mini_u, mini_v);
        cout << ans << "\n"; 
    }
}