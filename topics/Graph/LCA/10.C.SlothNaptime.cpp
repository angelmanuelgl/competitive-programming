/*  
    * Contest: The Ultimate Topic List/ Graph Theory / LCA
    * URL: https://youkn0wwho.academy/topic-list/binary_lifting_and_lca
    * Problem: C. Sloth Naptime
    * URL:https://codeforces.com/gym/102694/problem/C
    * Topic: LCA | graph | Tree | Binary Lifting | Sparse Table
    * Complexity: O( Nlog N + Q log N)
    * Status: ACCEPTED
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


// // // // // // // // // // // // // // // // // // // // //
#define is_on(S,j) (S&(1<<(j)))
const int MAXN = 300005;
const int LOGN = 19;
vi T[ MAXN+1 ];  // lista de adyacencia del arbol
int depth[MAXN+1];
int P[LOGN+1][MAXN+1];


void precalc( int u, int p = 0){
    depth[u] = depth[p] + 1;
    P[0][u] = p;

    rep(k, 1, LOGN+1)
        P[k][u] = P[k-1][ P[k-1][u] ];

    for( int v : T[u] ) if( v != p )
        precalc(v,u);
}
int LCA(int a, int b){
    if( depth[b] < depth[a] ) swap(a,b);
    int diff = depth[b] - depth[a]; 
    
    repr(k,0, LOGN+1) if( is_on(diff,k) )
        b = P[k][b];
    
    if( a== b ) return a;

    repr(k, 0, LOGN+1)
        if( P[k][a] != P[k][b] ){
            a = P[k][a];
            b = P[k][b];
        }

    return P[0][a];
}
int nth_ancestor(int u, int n){
    repr(k, 0, LOGN+1) 
        if( is_on(n,k) ) u = P[k][u];
    return u;
}


// // // // // // // // // // // // // // // // // // // // //


int main(){
    #ifdef LOCAL
        ifstream cin("in.in");
    #else
        ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    #endif
    
    int n; cin >> n ; 

    int x,y;
    rep(i,2,n+1){
       cin >> x >> y;
       T[x].pb(y);
       T[y].pb(x);
    }
    
    precalc(1,0); // 1-index

    int q; cin >> q;
    int i;
    while(q--){
        // start on x // go to y // energy i
        cin >> x >> y >> i;

        if( x == y){
            cout << x << "\n";
            continue;
        }

        // the i-node in the shorthest path from x to y
        int lca =  LCA(x,y);
        int d_lca_x = depth[x] - depth[lca];
        int d_lca_y = depth[y] - depth[lca]; 
        int d = d_lca_x + d_lca_y; 

        if( i <= d_lca_x )
            cout << nth_ancestor(x, i) << "\n";

        else if( d_lca_x  < i && i <= d ){
            int disty = d-i;
            cout << nth_ancestor(y, disty) << "\n";
        }
        else
            cout << y << "\n";
    }

}