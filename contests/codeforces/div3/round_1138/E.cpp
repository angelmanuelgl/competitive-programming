/*  
    * Contest: Codeforces Round 1138 (Div. 3)
    * URL: https://codeforces.com/contest/2292/
    * angelmanuelgl
*/
#include<bits/stdc++.h>
using namespace std;
// --- --- --- --- Type Aliases --- --- --- ---
typedef int64_t ll;
typedef unsigned long long ull;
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

ll techo( ll a, ll b){
    return (a+b-1)/b;
}
ll piso( ll a, ll b){
    return a/b;
}


ll max_avance_A( int turnos, ll k){
    ll alpha = turnos/ (k+1);
    ll cnt_con_alpha_mas_uno = (turnos) % (k+1);
    ll cnt_con_alpha = k+1 -cnt_con_alpha_mas_uno;

    ll pow2 = (1ll) << (alpha);

    ll suma_alpha = pow2 - 1;
    ll suma_alpha_mas_uno = pow2*2 - 1;
    
    ll total = suma_alpha * cnt_con_alpha;
    total += suma_alpha_mas_uno * cnt_con_alpha_mas_uno;
    return total;
}

ll max_avance_s( int turnos, int a, int x){
    return (1ll) * a +  (1ll) * turnos *x; 
}

// is_posible_A_alcanza_S_in_t_turns
bool is_posible(int turnos, int a, int x, int k){
    ll posfinal_S = max_avance_s(turnos, a, x);

    ll maxi = max_avance_A( turnos, k);

    bool esposible = ( posfinal_S <= maxi);
    // LOGC( (esposible?GREEN:RED), posfinal_S, max_avance_A);


    return esposible;
}


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    int cases; cin >> cases;

    while(cases--){

        int a, x; ll k; cin >> a >> x >>k;

        LOGC(YELLOW, a, x, k);
        
        //   0 0 0 0 0 0 1 1 1 1 1 1 1
        // buscamos el ultimo 0
        ll l = 1; // f(l) = 0;
        ll r = (k+1)*35;// f(r) =1 
        LOG(l,r);
        while( l +1 < r){
            ll m = l + (r-l)/2;
            if( is_posible(m, a,x, k) )  r = m;
            else l = m;
        }
        cout << max_avance_s(l,a, x) << "\n";
    }
}