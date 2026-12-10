/*  
    * Contest: Codeforces Round 486 (Div. 3)
    * URL: https://codeforces.com/contest/988ß
    * angelmanuelgl
    * Complexity: O( log_10(MAXN) * MAXD * d! )
    * MAXN = 1e18 MAXD = 5 {00,25,50,75,00} divisores de 25
    * d = 2, canitdad de digitos al final
    * ACCEPTED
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
const int MAXLOG = 19;
const int INFINITE = INT_MAX;
struct numero{
    ll num; 
    int log;
    int digito[20] = {};

    int nonzero = 0;
    int left_idx[4], left_val[4];
    int size(){ return log; }

    numero( ll num_ ) : num(num_){ 
        // inicializar
        rep(i,0,4) left_idx[i] = left_val[i] = -1;
        // cada digito
        log = 0;
        while( num_ ){
            LOG(num_,log);
            digito[log] = (num_ % 10);
            log++;
            num_/=10;
        }

        // digitos mas significativos y no ceros   
        repr( i, 0, log ){
            if( !digito[i] ) continue;
            nonzero++;
            // tomar los dos mas significativos
            if( nonzero -1 < 4){
                left_idx[nonzero-1] = i;
                left_val[nonzero-1] = digito[i];
            }
        }
    }

    ll  operator[](int i){
        if( i > log) return 0;
        return digito[i];
    }

    void copy_digito( int d[20]){
        rep(i,0,20) d[i] = digito[i];
    }
};
// los indices del numeor van como las potencia de 10 que lo 
// acopanan, es decir, de izq a der
// 12 11 10 9 8 7 6 5 4 3 2 1 0 // sz = 13



// mover el arrelgo de idnces 19 18 .. 7. 6 5 4 3 2 1 0
int find_idx_idx( vi &paraMover, int val_idx){
    rep( i, 0, sz(paraMover)){
        if( val_idx == paraMover[i])return i;
    }
}
int mov( vi &paraMover, int idx_ini, int idx_fin){
    int cnt = 0;
    if( idx_ini < idx_fin){
        for( int  idx = idx_ini; idx < idx_fin; idx++){
            swap( paraMover[idx], paraMover[idx+1] );
            cnt++;
        }

    }else{
        for( int  idx = idx_ini; idx > idx_fin; idx--){
            swap( paraMover[idx], paraMover[idx-1] );
            cnt++;
        }
    }
    return cnt;
}
int transform( vi paraMover, vpii movimientos){
    LOG(movimientos);
    LOG(paraMover);
    int cnt = 0;
    for( auto x: movimientos){
        int val_ini = x.fi;
        int idx_fin = x.se;
        int idx_ini = find_idx_idx(paraMover, val_ini);
        cnt += mov( paraMover, idx_ini, idx_fin);
        LOG(x, cnt, paraMover);
    }

    // checar si si quedaron en sus posiciciones
    for( auto x: movimientos){
        int val_ini = x.fi;
        int idx_fin = x.se;
        if( paraMover[idx_fin] != val_ini) return INFINITE;
    }
    return cnt;
}

int best_transform( numero num, int a, int b, bool reverse=false  ){
    LOGC(CYAN, a, b);

    // --- --- --- a y b mas cercanos --- --- ---
    // MAS A LA DERECHA
    int ia = -1, ib= -1;
    rep( i, 0, sz(num)){
        if( num[i] == a && ia == -1) ia = i;
        else if( num[i] == b && ib == -1) ib = i;
    }
    if( ia == -1 || ib == -1 ) return INFINITE;


    if(reverse) swap(ia,ib);
    // --- --- --- el non-zero mas cercano --- --- --
    // MAS A LA IZQUIERDA
    int inonzero = -1;
    repr(i, 0, sz(num)){
        if( i == ia|| i == ib || num[i]==0 )  continue;
        inonzero = i;
        break;
    }

    // queremos mover valor a -> posicion 1 
    // y valorb -> poscion 0
    // .... a b
    LOG(ia,ib, inonzero);

    int posfinal = sz(num) -1;
    LOG(posfinal);

    // --- ---  MOVEMOS LOS INDICES --- --- 

    // ORIGINAL :  19 18 17 16 ... 4 3 2 1 0
    vi paraMover( sz(num)+1);
    iota( all(paraMover), 0 );
    LOG(paraMover);
   
    vvpii movimientos;
    if( ia == posfinal ){
        if( inonzero == -1  ) return INFINITE;
        movimientos.pb(  {{inonzero, posfinal}, {ia,1}, {ib,0}} );
        movimientos.pb(  {{inonzero, posfinal}, {ib,0}, {ia,1}} );
        movimientos.pb(  {{ib,0}, {inonzero, posfinal},  {ia,1}} );

    }else if(  ib == posfinal){
        if( inonzero == -1) return INFINITE;
        movimientos.pb(  {{ia,1}, {inonzero, posfinal}, {ib,0}} );
        movimientos.pb(  {{inonzero, posfinal}, {ia,1}, {ib,0}} );
        movimientos.pb(  {{inonzero, posfinal}, {ib,0}, {ia,1}} );
    }
    // SI NINGUNO DE LOS DOS ESTA EN EL BORDE IZQUEIRDA
    else{
        movimientos.pb(  {{ia,1}, {ib,0}} );
        movimientos.pb(  {{ib,0}, {ia,1}} );
    }

    LOG(movimientos);

    int ans =INFINITE;
    for( auto x: movimientos){
        LOGC( GREEN, x);
        int posans = transform(paraMover, x);
        ans = min(ans, posans);
        LOG(posans, ans);
        SALTO;
    }

    return ans;
}


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    ll x; cin >> x;

    if( x == 0){
        cout << "0\n"; return 0;
    }
    if( x<10){
        cout << "-1\n"; return 0;
    }
    if( x< 100){
        x += 100; // no deberia afectar
    }

    numero num(x);

    LOG( sz(num) );
    rep(i, 0, sz(num)+2) LOG(i,num[i]);
    LOG( num.nonzero );
    rep(i,0,4) LOG(i, num.left_idx[i], num.left_val[i]);

    COL(YELLOW,"--- --- TRASNFORM --- --- ");
    
    vpii pruebas = { {0,0}, {2,5}, {5,0}, {7,5} , {0,0}};
    vector<bool> r = {false, false, false, false, true};
    int posans, ans = INFINITE;
    rep( i,0, sz(pruebas)){
        LOGC(RED, pruebas[i]);
        posans = best_transform(num , pruebas[i].fi, pruebas[i].se, r[i]);
        LOGC(RED, posans);
        ans = min( ans, posans);
        SALTO;SALTO;
    }
 
    cout << ( (ans==INFINITE)?-1: ans ) << "\n";
}   