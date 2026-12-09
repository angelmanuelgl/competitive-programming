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
};
// los indices del numeor van como las potencia de 10 que lo 
// acopanan, es decir, de izq a der
// 12 11 10 9 8 7 6 5 4 3 2 1 0 // sz = 13



int transform( numero num, int a, int b  ){
    LOGC(CYAN, a, b);
    // buscar los a y b mas cercanos
    // MAS A LA DERECHA
    int ia = -1, ib= -1;
    rep( i, 0, sz(num)){
        if( num[i] == a && ia == -1) ia = i;
        else if( num[i] == b && ib == -1) ib = i;
    }
    if( ia == -1 || ib == -1 ) return INFINITE;

    // queremos mover a a la posicion 1 y b a la poscion 0
    // .... a b
    LOG(ia,ib);

    int mova = abs(ia - 1);
    int movb = ib - 0;

    // buscamos el primer non zero que no estemos usado
    // MAS A LA IZQUIERDA
    int inonzero = -1;
    repr(i, 0, sz(num)){
        if( i == ia || i == ib || num[i]==0)  continue;
        inonzero = i;
        break;
    }
    // mover el nonzero si es necesario
    int posfinal = sz(num) -1;
    int mov_nonzero = 0; 
    if( ia == posfinal || ib == posfinal){
        if( inonzero == -1) return INFINITE;
        mov_nonzero = posfinal - inonzero;
        LOG( inonzero);
    }

    // ver que pasa con los movimienotos para acerca el noncero
    // solo nos interesan si es el ultimo
    if( ia  == posfinal ){
        COL(GREEN, "dentro if A");
        // mover me acerca el a
        mova--;
        // N = num[inonzero]
        // si tenemos A 0 0 B 0 N _ _ _ _  mover non zeroa cerca al b
        if( ib > inonzero ) movb--;
        // si tenemos A 0 0 N 0 B _ _ _ _ 
    }
    else if( ib  == posfinal ){
        COL(RED, "dentro if B");
        // mover me acerca el b
        movb--;
        // N = num[inonzero]
        // si tenemos B 0 0 _ _ _ N 0 A mover el a me lo acerca 
        if( ib > inonzero ){
            // si esta en su posicion quedara en su posicon depsues de mover el A
            if( ib == 2)
                movb +=0;
            // si no entonces lo acerca pero despes tendra que mover otro mas cuando apse A
            else 
                movb += (-1+1);
        } 
        // si tenemos A 0 0 N 0 B _ _ _ _ 
    }

    // si ninguno de los dos y a y b cruzados
    else{
        if( ib > ia) ia++;
        mova = abs(ia - 1);
        movb = ib - 0;
    }
    LOG(mova, movb, mov_nonzero);
    return mova + movb + mov_nonzero;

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

    COL(YELLOW,"--- --- TRASNFORM --- --- ");

    int t_00 = transform(num , 0, 0);
    int t_25 = transform(num , 2, 5);
    int t_50 = transform(num , 5, 0);
    int t_75 = transform(num , 7, 5);
    LOG( t_00, t_25, t_50, t_75);
    int ans = min( min(t_00, t_25),  min(t_50, t_75) );
    cout << ( (ans==INFINITE)?-1: ans ) << "\n";
}   