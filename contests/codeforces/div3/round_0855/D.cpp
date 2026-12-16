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
ll exp_bin(ll base, ll exp, ll MOD){
    if( !base) return base;
    ll res = 1;
    while( exp > 0 ){
        if( exp &  1 ) res = (res*base)%MOD;
        base = (base*base) %MOD;
        exp >>=1;
    }
    return res;
}


struct mystring{
    ll A = 911382323;
    ll B = 972663749;
    string s;
    ll hash_val = -1, len = 0;
    mystring(const string &s): s(s){
        len = sz(s);
        hash();
    }
    mystring(const string &str, ll base, ll mod)
        : A(base), B(mod), s(str) {
        len = sz(s);
        hash();
    }
    int size(){ return len;}

    mystring(ll hash_val_, ll len_, ll base, ll mod)
        : hash_val(hash_val_), len(len_), A(base), B(mod) {}

    bool operator==(const mystring &o)const{
        return (hash_val == o.hash_val) && (len == o.len);
    }
    bool operator!=(const mystring &other)const{
        return !(*this == other);
    }
    vll h, powA;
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
    mystring hash_substring(ll i, ll j){
        if(i < 0 || j >= len || i > j) return mystring(0, 0,A,B);
        if( hash_val == -1) hash();
        if( i == 0 ) return mystring(h[j], j+1,A,B);
        ll nhash = (h[j]-h[i-1]*powA[j-i+1]%B + B)%B;
        return mystring(nhash,j-i+1, A,B);
    }
    mystring operator+(const mystring &o)const{
        // si alguna vacia
        if( len == 0) return o;
        if( o.len == 0) return mystring(hash_val, len, A,B);
        // juntar
        ll pA = exp_bin(A, o.len, B);
        ll nhash = (hash_val * pA%B + o.hash_val) %B;
        ll nlen = len + o.len;
        return mystring(nhash, nlen, A,B);
    }
    // elimina 
    // s0 s1 s2 .. si-1 _ _ ...  si+2
    friend ostream& operator<<(ostream &os, const mystring &m) {
        return os << "(h: " << m.hash_val << ", l: " << m.len << ")";
    }


    ll eliminar(int i, int j){
        mystring izq = hash_substring(0, i-1),
        der = hash_substring(j+1,len-1 );
        LOG(izq, der);
        mystring ans = izq+ der;
        return ans.hash_val;
    }
};

const ll A1 = 911382323LL, B1 = 972663749LL;
const ll A2 = 1000000007LL, B2 = 1000000009LL;
int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif 

    int t; cin >> t;
    while( t-- ){
        int n; string s; cin >> n >>s;
        mystring mys(s);
        mystring mys2(s,A2, B2);
        int cnt = 0;
        map<pll, int> cnt_hashes;
        map<ll, int> cnt_h;
        SALTO; SALTO; LOGC(YELLOW, s, mys.hash_val);
        rep(i,0, n-1){
            LOG(s[i], s[i+1]);
            ll hash_val1 = mys.eliminar(i, i+1);
            ll hash_val2 = mys2.eliminar(i, i+1);
            pll hash_val = {hash_val1, hash_val2};
            LOG(hash_val);
            if( !cnt_hashes[hash_val]++ )
                cnt++;
            // if( !cnt_h[hash_val1]++ )
            //     cnt++;
        }

        cout << cnt << "\n";


     
        
    }
}