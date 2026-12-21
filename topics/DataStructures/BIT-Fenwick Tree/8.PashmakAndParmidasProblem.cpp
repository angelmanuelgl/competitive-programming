/*  
    * The Ultimate Topic List | Data Structures (DS) | Binary Indexed Tree (BIT) 
    * 70. BIT / FenwickTree
    * URL: https://youkn0wwho.academy/topic-list/bit
    * Problem: D. Pashmak and Parmida's problem
    * URL: https://codeforces.com/contest/459/problem/D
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
};


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    int n; cin >> n;
    int idx = 1;
    map<int,int> val_nval;
    vi a(n), b(n);
    rep( i, 0, n){
        cin >> a[i];
        if( !val_nval.count( a[i] )  ){
            val_nval[ a[i] ] = idx++;
        }
        b[i] = val_nval[ a[i] ];
    }

    LOGC(YELLOW, a);
    LOGC(YELLOW, b);

    // f( 1, i ai) = 
    // cantida de valores k \in [1,i] tq ak = ai
    // dado ai fijos
    vi contadorItoD(n+1,0);
    vi f_1_k_ak(n,0);
    rep(k, 0, n)
        f_1_k_ak[k] = ++contadorItoD[ b[k] ];
    
    
    LOG( f_1_k_ak );


    // f(j, n, aj) = 
    // cantidad de valores k \in [j,n] tq ak = aj
    // dado aj fijo
    vi contadorDtoI(n+1,0);
    vi f_k_n_ak(n,0);
    repr(k, 0, n)
        f_k_n_ak[k] = ++contadorDtoI[ b[k] ];
    

    LOG(f_k_n_ak);

    COL(RED, "end");

    ll ans = 0 ;
    fenwick_tree vals_f_jnaj(n);
    repr( j, 0, n){
      
        int f_1iai = f_1_k_ak[j];
        
        // cautnos i hay tal que 
        // i < j  && f( 1, i, ai) > f( j, n aj)
        // ===
        // cuantos j ya procesados hay tal que 
        // f_1iai > f( j, n aj)
        ll add = vals_f_jnaj.sum(f_1iai-1);

       
        ans += add;

        // contarlos depsues
        int f_jnaj  = f_k_n_ak[j];
        vals_f_jnaj.add( f_jnaj,  1);

        LOG(j,  f_1iai, f_jnaj , add);
    }


    cout << ans << "\n";
}