/*  
    * Contest: Codeforces Round 1140 (Div. 3)
    * URL: https://codeforces.com/contests/2295
    * Online 11/Dec/26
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
int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 


    int t; cin >> t;

    while(t--){
        int n; ll x;
         cin >> n >> x;
        vll a(n); for( ll &x:a)cin >> x;

        vector<char> op(n,'-');
        bool posible = true;
        rep(i, 1, n){
            LOGC(YELLOW, i, a[i-1], a[i]);
            if( a[i-1] <= a[i] ) continue;
            // tenemos que hace mas grande a[i]
            // nos quedamos con el mas chico
            ll prod = a[i]*x;
            ll suma = a[i] + x;

            LOG(prod, suma, a[i-1]);
            // si ambos cumple
            LOG( prod >= a[i-1] &&  suma >= a[i-1]);
            LOG( prod >= a[i-1] );
            LOG(  suma >= a[i-1]);
            if(  prod >= a[i-1] &&  suma >= a[i-1]){
                // nos quedamos con el menor
                a[i] = min(prod, suma);
                op[i] = (suma<=prod)? '+':'*';
            }
            // si el producto cumple
            else if(  prod >= a[i-1] ){
                a[i] = prod;
                op[i] = '*';
            }
            // si la suma cumple
            else if( suma >= a[i-1] ){
                COL(GREEN,"suma");
                a[i] = suma;
                op[i] = '+';
            }

            // si no quedo
            if( a[i-1] > a[i]){
                COL(RED,"no se pudo");
                posible = false;
                break;
            }
            
            
        }
        if( !posible){ cout << "-1\n"; continue;}

        rep(i,0,n) cout << op[i]; cout << "\n";


    }
}