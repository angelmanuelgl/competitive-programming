/*  
    * Contest: Codeforces Round 486 (Div. 3)
    * URL: https://codeforces.com/contest/988ß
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
// Daclare before   
template<typename C, typename T = typename enable_if<!is_same<C, string>::value, typename C::value_type>::type>
ostream& operator<<(ostream &os, const C &v);
// Overload for std::pair
template<typename A, typename B>
ostream& operator<<(ostream &os, const pair<A, B> &p) {
    return os << '(' << p.fi << ", " << p.se << ')';
}
// Overload for Containers (excluding std::string) SFINAE
template<typename C, typename T>
ostream& operator<<(ostream &os, const C &v) {
    string sep;
    for(const T &x : v) os << sep << x, sep = " ";
    return os;
}
// Colors
constexpr const char *RST="\033[0m", *GREEN="\033[1;32m", 
*YELLOW="\033[1;33m",*CYAN="\033[1;36m",*RED="\033[1;31m";
// Logger Function
template<typename ...Args>
void logger(const char* col, string vars, Args&&... values){
    cerr << col << '[' << vars << "] =" << RST;
    ((cerr << " [" << values << ']'), ...);
    cerr << '\n';
}

// --- --- --- --- DEBUGGER SETUP --- --- --- ---    
#ifdef LOCAL
    #define DEBUG   if (true)
    #define SALTO   (cerr << '\n')  
    #define LOG(...)   logger("", #__VA_ARGS__, __VA_ARGS__)
    #define LOGC(c, ...) logger(c, #__VA_ARGS__, __VA_ARGS__)    
    #define COL(c, ...) (cerr << c << __VA_ARGS__ << RST << '\n')
#else
    #define DEBUG   if (false) 
    #define SALTO
    #define LOG(...)
    #define LOGC(...)
    #define COL(...)
#endif

// // // // // // // // // // // // // // // // // // // // //

// ver is s es substring de o
bool is_sub( string s, string o){
    // si la otra es mas chica no puedone estar contenido ahi
    if(  sz(o) < sz(s)  ) return false;
    
    // ver is es substring
    for( int ini = 0; ini + sz(s) <= sz(o); ini++){
        bool igual = true;

        rep( i, 0, sz(s) ){
            if( s[i] == o[i+ini] ) continue;
            igual = false;
            break;
        }

        if( igual ) return true;
    }
    // si nucnan coincidio enntocnes no'
    return false;
}

struct mystr{
    string s;

    // O(l^2)
    bool operator<(const mystr &o) const{
        // ver si esta esta contenidoa en la otra
        return sz(s) < sz(o.s);
    }
};

istream& operator>>(istream& is, mystr & t){
    return is >> t.s;
}
ostream& operator<<(ostream& os, const mystr & t){
    return os << t.s;
}

// for f in {a..n}; do cp template.cpp $f.cpp; done
// uso :  g++ -DLOCAL A.cpp
int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif
    

    int n; cin >> n;
    
    vector<mystr> a(n);
    rep(i,0,n) cin >> a[i];

    // O( n log n) = O( n^3 log n), n=100
    LOG(a);
    sort( all(a) );
    LOG(a);

    
    rep(i,0,n) rep(j,0,n){
        bool b = is_sub(a[i].s,a[j].s);
        LOG(a[i],a[j],b );
    }

    // O( n l^2 )
    // revisar que si se cumpla
    bool cumple = true;
    rep(i, 0, n-1){
        if( is_sub( a[i].s, a[i+1].s ) ) continue;
        cumple = false;
        break;
    }

    if( cumple ){
        cout << "YES\n";
        for( auto x: a )
            cout << x << "\n";
    }else{
        cout << "NO\n"; 
    }
}