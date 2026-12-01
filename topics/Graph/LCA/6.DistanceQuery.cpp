/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: DISQUERY - Distance Query
    * URL: https://www.spoj.com/problems/DISQUERY/
    * Topic: LCA | graph | Tree | Binary Lifting
    * Complexity: O( nlog n + qlog n)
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
const int MAXN = 100005;
const int LOGN = 18;
vpii T[ MAXN+1 ];  // lista de adyacencia del arbol
int depth[MAXN+1];
int P[LOGN+1][MAXN+1];

// M[0][u] = cada nodo guarda el valor de la arista hacia su padre
int shortest[LOGN+1][MAXN+1]; // M[u][k] = el maximo en [u y P[u][k] )
int longest[LOGN+1][MAXN+1]; // M[u][k] = el minimo en [u y P[u][k] )



void precalcP( int u,  int p = 0){
    depth[u] = depth[p] + 1;
    P[0][u] = p;

    rep(k, 1, LOGN+1)
        P[k][u] = P[k-1][ P[k-1][u] ];

    for( auto [v,w]:  T[u] ) if( v != p )
        precalcP(v,u);
}
void precalcM( int u, int w = INT_MAX,  int p = 0){    
    shortest[0][u] = (p==0)? INT_MAX: w;
    longest[0][u]  = (p==0)? -INT_MAX: w;

    rep(k, 1, LOGN+1){
        int v = P[k-1][u];
        shortest[k][u]= min(shortest[k-1][u], shortest[k-1][v] );
        longest[k][u] = max( longest[k-1][u],  longest[k-1][v] );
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
            mini = min( mini, shortest[k][u]);
            u = P[k][u];
        }
    }
    return mini;
}
int max_in_path_nth_ancestor(int u, int n){
    int maxi = 0;
    repr(k, 0, LOGN+1){
        if( is_on(n,k) ){ 
            maxi = max( maxi, longest[k][u]);
            u = P[k][u];
        }
    }
    return maxi;
}


// // // // // // // // // // // // // // // // // // // // //


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif
    

    int n,u,v,w; cin >> n;
    rep(i, 0, n-1){
        cin >> u >> v >> w;
        T[u].pb({v,w});
        T[v].pb({u,w});
    }

    rep(i,0, n+1) LOG(i,T[i]);

    precalcP(1);
    precalcM(1);

    int q; cin >> q;
    while( q-- ){
        cin >> u >> v;
        LOGC(RED, u, v);
        int lca = LCA(u,v);
        LOG(u,v, lca);
        int dist_lca_u = depth[u] - depth[lca];
        int dist_lca_v = depth[v] - depth[lca];
        LOG(dist_lca_u, dist_lca_v);
        int min_lca_u = min_in_path_nth_ancestor(u, dist_lca_u);
        int max_lca_u = max_in_path_nth_ancestor(u, dist_lca_u);
        int min_lca_v = min_in_path_nth_ancestor(v, dist_lca_v);
        int max_lca_v = max_in_path_nth_ancestor(v, dist_lca_v);
        int min_u_v = min(min_lca_u, min_lca_v);
        int max_u_v = max(max_lca_u, max_lca_v);
        cout << min_u_v << " " << max_u_v << "\n";
    }
}