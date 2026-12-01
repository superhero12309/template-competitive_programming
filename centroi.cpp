// created by Dinh Manh Hung
// onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM
// Master go go

#include <bits/stdc++.h>
using namespace std;

#define task ""
#define ldb long double
#define pb push_back
#define fi first
#define se second
#define pc pop_back()
#define all(x) begin(x),end(x)
#define uniquev(v) v.resize(unique(all(v))-v.begin())
#define FOR(i,a,b) for (int i=a;i<=b;i++)
#define cntbit(v) __builtin_popcountll(v)
#define gcd(a,b) __gcd(a,b)
#define lcm(a,b) ((1LL*a*b)/__gcd(a,b))
#define mask(x) (1LL<<(x))
#define readbit(x,i) ((x>>i)&1)
#define ins insert

typedef long long ll;
typedef pair <ll,ll> ii;
typedef pair <ll,ii> iii;
typedef pair <ii,ii> iiii;

ll dx[]= {1,-1,0,0,1,-1,1,-1};
ll dy[]= {0,0,-1,1,1,-1,-1,1};

const ldb PI = acos (-1);
const int maxn=1e6+5;
const int mod=1e9+7;
const char nl = '\n';
inline int ReadInt()
{
    char co;
    for (co = getchar(); co < '0' || co > '9'; co = getchar());
    int xo = co - '0';
    for (co = getchar(); co >= '0' && co <= '9'; co = getchar())
        xo = xo * 10 + co - '0';
    return xo;
}

void WriteInt(int xo)
{
    if (xo > 9)
        WriteInt(xo / 10);
    putchar(xo % 10 + '0');
}
/* END OF TEMPLATE*/

// ================= Solution =================//

ll n,m;
vector <ll> vt[100005];
bool cen[100005];
ll chi[100005];
ll sum=0;
void init(int u,int vv)
{
    chi[u]=1;
    for (auto v:vt[u])
    {
        if (v==vv||cen[v]==1)
        {
            continue;
        }
        init(v,u);
        chi[u]+=chi[v];
    }
}
void findcentroid(int u,int vv,int &c)
{
    bool ok=true;
    for (auto v:vt[u])
    {
        if (v==vv||cen[v]==1)
        {
            continue;
        }
        findcentroid(v,u,c);
        if (chi[v]>sum/2)
        {
            ok=false;
        }
    }
    if (sum-chi[u]>sum/2)
    {
        ok=false;
    }
    if (ok==true)
    {
        c=u;
    }
}
void centroid(int u)
{
    init(u,-1);
    sum=chi[u];
    int c;
    findcentroid(u,-1,c);
    // do something
    cen[c]=1;
    //cout<<u<<" "<<c<<'\n';//return 0;

    for (auto v:vt[c])
    {
        if (cen[v]==0)
        {
            centroid(v);
        }
    }
}
void optmushnpr()
{
    cin>>n;
    for (int i=1;i<=n-1;i++)
    {
        ll u,v;
        cin>>u>>v;
        vt[u].pb(v);
        vt[v].pb(u);
    }
    centroid(1);
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    if (fopen(task".inp","r")){
    freopen(task".inp","r",stdin);
    freopen(task".out","w",stdout);}
    int t;
    t=1;
    //cin>>t;
    while (t--){optmushnpr();}
}

// goodbye see ya
