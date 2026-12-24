/*  
    * Contest: Codeforces Round 1143 (Div. 3)
    * URL: https://codeforces.com/contests/2305
    * angelmanuelgl
*/
#include<bits/stdc++.h>
using namespace std;
// --- --- --- --- Type Aliases --- --- --- ---
typedef int64_t ll;
typedef __int128_t lll;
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


ll pow2( ll nenufar){
    repr(i, 0, 63){
        ll pow = (1ll<<i);
        if(  nenufar% pow == 0) return pow;
    }
    return 1;
}


ll gauss( ll fin){
    return fin*(fin+1)/2;
}
int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    int cases; cin >> cases;

    while(cases--){

        int n; cin >> n;
        map< ll, int> cnt;
        priority_queue<ll, vll, greater<ll> > q;


        vll a(n); for( auto &x: a){
            cin >> x;
            if( !cnt[x]++ )
                q.push(x);
        }
        LOGC(YELLOW, a);


        // vamos tomando las ranas que estan en el nenufr mas chico 
        // y la mvemos al sigueite
        ll ans = 0;
        while( !q.empty() ){

            // ini

            ll nenufar = q.top(); q.pop();
            ll ranas = cnt[nenufar];
            LOG( nenufar, ranas );

            if( ranas <= 1) continue;

            // para amortizar el final
            // no necesitmaos calcualr cuantas mas
            // solo sabemos que tenemos que mover
            if( q.empty()  ){
                ans += gauss(ranas-1);
                break;
            }


            ll next = nenufar + pow2(nenufar);
            LOG( nenufar, pow2(nenufar), next);

            ans += (ranas-1);
            cnt[nenufar] = 1;
            if( !cnt[next] ) q.push(next);
            cnt[next] += (ranas-1);


        }
       
     
        cout << ans << "\n";
        SALTO; SALTO;
    }
}