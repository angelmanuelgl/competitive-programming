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

struct contador{
    int idx=-1, pos=-1;
};
int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif

    int k,ni; cin >> k;
    
    map<int, contador> cntGlobal;


    vi found(4,-1);

    vi arr; int total;
    rep(i, 0, k){
        cin >> ni;
        arr.resize(ni);
        total = 0;

        rep( j, 0, ni){
            cin >> arr[j];
            total += arr[j];
        }

        if( found[0] != -1) continue;
        
        map<int, int> cntLocal;
        rep(j, 0, ni){
            LOG(total, arr[j]);
            int suma = total-arr[j] ;
            LOG(i,j, suma);
            int c = cntLocal[ suma] ++;
            // solo la primera vez que aparece localmente
            if( !c ){
                // ver si la suma ya existe en global
                if( cntGlobal.find(suma) != cntGlobal.end() ){
                    found[0] = cntGlobal[suma].idx;
                    found[1] = cntGlobal[suma].pos;
                    found[2] = i+1;
                    found[3] = j+1;
                }
                // si es la priemra vez que apaece en gooabal
                else{
                    cntGlobal[suma] = {i+1,j+1};
                }
            }
        }

    }

    if( found[0] == -1) cout << "NO\n";
    else{
        cout << "YES\n";
        cout << found[0] << " " << found[1] << "\n";
        cout << found[2] << " " << found[3] << "\n";
    }

    
}