/*  
    * The Ultimate Topic List | Data Structures (DS) | Binary Indexed Tree (BIT) 
    * 70. BIT / FenwickTree
    * URL: https://youkn0wwho.academy/topic-list/bit
    * Problem: E. Tufurama
    * URL: https://codeforces.com/contest/961/problem/E
    * Topic: BIT | queries |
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

#define lsb(S) ((S)&(-S))
struct fenwick_tree{ // indexado en 1
    int n;
    vll BIT;
    fenwick_tree(int _n): n(_n){ BIT.resize(n+1);}
    void add( int pos, int x ){
        while( pos <= n ){
            BIT[pos] += x;
            pos += lsb(pos);
        }
    }
    ll sum( int pos){
        ll res = 0;
        while( pos ){
            res += BIT[pos];
            pos -= lsb(pos);
        } return res;
    }
    // OPCIONALES:
    ll sum(int l, int r) {
        if( l > r ) return 0;
        return sum(r) - sum(l - 1);
    }
    // DUALIDAD // consulta puntual querie en rango
    // construccion requeire arreglod e diferencias di = a[i] -a[i-1] // a0 = 0
    ll point( int pos ){ return sum(pos);}
    void add_range( int l, int r, ll x){
        if( l > r ) return;
        add(l, x);
        if( r+1 <=n ) add(r+1,-x);
    }
};


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 


    int n;  cin >> n;
    vi a(n+1); 
    rep(i, 1, n+1){
        cin >> a[i];
        a[i] = min(a[i], n);
    }

    LOGC(YELLOW, a);

    // parjeas (ai, i)
    vpii par(n);
    rep(i, 1 , n+1) par[i-1] = {a[i],i};
    sort(all(par));
    LOG(par);

    SALTO;
    vvi pendientes (n+1);
    rep(i, 0, n){
        // a[i] -> i
        pendientes[ par[i].fi ].pb( par[i].se );
    }


    DEBUG{
        rep(v, 1, n+1) LOG(v, pendientes[v]);
    }
    

    
    // para cada par (ai,i)
    // queremos ver cuantos j hay ya procesados tales que
    // ai >= j && aj >= i 
    // es decir procesando los primeros ai-valores
    // cuantos de esos valores complumen ser mayores a i

    ll parejas = 0;
    fenwick_tree cnt(n+2);
    rep(j, 1 , n+1){
        LOGC(CYAN, j, a[j]);
            // procesmaos el j-esimo
        cnt.add(a[j], 1);

        // en el momento j responderemos la query a[i] para i=j

        // hasta el momento hemos procesados todos los 
        // j hasta a[i]

        ll parejas_hasta_aqui = 0;
        // para i fijo queremos contar cuneots j cumplen
        // ai >= j // check procesados hasta aqui  
        // aj >= i // query BIT
        for( auto i : pendientes[j] ){
            int parejas_i = cnt.sum(n+1) - cnt.sum(i-1);        

            LOG(i, parejas_i);
            parejas_hasta_aqui += parejas_i ;
        }
        // // cuantos ai's hay de qeuries
        // ll cnt_ai_q = sz(pendientes[j]);
        // ll cnt_ai_p = cnt.sum(a[j]) - cnt.sum(a[j]-1);
        // LOGC( RED, cnt_ai_q, cnt_ai_p);
        // ll cnt_ai = cnt_ai_q;
        // LOG(cnt_ai);

        // esos se estan contando de todos contra todos
        // LOG(parejas_hasta_aqui);
        // parejas_hasta_aqui -= cnt_ai*cnt_ai;
        // parejas_hasta_aqui += (cnt_ai)*(cnt_ai-1)/2;
        // LOG(parejas_hasta_aqui);
   
        parejas += parejas_hasta_aqui;
        LOGC(GREEN, j, parejas);
        SALTO;
    }


    ll parejas_con_sigo_mismo = 0;
    rep(i, 1, n+1)
        if( a[i] >= i) parejas_con_sigo_mismo++;


    ll ans = (parejas - parejas_con_sigo_mismo)/2;

    cout << ans << "\n";
}