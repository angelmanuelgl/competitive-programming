/*  
    * Contest: Codeforces Round 494 (Div. 3)
    * URL: https://codeforces.com/contest/1003/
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


struct mystring{
    const ll A = 911382323;
    const ll B = 972663749;
    string s;
    ll hash_val = -1, len = 0;
    mystring(string &s): s(s){
        len = sz(s);
        hash();
    }
    int size(){ return len;}
    mystring(ll hash_val, ll len):hash_val(hash_val),
        len(len){}
    bool operator==(const mystring &o)const{
        return (hash_val == o.hash_val) && (len == o.len);
    }
    bool operator!=(const mystring &other)const{
        return !(*this == other);
    }
    vi h, powA;
    ll hash(){
        if(hash_val != -1) return hash_val;
        if(len == 0) return hash_val = 0;
        h.resize(len);
        powA.resize(len + 1);
        h[0] = s[0] % B;
        powA[0] = 1;
        for(int i = 1; i < sz(s); ++i){
            h[i] = (h[i-1] * A + s[i]) % B;
            powA[i] = A * powA[i-1] % B;
        }
        powA[len] = powA[len - 1] * A % B;
        hash_val = h[sz(s) - 1];
        return hash_val;
    }
};
ostream& operator<<(ostream &os, const mystring &p ){
    return os << '(' << p.s << ", " << p.hash_val << ", " << p.len << ')';
}

bool equal( int ini, int cuantas, int a,  vll &h){
    rep(i , 0, cuantas){
        if( h[ini+i]!= h[a+i]) return false;
    }
    return true;
}
vector<mystring> w;

int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    int n; cin >> n;
    string s;

    vll h(n);
    int longitud = 0;
    rep(i,0,n){
        cin >> s;
        LOG(s);
        w.pb(s);
        LOG(w[i]);
        h[i] = w[i].hash();
        longitud += sz(s);
    }
    longitud += (n-1);

    COL( YELLOW, "---- LOG --- -- ");
    LOG(longitud);
    LOGC(YELLOW, h);
    LOGC(YELLOW,w);

    int ans = longitud;

    SALTO;
    COL( YELLOW, "---- BUSCAR --- -- ");
    // buscar apariciones de
    // w[ ini, fin]
    rep( ini, 0, n)
    for( int d = 1; ini+d<=n; d++){
        LOGC( MAGENTA, ini, d, ini+d );
        int cnt = 1;
        for( int a=ini+d; a+d<=n; a++){
            bool sePudo = equal(ini, d, a, h);
            cnt += equal(ini, d, a, h);;
            if(sePudo) a+= (d-1);
        }
        LOG(cnt);
        if( cnt == 1) continue;

        // encontramos cnt secuecnias de palabras iguales
        int espacios_entre_palabras = d-1;
        int letras_total = 0;
        
        rep( i, ini , ini+d ){
            letras_total += sz(w[i]);
            LOGC(CYAN, w[i]);
        }

        LOG(letras_total);
        LOG(espacios_entre_palabras);
        if( cnt == 1) continue;
        int quitados_por_rep = letras_total + espacios_entre_palabras;
        quitados_por_rep-= (d); //poner letras iniciales
        int posans = longitud - quitados_por_rep*cnt;
        ans = min(ans, posans);
        LOG(quitados_por_rep, posans);
    }
    cout << ans << "\n";
}
// 12:05