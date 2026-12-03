/*  
    * Contest: Codeforces Round 490 (Div. 3)
    * URL: https://codeforces.com/contest/
    * Topics: queue | stack | data structures | greeady | implementation
    * Algorithm: conteo de movimientos simplemente un for, movieo de mod a mdo+! ya cumulado
    *             recuperar respeusta con stacks y queues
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

int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int n, m; cin >> n >> m;
    int meta = n/m;
    vi cnt(m,0);
    vll a(n); 
 
    for( ll &x : a){ cin >> x;
        cnt[x%m] ++;
    }

    stack<int> modulo_indices[m];
    rep(i, 0, n){
        modulo_indices[ a[i]%m ].push(i);
    }
    rep(mod, 0, m) LOGC(YELLOW, m, modulo_indices[mod]);

    LOG(n,m,meta,a);
    LOG( cnt );

    COL(CYAN, "\n--- --- pasando --- -- \n");

    int acum =0;
    ll paso = 0;
    queue<int> pasa_alsigueinte;
    LOG(  acum, cnt );
    rep(mod, 0, m) LOGC(YELLOW, m, modulo_indices[mod]);
    
    SALTO;
    rep(x, -m, m){
        int mod = (x +m)%m;
        SALTO;
        LOGC( GREEN, mod, paso, cnt[ mod ]);
        LOG(  paso, acum, cnt );
        rep(mod, 0, m) LOGC(YELLOW, mod, modulo_indices[mod]);
        LOGC( MAGENTA, pasa_alsigueinte );
        
        // esta parte es O(n) cada elemento entra y sale una vz
        int hay = sz(modulo_indices[ mod ]);
        LOG( hay, mod, modulo_indices[ mod ]);
        if( hay < meta ){
            LOG( "if", hay, meta ); 
            while( hay < meta && sz(pasa_alsigueinte) ){
                int mover = pasa_alsigueinte.front();
                pasa_alsigueinte.pop();
                modulo_indices[ mod ].push(mover);
                hay =  sz(modulo_indices[ mod ]);
            }
        }else{
            LOG( "else",hay , meta );
            while( hay > meta   ){
                int mover = modulo_indices[ mod ].top();
                modulo_indices[ mod ].pop();
                pasa_alsigueinte.push(mover);
                hay =  sz(modulo_indices[ mod ]);
            }
        }

        // esto ya se que da repsuesta
        cnt[ mod ] += acum;
        acum = max( cnt[ mod ] - meta, 0);
        

        paso +=acum;
        cnt[ mod ] -= acum;
        SALTO;
        LOG(  paso, acum, cnt );
        rep(mod, 0, m) LOGC(YELLOW, m, modulo_indices[mod]);
        LOGC(MAGENTA, pasa_alsigueinte );

        SALTO;
    }

    COL(CYAN, "\n--- --- destino --- -- \n");

    vi mod_dest(n);
    rep(mod, 0, m){
        while( !modulo_indices[ mod ].empty() ){
            int idx = modulo_indices[ mod ].top();
            mod_dest[ idx] = mod;
            modulo_indices[ mod ].pop();
        }
    }


    COL(CYAN, "\n--- --- recostruir --- -- \n");
    vll ans(n);
    // reconstruimos los modulos
    rep(i, 0, n){
        int mod_original  = a[i]%m;
        int mod_destino = mod_dest[i];
        LOG(mod_original, mod_destino);
        ll shift = (mod_destino-mod_original+m)%m;
        ans[i] = a[i] + shift;
    }
    LOGC(BLUE,ans);
    cout << paso << "\n";
    rep(i,0, n) cout << ans[i] << " \n"[i==n-1];
}