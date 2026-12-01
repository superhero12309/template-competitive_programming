// created by Dinh Manh Hung
// tht.onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM

#include <bits/stdc++.h>
using namespace std;

#define task "wireless"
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
typedef pair <int,ll> ii;
typedef pair <ll,ii> iii;
typedef pair <ii,ii> iiii;

ll dx[]= {1,-1,0,0,1,-1,1,-1};
ll dy[]= {0,0,-1,1,1,-1,-1,1};

const ldb PI = acos (-1);
//const ll mod=978846151;
//const ll base=29;
const int maxn=1e6+5;
const ll mod=1e9+7;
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

const int N=5e5+5;
int n,q;
vector <ii> vt[N];
vector <ii> tmp[N];
ll s[N];
int parent[N][21];
int sz[N];
int node=0;
int in[N],out[N];
void dfs(int u,int vv)
{
    in[u]=++node;
    for (auto v:vt[u])
    {
        if (v.fi==vv)
        {
            continue;
        }
        parent[v.fi][0]=u;
        for (int i=1;i<=20;i++)
        {
            parent[v.fi][i]=parent[parent[v.fi][i-1]][i-1];
        }
        sz[v.fi]=sz[u]+1;
        s[v.fi]=s[u]+v.se;
        dfs(v.fi,u);
    }
    out[u]=node;
}
int lca(int u,int v)
{
    if (sz[u]>sz[v])
    {
        swap(u,v);
    }
    for (int i=20;i>=0;i--)
    {
        if (sz[v]-mask(i)>=sz[u])
        {
            v=parent[v][i];
        }
    }
    if (u==v)
    {
        return u;
    }
    for (int i=20;i>=0;i--)
    {
        if (parent[u][i]!=parent[v][i])
        {
            u=parent[u][i];
            v=parent[v][i];
        }
    }
    return parent[u][0];
}
bool cmp(int u,int v)
{
    return in[u]<in[v];
}
ll dp[N];
ll sl[N];
bool fee[N];
ll kq;
void dfsa(int u)
{
    dp[u]=0;
    if (fee[u]==1)
    {
        sl[u]=1;
    }
    else sl[u]=0;
    for (auto v:tmp[u])
    {
        dfsa(v.fi);
        sl[u]+=sl[v.fi];
        dp[u]+=dp[v.fi]+v.se*sl[v.fi];
    }
}
ll cnt[N];
ll sla[N];
void dfsb(int u)
{
    kq=min(kq,cnt[u]+dp[u]);
    for (auto v:tmp[u])
    {
        sla[v.fi]=sla[u]+sl[u]-sl[v.fi];
        cnt[v.fi]=cnt[u]+dp[u]-dp[v.fi]-v.se*sl[v.fi]+sla[v.fi]*v.se;
        dfsb(v.fi);
    }
}
void optmushnpr()
{
    cin>>n>>q;
    for (int i=1;i<n;i++)
    {
        int u,v;
        ll w;
        cin>>u>>v>>w;
        vt[u].pb({v,w});
        vt[v].pb({u,w});
    }
    for (int i=1;i<=n;i++)
    {
        fee[i]=0;
    }
    dfs(1,-1);
    stack <int > st;
    while (q--)
    {
        int k;
        cin>>k;
        vector <int > opt;
        vector <int > check;
        for (int i=1;i<=k;i++)
        {
            int aa;
            cin>>aa;
            fee[aa]=1;
            opt.pb(aa);
            check.pb(aa);
        }
        sort (opt.begin(),opt.end(),cmp);
        for (int i=1;i<opt.size();i++)
        {
            check.pb(lca(opt[i-1],opt[i]));
        }
        sort (check.begin(),check.end());
        uniquev(check);
        sort (check.begin(),check.end(),cmp);
        while (!st.empty())
        {
            st.pop();
        }
        for (auto v:check)
        {
            while (!st.empty()&&out[st.top()]<in[v])
            {
                st.pop();
            }
            if (!st.empty())
            {
                tmp[st.top()].pb({v,s[v]-s[st.top()]});
            }
            st.push(v);
        }
        kq=1e18+5;
        cnt[check[0]]=0;
        sla[check[0]]=0;
        dfsa(check[0]);
        dfsb(check[0]);
        for (auto v:check)
        {
            fee[v]=0;
            tmp[v].clear();
        }
        cout<<kq<<nl;
    }
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    if (fopen(task".inp","r"))
    {
        freopen(task".inp","r",stdin);
        freopen(task".out","w",stdout);
    }
    int tests;
    tests=1;
    //cin>>tests;
    while (tests--)
    {
        optmushnpr();
    }
}

// goodbye see ya
