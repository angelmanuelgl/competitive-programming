/*  
    * The Ultimate Topic List | Data Structures( DS) | Binary Indexed Tree( BIT) 
    * 70. BIT / FenwickTree
    * URL: https://youkn0wwho.academy/topic-list/bit
    * Problem: ORDERS - Ordering the Soldiers
    * URL: https://www.spoj.com/problems/ORDERS/s
    * Topic: BIT | queries | kth active elemtn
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
#define all(x)( x).begin(),( x).end()
#define sz(x)( int)(x).size()
#define rep(i,a,b) for( int i=(a); i <( b); ++i )
#define repr(i,a,b) for( int i=(b)-1;( a) <= i; --i )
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
// Overload for Containers( excluding std::string) SFINAE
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
   ( (cerr << " [" << values << ']'), ...); cerr << '\n';
}
// --- --- --- --- DEBUGGER SETUP --- --- --- ---    
#ifdef LOCAL
    #define DEBUG   if( true)
    #define SALTO  ( cerr << '\n')  
    #define LOG(...)   logger("", #__VA_ARGS__, __VA_ARGS__)
    #define LOGC(c, ...) logger(c, #__VA_ARGS__, __VA_ARGS__)    
    #define COL(c, ...)( cerr<<c<< __VA_ARGS__ << RST << '\n')
#else
    #define DEBUG   if( false) 
    #define SALTO
    #define LOG(...)
    #define LOGC(...)
    #define COL(...)
#endif
// // // // // // // // // // // // // // // // // // // // //

#define lsb(S)( (S)&(-S))
struct fenwick_tree{ // indexado en 1
    int n;
    vll BIT;
    fenwick_tree(int _n): n(_n){ BIT.resize(n+1);}
    void add( int pos, ll x ){
        while( pos <= n ){
            BIT[pos] += x; pos += lsb(pos);
        }
    }
    ll sum( int pos){
        ll res = 0;
        while( pos ){
            res += BIT[pos]; pos -= lsb(pos);
        } return res;
    }
    // OPCIONALES:
    ll sum(int l, int r) {
        if( l > r ) return 0;
        return sum(r) - sum(l - 1);
    }
    // DUALIDAD // consulta puntual querie en rango
    // construccion requeire arreglod e diferencias di = a[i] -a[i-1] // a0 = 0
    ll point( int pos ){ return sum(pos); }
    void add_range( int l, int r, ll x){
        if( l > r ) return;
        add(l, x);
        if( r+1 <=n ) add(r+1,-x);
    }
    // Kth Element Activo
    // Retorna el menor indice 'idx'( 1 <= idx <= n) tal que sum(idx) >= k.
    // Retorna n + 1 si la suma total del BIT es menor que k.
    int kth( ll k ){
        // indexado en 1
        if( k <= 0 ) return 0; 
    
        int pos = 0; ll cur = 0;

        // max{ 2^k : 2^k <= n }
        int maxPow = 1 <<( 31 - __builtin_clz(n));
        for( int pw = maxPow; pw > 0; pw >>= 1 ){
            if( pos + pw <= n && cur + BIT[pos + pw] < k ){
                pos += pw; cur += BIT[pos];
            }

        } 
        return pos + 1;
    }

};

int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 


    int t; cin >> t;

    while(t--){
        
        int n; cin >> n;
        vi a(n),ans(n,0);
        
        for( int &x:a) cin >> x;

        LOGC(YELLOW,n,a);
        fenwick_tree usado(n+2);
        

        auto imprimir = [&](void) -> void {
            DEBUG{
                cout << "usado: ";
                rep(i, 1, n+1){
                    cout << usado.sum(i,i) << " ";
                }
                cout << "\n";
            }
        };

        imprimir();
        rep(i, 1, n+1) usado.add(i,1);

        imprimir();

        repr(i, 0, n){
            LOG(i, a[i]);
            int pos = usado.kth( a[i]+1 );
            int real_pos = n-pos+1;
            LOG(pos,real_pos );

            usado.add(pos, -1);
            ans[i] = real_pos;

            imprimir();

            SALTO;
        }

        LOG(ans); 
        SALTO;

        rep(i, 0, n){
            cout << ans[i] << " \n"[i==n-1];
        }
    }
    

}