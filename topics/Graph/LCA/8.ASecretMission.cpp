/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: A Secret Mission
    * URL: https://lightoj.com/problem/a-secret-mission
    * Topic: MST | LCA | graph | Tree | Binary Lifting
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
struct edge{
    int from, to;
    ll w;
    const bool operator<(const edge &b)const{
        return w < b.w;
    }
};
istream& operator>>(istream& is, edge &t){
    return is >> t.from >> t.to >> t.w;
}
ostream& operator<<(ostream& os, const edge &t){
    return os << "{" << t.from << " -> " << t.to << ", " << t.w << "}";
}


struct dsu{
    vi RA, Pdsu;
    dsu(int n){
        RA.resize(n,1);
        Pdsu.resize(n);
        iota( all(Pdsu), 0);
    }
    int root( int x ){
        return x == Pdsu[x]? x : Pdsu[x] = root(Pdsu[x]);
    }
    bool join(int x, int y){
        x = root(x);
        y = root(y);
        if( x == y ) return false;
        if( RA[x]>= RA[y]) swap(x,y);
        RA[y] += RA[x];
        Pdsu[x] = y;
        return true;
    }
     bool is_join(int x, int y){
        x = root(x);
        y = root(y);
        if( x == y ) return true;
        return false;
    }
};
ll kruskal( vector<edge> &edges, int n ){
    sort( all(edges) );
    LOGC(YELLOW, edges);
    dsu mset(n+2);
    ll res = 0;
    for( edge & e : edges){
        bool isjoin = mset.is_join(e.from, e.to);
        LOGC(YELLOW, e, isjoin);
        if( isjoin )
            continue;

        LOGC(RED, e.to, T[e.to]);
        LOGC(RED, e.from, T[e.from]);

        T[e.from].pb({e.to, e.w});
        T[e.to].pb({e.from, e.w});

        LOGC(YELLOW, e.from, e.to, e.w);
        LOGC(YELLOW, e.to, e.from, e.w);

        LOGC(RED, e.to, T[e.to]);
        LOGC(RED, e.from, T[e.from]);

        mset.join(e.from, e.to);

        res += e.w;

        COL( CYAN, "check in kruskall");
        rep(i,0, n+1) LOG(i,T[i]);
        COL(CYAN, "\n");
    }
    return res;
}


// // // // // // // // // // // // // // // // // // // // //


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int test_cases; cin >> test_cases;

    rep( t, 1, test_cases+1){
        
        
        //  resetar a
        rep(i, 0, MAXN+1) T[i].clear();
        memset(depth, 0, sizeof(depth));
        memset(P, 0, sizeof(P));

        // input
        int n, m; cin >> n >>m;
        vector<edge> edges(m);
        rep( i, 0, m) cin >> edges[i];

        COL(CYAN, "\n--- --- CHECK INPUT --- ---\n");
        LOG( n, m);
        LOG(edges);
        rep(i,0, n+1) LOG(i,T[i]);

        // MST // lo guarda en T
        COL(CYAN, "\n--- --- LLAMADNO KRUSKAL --- ---\n");
        kruskal( edges, n );
        COL(GREEN, "mst copletado");
        
        COL(CYAN, "\n--- --- CHECK KRUSKAL --- ---\n");
        LOG( n, m);
        rep(i,0, n+1) LOG(i,T[i]);

        // binary Liftin con LCA
        COL(CYAN, "\n--- --- LLAMADNO BINARY LIFTING --- ---\n");
        precalcP(1);
        precalcM(1);
        COL( GREEN, "precalc binary liftin completado" );

        int q; cin >> q;
        cout << "Case " << t << ":\n";
        int u,v;
        while( q-- ){
            cin >> u >> v;
            LOGC(RED, u, v);
            int lca = LCA(u,v);
            LOG(u,v, lca);
            int dist_lca_u = depth[u] - depth[lca];
            int dist_lca_v = depth[v] - depth[lca];
            LOG(dist_lca_u, dist_lca_v);
            int max_lca_u = max_in_path_nth_ancestor(u, dist_lca_u);
            int max_lca_v = max_in_path_nth_ancestor(v, dist_lca_v);
            int max_u_v = max(max_lca_u, max_lca_v);
            cout <<  max_u_v << "\n";
        }


    }
}