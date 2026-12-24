/*  
    * The Ultimate Topic List | Data Structures (DS) | Binary Indexed Tree (BIT) 
    * 70. BIT / FenwickTree
    * URL: https://youkn0wwho.academy/topic-list/bit
    * Problem: CRAYON - Crayon
    * URL: https://www.spoj.com/problems/CRAYON/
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
};

struct query{
    char c;
    int l,r,i;
};
ostream& operator<<(ostream &os, const query &p ){
    vi x = {p.l,p.r,p.i};
    return os << '(' <<  p.c << " , " << x << ')';
}

int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    //  === leer las queries ===
    int n; cin >> n;

    // guardar
    vi vals; vals.reserve(3e5+10);
    vector<query> qs(n);
    vector<pii> segmentos; 
    segmentos.reserve(2e6+10);

    // leer las queries
    for( query & q: qs){
        cin >> q.c;
        if( q.c == 'C')
            cin >> q.i;
        else{
            cin >> q.l >> q.r;
            vals.pb(q.l);
            vals.pb(q.r);
            vals.pb(q.r+1);
            
             // segmentos agregados
            if( q.c == 'D')
                segmentos.pb( {q.l, q.r} );
        } 
    }

    LOG(vals);
    LOG(segmentos);
    DEBUG 
        rep( i, 0, n) LOGC( MAGENTA,i, qs[i]);

    // compresion de coordenadas
    sort( all(vals) );
    vals.erase(unique(all(vals)), vals.end());
    int m = sz(vals)+2;
    LOG(vals);
    auto compress = [&]( int x) -> int {
        return lower_bound(all(vals),x) - vals.begin() +1;
    }; 

    // comprimir las qeuries
    for( query &q: qs){
        if( q.c != 'C'){
            q.l = compress(q.l);
            q.r = compress(q.r);
        }
        else{
            // indexo en 0 las qeuries y idncie dse segmento agregado
            q.i--;
        }
    }
    for( auto &[l,r] : segmentos){
        l = compress(l);
        r = compress(r);
    }

    DEBUG 
        rep( i, 0, n) LOGC( MAGENTA,i, qs[i]);
    

    // responder con BIT sobre arreglod e diferencias
    // mentiendo aperturas y cierres
    fenwick_tree aperturas(m), cierres(m);
    SALTO; SALTO;
    for( query q: qs){
        // agrgar segmento
        if( q.c == 'D' ){
            LOGC(GREEN, q.l,q.r);
            aperturas.add(q.l,+1);
            cierres.add(q.r+1,+1);
        }

        // borrar el i-esimo segmento agregado
        if( q.c == 'C'){
            auto [l,r] = segmentos[q.i];
            LOGC(RED, l,r);
            aperturas.add(l,-1);
            cierres.add(r+1,-1);
        }

        // consultar cuantos segmentos comaprten
        // almenso un punto comun con [l,r]
        if( q.c == 'Q'){
            // cuantos aparturas hay [1,r]
            // menos cuantos cierres hay en [1,l-1];
            int open = aperturas.sum(q.r);
            int close = cierres.sum(q.l);

            LOGC( MAGENTA, q.l, q.r);
            LOGC( MAGENTA, open, close);
            cout << open -close << "\n";
        }
    }
   
}