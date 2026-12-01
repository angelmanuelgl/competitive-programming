/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: Kth Ancestor
    * URL: https://www.hackerrank.com/challenges/kth-ancestor/problem
    * Topic: LCA | graph | Tree | Binary Lifting
    * Just for fun i'll do online instead of preprocesing the tree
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


struct OnlineKthAncestor {   
    int root = 1;
    vi T[ MAXN+1 ];  // lista de adyacencia del arbol // deja de importar despuesd e que se inicialzia
    int depth[MAXN+1];

    int P[LOGN+1][MAXN+1];

    // para resetear eficiente
    vi nodes; map<int,int> cnt;
    void contar( int u ){ if( !cnt[u]++ ) nodes.pb(u); }

    // contar eliminaciones
    map<int,bool> borrado;

    // v es padre de u
    void init_add(int u, int p){
        T[p].pb(u);
        contar(u); contar(p); 
    }
    void reset(void){
        memset( depth, 0, sizeof(depth) );
        memset( P, 0, sizeof(P) );
        for( int u: nodes) T[u].clear();
        borrado.clear();
    }
    void precalc( void ){ precalc(root, 0); }
    void precalc( int u, int p, bool onlyme = false ){
        depth[u] = depth[p] + 1;
        P[0][u] = p;

        rep(k, 1, LOGN+1)
            P[k][u] = P[k-1][ P[k-1][u] ];

        if( onlyme ) return;
        for( int v : T[u] ) if( v != p )
            precalc(v,u);
    }

    int nth_ancestor(int u, int n){
        if( borrado[u] ) return 0;
        if( depth[u] <= n) return 0;
        repr(k, 0, LOGN+1) 
            if( is_on(n,k) ) u = P[k][u];
        return u;
    }

    void add( int u, int p){
        if( p == 0 ) root = p;
        contar(u);
        borrado[u] = false;
        // T[p].pb(u);
        precalc(u,p, true); // solo este no hijos
    }
    void erase_hoja(int u){
        borrado[u]= true;
    }
};






// // // // // // // // // // // // // // // // // // // // //

OnlineKthAncestor oka;

int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int test_cases;  cin >> test_cases;
    int n,q,u,v,k;
    rep( test_case, 0,  test_cases ){
        oka.reset();

        LOGC(RED,test_case);

        cin >> n;
        rep(i,0, n){
            // v padre de u
            cin >> u >> v;
            if( v == 0)
                oka.root = u;
            else 
                oka.init_add(u,v);
        
        }
        LOG(n);
        rep(i,0,n) LOG(oka.T[i]);
       
        oka.precalc();

        cin >> q;
        while(q--){
            short type; cin >> type;

            if( type == 0){
                //  agregar u como hoja de v
                cin >> v >> u;
                oka.add(u,v);

            }else if( type == 1 ){
                // borrar hoja v
                cin >> v;
                oka.erase_hoja(v);
                // ... // no hacemos nada no interfiere

            }else if(type == 2){
                cin >> u >> k;
                int kthu = oka.nth_ancestor(u,k);
                cout << kthu << "\n";

            }
        }

       
    }

    
}