/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: Planets Queries II
    * URL: https://cses.fi/problemset/task/1750
    * Topic: nth_ancestor |  graph | Tree | Binary Lifting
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


// --- --- --- --- BINARY LIFTING --- --- --- --- 
#define is_on(S,j) (S&(1<<(j)))
const int MAXN = 500005; 
const int LOGN = 30; // quieres de k th ancestro 1e9
int P[LOGN+1][MAXN+1];

int nth_ancestor(int u, int n){
    repr(k, 0, LOGN+1) 
        if( is_on(n,k) ) u = P[k][u];
    return u;
}

// --- --- --- --- CICLOS --- --- --- --- 
vi T[ MAXN+1 ];  // lista de adyacencia del arbol
enum {NO_VISITADO, IN_PROGESS, VISITADO};
int estado[MAXN];
int wich_ciclo[MAXN];
int pos_in_ciclo[MAXN];
map<int, int> longitud_ciclo;
void ciclos( int u, vi &ci){
    if( estado[u] == VISITADO ) return;
    estado[u] = IN_PROGESS;

    int voy = P[0][u];
    
    // ciclo
    if( estado[voy] == IN_PROGESS ){
        int tmp = u;
        int aux = 0;
        do{
            ci.pb(tmp);
            wich_ciclo[tmp] = u;
            pos_in_ciclo[tmp] = aux++;
            tmp  = P[0][tmp];
            
        }while( tmp != u);
        longitud_ciclo[u] = aux;
    }
    else{
        ciclos(voy, ci);
    }

    

    estado[u] = VISITADO;
}

// --- --- --- --- DEPTH --- --- --- --- 
int depth[MAXN+1];
bool visitado[MAXN+1];
void dfs_depth(int u){
    if( visitado[u] ) return;
    if( wich_ciclo[u] ){ 
        depth[u] = 0;
        return;
    }
    int voy = P[0][u];
    dfs_depth( voy);
    depth[u] = depth[voy]+1;
    visitado[u] = true;
}

// --- --- --- --- AXULIARES --- --- --- --- 
int wich_component(int u){
    return  wich_ciclo[ nth_ancestor(u, MAXN) ];
}
bool is_conected(int u, int v){ 
    return ( wich_component(u) == wich_component(v));
}
int in_cicle(int u){
    return wich_ciclo[u];
}
int dist_cicle(int u){
    return depth[u];
}
int entrada_ciclo(int u){
    return nth_ancestor( u, depth[u] );
}
int distancia_in_ciclo(int u, int v){
    int repre = wich_ciclo[u];
    int len = longitud_ciclo[repre];
    return (pos_in_ciclo[v]+len - pos_in_ciclo[u])%len;
}


// // // // // // // // // // // // // // // // // // // // //


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif
    
    int u,n,q; cin >> n >> q;
    rep(i, 1, n+1){
        cin >> u;
        P[0][i] = u;
    }

    COL(YELLOW, "--- --- BINARY LIFTING --- ---");
    // preclacular
    rep(k, 1, LOGN+1)
        rep(u, 1, n+1)
            P[k][u] = P[k-1][ P[k-1][u] ];
    
    //ver
    rep(i,1, n+1){
        LOGC(MAGENTA, i);
        vi llega;
        rep( d,1, 9) llega.pb( nth_ancestor(i, d));
        LOG(llega);
    }
    SALTO;

    COL(YELLOW, "--- --- CICILOS --- ---");
    // detectar ciclos
    vi ci;
    rep(i, 1,n+1) ciclos(i, ci);

    LOG(ci); SALTO;
    rep(i, 1, n+1) if(wich_ciclo[i]) LOG(i, wich_ciclo[i]);


    COL(YELLOW, "--- --- DEPTH --- ---");
    // profunidad 
    rep(i, 1, n+1)  dfs_depth(i);

    rep(i,1, n+1) LOG(i, depth[i]);
  

    COL(YELLOW, "--- --- DISTANCIAS --- ---");
    DEBUG{
        vpii test = { {2,1}, {6,1}, {2,2}, {2,5}, {1,5}, {5,1},
                    {20, 19}, {19,19}, {17,17}, {20,20} };
        for( auto x: test){
            int d =  distancia_in_ciclo(x.fi, x.se);
            LOG( x.fi, x.se, d);
        }
    }

    // queires
    int a,b;
    while(q--){
        cin >> a >> b;
        SALTO; LOG(a,b);
        if( a == b){
            cout << "0\n"; continue;
        }
        // --- --- distancia de a -> b --- --- ---

        // si no esta en la misma compoennte
        if( !is_conected(a,b) ){
            cout << "-1\n";continue;
        }
        // si b esta en ciclos ieopre se peude proque a ->b
        if( in_cicle(b) ){
            int entrada_a = entrada_ciclo(a);
            int dist_entrada_b =distancia_in_ciclo( entrada_a, b);
            int dist_a_b = dist_cicle(a) + dist_entrada_b;
            cout << dist_a_b << "\n";
            continue;
        }
        // b fuera de ciclo // por ende tambien a
        else{
            // a -> b -> ciclo
            
            // si  b esta "atras de a"
            if( dist_cicle(b) > dist_cicle(a) ){
                cout << "-1\n";continue;
            }
            // ver si se puede
            int dist_a_b  = dist_cicle(a) - dist_cicle(b);
            int avanza_a_dist = nth_ancestor(a, dist_a_b);
            if( avanza_a_dist == b){
                cout << dist_a_b << "\n";
            }else{
               cout << "-1\n";continue; 
            }

        }
        
    }
}