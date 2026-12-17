/*  
    * Contest: Codeforces Round 855 (Div. 3)
    * URL: https://codeforces.com/contest/1800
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
const int SIGMA = 'Z' - 'A' +1;


void DFS( int mark, int i, vi &arr, int k){
    if( arr[i] != -1) return;
    arr[i] = mark;
    // LOGC(GREEN, mark,i);
    if( i +k < sz(arr))   DFS(mark, i +k, arr, k);
    if( i +k+1 < sz(arr)) DFS(mark, i +k+1, arr, k);
    if( i -k >= 0 )       DFS(mark, i -k, arr, k);
    if( i -(k+1) >= 0 )   DFS(mark, i -(k+1) , arr, k);
}
int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    int caso; cin >> caso;
    while( caso-- ){
        int n, k; cin >> n >> k;
        string s, t;
        cin >> s >> t;

      
        LOGC(YELLOW, n,k);
        LOGC(YELLOW, s,t);
        // letras_in_ciclo = // lic
        
        vi compconexas(n,-1);
        int cnt_compconexas = 0; 
        rep(i,0,n){
            if( compconexas[i] == -1){
                DFS(cnt_compconexas,i, compconexas, k);
                cnt_compconexas++;
            } 
        }
        LOG(compconexas);

        // leters in conex componene
        vvi licc_s ( cnt_compconexas, vi(SIGMA,0));
        vvi licc_t ( cnt_compconexas, vi(SIGMA,0));
        
        rep(i, 0, n){
            licc_s[ compconexas[i] ][ s[i]-'a' ]++;
            licc_t[ compconexas[i] ][ t[i]-'a' ]++;
        }

        COL(MAGENTA, "--- letras en cada comp conex---");

        bool posible = true;
        rep(i, 0, cnt_compconexas){
            LOG(licc_s[i]);
            LOG(licc_t[i]);

            if(licc_s[i] != licc_t[i])
                posible = false;

            SALTO;
        }

        cout << (posible?"YES\n":"NO\n");
        
        SALTO; SALTO; 
    }
}