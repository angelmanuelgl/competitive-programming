/*  
    * Contest: Codeforces Round 486 (Div. 3)
    * URL: https://codeforces.com/contest/988ß
    * angelmanuelgl
    * NO COMPLETED | IN PROGRESS | DEBUGGIN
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
const int MAXLOG = 19;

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
};




int transform( numero num, int a, int b  ){
    // buscar los a y b mas cercanos
    bool hice_swap = false;
    int ia = -1, ib= -1;
    rep( i, 0, sz(num)){
        if( num[i] == a && ia == -1) ia = i;
        else if( num[i] == b && ib == -1) ib = i;
    }
    if( ia == -1 || ib == -1 ) return INT_MAX;

    // queremos mover a a la psocion 1 y b ala poscion 0
    // .... a b

    LOGC(YELLOW,a,ia,b,ib);

    // si alguno es el final
    if(  ia +1 == sz(num) || ib + 1 == sz(num) ){
        // spg a esta al final // al final los movientos son casi indidsitos
        if( ia +1 != sz(num)){
            swap(a,b); swap(ia,ib);
        }
        LOG(a,ia,b,ib);
        // necesitamos uno extra para mover
        if( num.nonzero <=2 ) return INT_MAX;
        

        
        int mov_nonzero = sz(num)-1 -  num.left_idx[1];  
        int mov_a = ia-1;
        int mov_b = ib;

        /// si no tenemos ningun nonzeroe entre a y b
        // a 0 0 0 0 0 b .... 
        // el left_idx[i] nos dice el i-esimo (idenxado en 0) 
        // indice que tiene difgito nocero // 0 primero // 1 segundo // 2 tercero
        if( ib == num.left_idx[1]    ){
            COL(CYAN, "=");
            bool estoyEnMiLugar = (hice_swap)? ib ==1 : ib == 0;
            int acerco = (estoyEnMiLugar)? 0 : 1;
            LOG( sz(num),  num.left_idx[2] , acerco  );
            mov_nonzero = sz(num)-1 -  num.left_idx[2] - acerco;  
            // -1 proquie al mover b loa cercamos el noncero 
        }
        // por si el segundo indice a mover es un 0, entonces ehay que cambiar con el segunod (1) nonzero
        else  if( ib >= num.left_idx[1]    ){
            COL(CYAN, ">=");
            mov_nonzero--;  
            // -1 proquie al mover b loa cercamos el noncero 
        }
       
        LOG(mov_a, mov_b, mov_nonzero);
        return mov_nonzero + mov_a + mov_b -1;
        // el -1 es porque moves a la primer ays egunda psocion
        // osea uno (a o b) s emeuve uno menos 
        

    }
    // si niguno esta en el final facil
    return (ia-1) + ib;


}


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    ll x; cin >> x;
    numero num(x);

    LOG( sz(num) );
    rep(i, 0, sz(num)+2) LOG(i,num[i]);
    LOG( num.nonzero );
    rep(i,0,4) LOG(i, num.left_idx[i], num.left_val[i]);

    COL(RED,"Hi");

    int t_00 = transform(num , 0, 0);
    int t_25 = transform(num , 2, 5);
    int t_50 = transform(num , 5, 0);
    int t_75 = transform(num , 7, 5);
    LOG( t_00, t_25, t_50, t_75);
}   