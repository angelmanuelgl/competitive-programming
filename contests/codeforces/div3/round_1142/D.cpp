/*  
    * Contest: Codeforces Round 1142 (Div. 3)
    * URL: https://codeforces.com/contest/2304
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

pii indice_wl( string &s){
    int w = -1;
    int l = -1;
    repr(i, 0, sz(s)){
        if( l==-1 && s[i]=='l') l = i;
        if( l!=-1 && w==- 1 && s[i] == 'w') w = i;

        if( l!=-1 && w !=-1) break;  
    }
    return {w,l};
}


// // // // // // // // // // // // // // // // // // // // //



int solve(int n, int k, string &s){
    LOGC(YELLOW, n, k, s);

    vvi cnt( 2,  vi(n,0));
    cnt[0][0] = (s[0]=='o');
    cnt[1][0] = (s[0]=='l');
    rep(i,1, n){
        cnt[0][i] = cnt[0][i-1];
        cnt[1][i] = cnt[1][i-1];
        if( s[i] == 'o' ) cnt[0][i]++;
        if( s[i] == 'l' ) cnt[1][i]++;
    }

    LOG( cnt[0] );
    LOG( cnt[1] );

    // cuantas o hay en [l,r]
    auto cuantas = [&]( int l, int r , char c) -> int {
        map<char, int> m = { {'o',0}, {'l',1} };
        if( l > r) 
            return 0;
        if( l == 0) 
            return cnt[m[c]][r];
        return cnt[m[c]][r] - cnt[m[c]][l-1];
    };

    
    int maxi_ans = 0;
    // ver si fijamos w en pos i
    rep(i, 1, sz(s)-1){

        LOG( i, s[i]);

        int mov = 0;
        // ver si  podemos o no poner w
        if( s[i] != 'w'){
            if(mov+1 > k) continue;
            else mov++;
        }

        // ya tenemos 'w' en s[i] y qudan k -mov moviemintos


        int o = cuantas(0, i-1, 'o');
        int l = cuantas(i+1, n-1, 'l');
        
        LOG(o, l);
        // necesitamos una l // ver si podemos ponerla
        if( l == 0){
            if(mov+1 > k) continue;
            else mov++;
        } 
        
        // la longitud actual es de o + 1 + 1 
        // ver si la podemos alargar mas // manteinedo fija la w

        int quedan = i - o;
        int add = min( quedan, k-mov);
        LOG( add, quedan);

        if( add + o <= 0 )continue;
        int pos_ans = add + o + 1 +1;


        LOGC(GREEN, i, pos_ans);
        maxi_ans = max( maxi_ans, pos_ans);

    }

    return maxi_ans;
}

int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    int t; cin >> t;

    while( t--){
        int n, k;  cin >> n >> k;
        string s; cin >> s;
        
        int ans = solve( n, k, s);
        cout << ans << "\n";
        SALTO; SALTO;
    }
}