/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: QTREE2 - Query on a tree II
    * URL: https://www.spoj.com/problems/QTREE2/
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
const int MAXN = 10005;
const int LOGN = 18;
vpii T[ MAXN+1 ];  // lista de adyacencia del arbol
int depth[MAXN+1];
int depth_w[MAXN+1];
int P[LOGN+1][MAXN+1];

void reset(void){
    rep(i,0,MAXN+1) T[i].clear();
    memset( depth, 0, sizeof(depth));
    memset( depth_w, 0, sizeof(depth_w));
    memset( P, 0, sizeof(P));
}

void precalc( int u, int w = 0, int p = 0){
    depth[u] = depth[p] + 1;
    depth_w[u] = depth_w[p] + w ;
    P[0][u] = p;

    rep(k, 1, LOGN+1)
        P[k][u] = P[k-1][ P[k-1][u] ];

    for( pii x : T[u] ){
        int nodo = x.fi;
        int peso = x.se;
        if( nodo != p )
            precalc(nodo,peso, u);
    }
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
    
    int t; cin >> t;
    while(t--){ 
        reset();
        int n; cin >> n;

        int u,v,w;
        rep(i,0,n-1){
            cin >> u >> v >> w;
            T[u].pb({v,w});
            T[v].pb({u,w});
        }
        
        precalc(1);

        DEBUG{
            rep(i,1,n+1) LOG(i, T[i]);
        }

        SALTO;

        int x,y,k;
        string s;
        while( true ){
            cin >> s;
            if( s == "DONE") break;
            
            // the i-node in the shorthest path from x to y
            if( s == "KTH") cin >>x >> y >> k;
            if( s == "DIST") cin >> x >> y;
            k--;
            
            if( s == "KTH")  LOGC(MAGENTA, s, x, y, k);
            if( s == "DIST") LOGC(CYAN, s, x, y);
           

            // precalculos compartidos
            int lca =  LCA(x,y);
            
            LOG(lca);

            // el k-th node en el camino x a y
            if( s == "KTH"){
                // distancias
                int d_lca_x = depth[x] - depth[lca];
                int d_lca_y = depth[y] - depth[lca]; 
                int d = d_lca_x + d_lca_y ; 
                LOG(d_lca_x, d_lca_y, d);
                if( k <= d_lca_x )
                    cout << nth_ancestor(x, k)  << "\n";
                else if( d_lca_x  < k && k <= d ){
                    int disty = d-k;
                    LOG(d,k, disty);
                    cout << nth_ancestor(y, disty) << "\n";
                }
                else
                    cout << "-1\n";
            }
            // distancia (pesada) entre x y y
            if( s== "DIST"){
                int d_lca_x_w = depth_w[x] - depth_w[lca];
                int d_lca_y_w = depth_w[y] - depth_w[lca]; 
                int d_w = d_lca_x_w + d_lca_y_w; 
                cout << d_w << "\n";
            }
        
             SALTO;
        }

       
    }
}