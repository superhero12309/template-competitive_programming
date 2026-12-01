// created by Dinh Manh Hung
// onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM
// Master go go

#include <bits/stdc++.h>
using namespace std;

//#pragma GCC optimize("O3,unroll-loops,no-stack-protector")
//#pragma GCC target("sse4,avx2,fma")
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
//const ll mod=978846151;
//const ll base=29;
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
const int N=1e6+5;
int n,m;
int Low[N], Num[N], times=0;
stack <int > st;
vector <int> vt[N];
vector <int > rr[N];
int cnt=0;
int id[N];
vector <int > adj[N];
map <ii,bool> mp;
void dfs(int u,int p)
{
    Low[u]=Num[u]=++times;
    st.push(u);
    for (auto v:vt[u])
    {
        if (v==p){continue;}
        if (Num[v]!=0)
        {
            Low[u]=min(Low[u],Num[v]);
        }
        else
        {
            dfs(v,u);
            Low[u]=min(Low[u],Low[v]);
        }
    }
    if (Low[u]==Num[u])
    {
        int v=-1;
        cnt++;
        while (v!=u)
        {
            v=st.top();
            st.pop();
            rr[cnt].pb(v);
            id[v]=cnt;
        }
    }
}
void optmushnpr()
{
    cin>>n>>m;
    for (int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        vt[u].pb(v);
        vt[v].pb(u);
    }
    for (int i=1;i<=n;i++)
    {
        if (Num[i]==0)
        {
            dfs(i,i);
        }
    }
    for (int i=1;i<=n;i++)
    {
        for (auto v:vt[i])
        {
            if (id[i]==id[v]){continue;}
            if (mp[{id[i],id[v]}]==1){continue;}
            mp[{id[i],id[v]}]=1;
            adj[id[i]].pb(id[v]);
        }
    }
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
