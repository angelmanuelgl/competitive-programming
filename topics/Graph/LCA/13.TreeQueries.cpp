/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: E. Tree Queries
    * URL: https://codeforces.com/contest/1328/problem/E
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
const int MAXN = 500005;
const int LOGN = 20;
vi T[ MAXN+1 ];  // lista de adyacencia del arbol
int depth[MAXN+1];
int P[LOGN+1][MAXN+1];


void precalc( int u, int p = 0){
    depth[u] = depth[p] + 1;
    P[0][u] = p;

    rep(k, 1, LOGN+1)
        P[k][u] = P[k-1][ P[k-1][u] ];

    for( int v : T[u] ) if( v != p )
        precalc(v,u);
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
    

    int u,v,n,q; cin >> n >> q;
    
    rep(i,0,n-1){
        cin >> u >>v;
        T[u].pb(v);
        T[v].pb(u);
    }
    
    rep(i,1,n+1) LOG( i, T[i]);

    precalc(1,0);

    int k; vi vq;
    while(q--){
        cin >> k;
        vq.resize(k);
        rep(i,0,k) cin >> vq[i];

        LOGC(MAGENTA,k,vq);

        // nos tomamos el mas bajo
        int theUnder = vq[0];
        rep(i,0,k){
            if( depth[ vq[i] ] > depth[ theUnder ] ) 
                theUnder = vq[i];
        }

        LOG( theUnder);

        bool posible  = true;
        rep(i,0, k){
            if( vq[i] == 1 ) continue; // la raiz siempre esta
            // ver si esta o esa dist uno
            LOGC(CYAN, i);
            bool enElCamino = ( LCA(theUnder, vq[i]) ==  vq[i] );
            bool dist1DelCamino = ( LCA(theUnder, P[0][ vq[i]] ) == P[0][ vq[i]] );
            LOG( enElCamino, dist1DelCamino);
            if( enElCamino || dist1DelCamino ) continue;

            // no esta
            posible = false;
            break;
        }
        cout << ( (posible)?"YES\n": "NO\n" );
    }
}