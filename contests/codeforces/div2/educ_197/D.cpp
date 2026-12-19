/*  
    * Contest: Educational Codeforces Round 197 (Rated for Div. 2)
    * URL: https://codeforces.com/contest/2293
    * angelmanuelgl
    * hint: para v e i fijos contar 
    * cuantas permutaciones hay con a[ p_{i-1} ] = n a[ p_i ]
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
const int MOD = 998244353;
const int MAXN = 1e6+1;
ll fact[MAXN + 1], invfact[MAXN + 1];

ll exp_bin(ll base, ll exp){
    if( !base) return base;
    ll res = 1;
    while( exp > 0 ){
        if( exp &  1 ) res = (res*base)%MOD;
        base = (base*base) %MOD;
        exp >>=1;
    }
    return res;
}


void factoriales(){
    // factoriales  n!
    fact[0] = 1;
    for( int i = 1; i <= MAXN; i++) fact[i] = (fact[i-1] * i) % MOD;

    // inversos de factoriales
    invfact[MAXN] = exp_bin(fact[MAXN], MOD - 2); // inverso usando Fermat
    for( int i = MAXN - 1; i >= 0; i--) invfact[i] = (invfact[i+1] * (i+1)) % MOD;
}

ll binomio_n_k(int n, int k) {
    if ( k < 0 || k > n ) return 0;
    return (((fact[n] * invfact[k]) % MOD) * invfact[n - k]) % MOD;
}

int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    factoriales();

    int t;  cin >> t;
    while(t-- ){
        int n; cin >> n;
        vi a(n);
        map<int, int> cnt; 
        vi V;
        for( int &x : a ){  
            cin >> x;
            if( !cnt[x]++ ) V.pb(x);
        }
        LOGC(YELLOW, a);
        LOG(V);
        
    
        ll complemento = 0;
        for( int v: V ){
            if( cnt[v] <2 ) continue;
            ll cuantos  = ( fact[n-2] *binomio_n_k( cnt[v], 2)% MOD * 2 ) %MOD;
            cuantos = (cuantos * (n-1)) %MOD;
            complemento =  (complemento+ cuantos) %MOD;
        }
  
        ll total = n * fact[n] % MOD;
        ll ans = (total- complemento + MOD) %MOD;
        LOG( total, complemento);
        cout << ans << "\n";
        SALTO; SALTO;
    }
}


// 30min pensar // hint // 15 min pensar