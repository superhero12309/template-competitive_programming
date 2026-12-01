//------------------------------------\\
//   ------------------------------   \\
//  |  created by Dinh Manh Hung   |  \\
//  |      tht.onepunchac168       |  \\
//  |     THPT CHUYEN HA TINH      |  \\
//  |      HA TINH, VIET NAM       |  \\
//  |           Siuuu              |  \\
//   ------------------------------   \\
//------------------------------------\\

#include <bits/stdc++.h>
using namespace std;

#define            task     "hgraph"
#define       file(name)    if (fopen(name".inp", "r")) { freopen(name".inp", "r", stdin); freopen(name".out", "w", stdout); }
#define             ldb     long double
#define              pb     push_back
#define              eb     emplace_back
#define              fi     first
#define              se     second
#define           all(x)    begin(x),end(x)
#define       uniquev(v)    v.resize(unique(all(v))-v.begin())
#define       rep(i,a,b)    for (int i=a;i<=b;i++)
#define        cntbit(v)    __builtin_popcountll(v)
#define         gcd(a,b)    __gcd(a,b)
#define         lcm(a,b)    ((1LL*a*b)/__gcd(a,b))
#define          mask(x)    (1LL<<(x))
#define     readbit(x,i)    ((x>>i)&1)
#define             Yes     cout << "Yes"
#define             YES     cout << "YES"
#define              No     cout << "No"
#define              NO     cout << "NO"

typedef long long ll;
typedef pair <ll,ll> ii;
typedef pair <ll,ii> iii;
typedef pair <ii,ii> iiii;

ll dx[]= {1,-1,0,0,1,-1,1,-1};
ll dy[]= {0,0,-1,1,1,-1,-1,1};

const ldb PI = acos (-1);
//const ll mod=978846151;
//const ll base=29;
const ll mod=1e9+7;
const char nl = '\n';

inline int ReadInt()
{
    char co;
    for (co = getchar(); co < '0' || co > '9'; co = getchar());
    int xo = co - '0';
    for (co = getchar(); co >= '0' && co <= '9'; co = getchar())
        xo = (xo<<1) + (xo<<3) + co - '0';
    return xo;
}

void WriteInt(int xo)
{
    if (xo > 9)
        WriteInt(xo / 10);
    putchar(xo % 10 + '0');
}

// DEBUG
/*
void __print(int x) {cerr << x;}
void __print(long x) {cerr << x;}
void __print(long long x) {cerr << x;}
void __print(unsigned x) {cerr << x;}
void __print(unsigned long x) {cerr << x;}
void __print(unsigned long long x) {cerr << x;}
void __print(float x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(long double x) {cerr << x;}
void __print(char x) {cerr << '\'' << x << '\'';}
void __print(const char *x) {cerr << '\"' << x << '\"';}
void __print(const string &x) {cerr << '\"' << x << '\"';}
void __print(bool x) {cerr << (x ? "true" : "false");}

template<typename T, typename V>
void __print(const pair<T, V> &x) {cerr << '{'; __print(x.first); cerr << ','; __print(x.second); cerr << '}';}
template<typename T>
void __print(const T &x) {int f = 0; cerr << '{'; for (auto &i: x) cerr << (f++ ? "," : ""), __print(i); cerr << "}";}
void _print() {cerr << "]\n";}
template <typename T, typename... V>
void _print(T t, V... v) {__print(t); if (sizeof...(v)) cerr << ", "; _print(v...);}


#ifndef ONLINE_JUDGE
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
#else
#define debug(x...)
#endif
*/

/* END OF TEMPLATE*/

// ================= Solution =================//


void onepunchac168();

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    file(task);
    int tests;
    tests=1;
    //cin>>tests;
    while (tests--)
    {
        onepunchac168();
    }
}

const int N=1e5+5;
const int BLOCK=650;

int n,m;
vector <int> vt[N];
bool check[BLOCK][N];
int pos[N];
int node=0;
int ua[N*4],va[N*4];
int dem[N];
ll C2(ll u)
{
    ll aa=u;
    ll bb=u-1;
    if (aa%2==0)
    {
        aa/=2;
    }
    else bb/=2;
    return (aa*bb)%mod;
}
void onepunchac168()
{
    cin>>n>>m;
    for (int i=1;i<=m;i++)
    {
        cin>>ua[i]>>va[i];
        vt[ua[i]].pb(va[i]);
        vt[va[i]].pb(ua[i]);
    }
    for (int i=1;i<=n;i++)
    {
        if (vt[i].size()>=BLOCK)
        {
            node++;
            pos[i]=node;
            for (auto v:vt[i])
            {
                check[node][v]=1;
            }
        }
    }
    ll res=0;
    for (int i=1;i<=m;i++)
    {
        int aa=ua[i];
        int bb=va[i];
        if (int(vt[aa].size())<int(vt[bb].size()))
        {
            swap(aa,bb);
        }
        int pg=0,pa=vt[aa].size()-1,pb=vt[bb].size()-1;
        if (int(vt[aa].size())>=BLOCK)
        {
            for (auto v:vt[bb])
            {
                if (check[pos[aa]][v]==1)
                {
                    pg++;
                }
            }
        }
        else
        {
            for (auto v:vt[aa])
            {
                dem[v]=i;
            }
            for (auto v:vt[bb])
            {
                if (dem[v]==i)
                {
                    pg++;
                }
            }
        }
        pa-=pg;
        pb-=pg;
        {
            ll aa=C2(pa);
            ll bb=C2(pg+pb);
            res=(res+aa*bb)%mod;
        }
        if (pg>=1)
        {
            ll aa=(pa*pg)%mod;
            ll bb=C2(pg+pb-1);
            res=(res+aa*bb)%mod;
        }
        if (pg>=2)
        {
            ll aa=C2(pg);
            ll bb=C2(pg+pb-2);
            res=(res+aa*bb)%mod;
        }
    }
    cout<<res;

}
// goodbye see ya
