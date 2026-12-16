 /*  
    * Contest: Educational Codeforces Round 197 (Rated for Div. 2)
    * URL: https://codeforces.com/contest/2293
    * Online Mon 14 Dec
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

const int MAXLOGN = 18;
int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 


    int t; cin >> t;
    while( t-- ){
        int n; cin >> n;
        vi a(n); for( int &x:a) cin >> x;

        SALTO; SALTO;
        LOGC(YELLOW, a);
        // para cada indice saber quien es el sigueinte
        vi next(n+2,n+1);
        map<int, int> indice;
        repr(i,0,n){
            if( indice.count(a[i])) next[ i ] = indice[ a[i] ];
            indice[ a[i] ] = i;
        }
        LOG( next );

        

        vvi SP( MAXLOGN+1, vi(n+1));
        rep(i,0,n) SP[0][i] = next[i];
        rep(k, 1, MAXLOGN+1)
            for( int i=0; i + (1<<(k-1))  < n; i++)
                SP[k][i] = min( SP[k-1][i], SP[k-1][i + (1<<(k-1)) ]);
        
        auto query = [&] (int l, int r)-> int {
            int k = 31 - __builtin_clz(r-l+1);
            return min(SP[k][l], SP[k][ r - (1<<k)+1]);
        };
       
        // para cada posible intervalo [ i, next[i]] 
        // queremos ver que no haya ninguna repeticion dentro
        int ans = 0;
        COL(YELLOW, "checkeo 1");
        rep(i,0, n){
            if( next[i] >= n) continue;
            LOG( i, next[i]);
            int l = i+1, r = next[i]-1;
            // si el intervalo es vacio o solo tiene un elemneto pues se peud
            if( l >= r){
                ans++;
                LOGC(GREEN,l,r);
            } 
            // verificar [l,r]
            else if( l < r){
                // se debe cumplir next[i] > r para todo i\in [l,r]
                // equiv  min_{i\in [l,r]} next[i] > r

                // queremos saber el min_{i\in [l,r]} next[i]
                int min = query(l,r);
             
                
                if( min  >= r+1 ){ 
                    ans++;
                    LOGC(CYAN,l,r, min);
                }
            }

        }
        LOG(ans);

        // para cada posible intervalo [ i, next[next[i]]] 
        // queremos ver que no haya ninguna repeticion dentro
        COL(YELLOW, "checkeo 2");
        rep(i,0, n){
            int xt =  next[next[i]];
            if( xt >= n) continue;
            LOG( i, next[i], next[next[i]]);
            int l = i+1, r = xt-1;
            // si el intervalo es vacio o solo tiene un elemneto pues se peud
            if( l >= r){
                ans++;
                LOGC(GREEN,l,r);
            } 
            // verificar [l,r]
            else if( l < r){
                // se debe cumplir next[i] > r para todo i\in [l,r]
                // equiv  min_{i\in [l,r]} next[i] > r

                // queremos saber el min_{i\in [l,r]} next[i]
                int min = query(l,r);
             
                if( min  >= r+1 ){ 
                    ans++;
                    LOGC(CYAN,l,r, min);
                }
            }

        }

        cout << ans << "\n";
    }
}