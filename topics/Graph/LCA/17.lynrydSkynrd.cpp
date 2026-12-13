/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: B. Lynyrd Skynyrd
    * URL: https://codeforces.com/contest/1142/problem/B
    * Topic: LCA | graph | Tree | Binary Lifting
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

// // // // // // // // // // // // // // // // // // // // //
#define is_on(S,j) (S&(1<<(j)))
const int MAXN = 200005;
const int LOGN = 18;
vi T[ MAXN+1 ];  // lista de adyacencia del arbol
int depth[MAXN+1];
int P[LOGN+1][MAXN+1];

  
int nth_ancestor(int u, int n){
    repr(k, 0, LOGN+1) 
        if( is_on(n,k) ) u = P[k][u];
    return u;
}


// // // // // // // // // // // // // // // // // // // // //


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif
    

    int n,m,q; cin >> n >> m >> q;

    vi val_next(n+1,0);
    int pi, p1, anterior = -1;
    rep( i,1, n+1){
        cin >> pi;
        if( i == 1 ) p1 = pi;
        if( anterior != -1) val_next[anterior] = pi;
        anterior = pi;
    }
    val_next[anterior] = p1;

    DEBUG{
        rep(i,1, n+1)LOG(i, val_next[i]);
    }

    // arreglo a sobre el cual se ahcen las queries
    vi a(m);
    rep(i, 0,m ){
        cin >> a[i];
    }
    LOG( a);
    // CONSTRUIR GRAFO FUNCIONAL
    
    // O( M )
    // para cada poscion saber cual es la sigueinte poscion
    // a la derecha posciion[i] = min_{j>=i} a[j] = next[ a[i]]
    int root = m; // INF
    vi val_nearest(n+1,root);
    vi idx_next(m);
    repr(i,0,m){
        val_nearest[ a[i] ] = i;
        idx_next[i] = val_nearest[ val_next[ a[i] ] ];
        P[0][ i ] = idx_next[i];
    }
    P[0][root] = root;
    LOG( idx_next);

    // preclacular el binary lfiting
    rep(k, 1, LOGN+1)
        rep(u, 0, root+1)
            P[k][u] = P[k-1][ P[k-1][u] ];
    
    DEBUG{
        rep(u, 0, root+1){
            vi nexts_u; 
            rep(k, 0, 5)  nexts_u.pb( nth_ancestor(u, k) );
            LOG(u,nexts_u);
        }
    }

    // precalcualr donde temrina la minima subsecuencia 
    // que empieza en i y es un shift cicle
    vi end(m+1);
    rep(i, 0, m) end[i] = nth_ancestor(i, n-1);
    
    // precalcuialr usma de prefijo
    vi pref_end(m+1); pref_end[m] = INT_MAX;
    repr(i,0,m) pref_end[i] = min( pref_end[i+1] , end[i]);

    // queires
    int l,r;
    while(q--){
        cin >> l >> r;
        l--; r--; // indexe en 0

        // queremos saber si existe
        // una subsecuencai que este en [l,r] y sea shif cicle de p
        // equiv
        // queremos saber si hay una subsecuecia shif cicle que empeiza en [l,r]
        // y su final este en [l,r]
        // equiv
        // quermeos saber si hay una subsecia shift cile que empieza en [l,m-1]
        // y si final <= r
        int min_end = pref_end[l];
        cout << (min_end <= r);
    }
    cout << "\n";
}