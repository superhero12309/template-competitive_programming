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

#define            task     "elecar"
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
//https://vnoi.info/wiki/algo/geometry/Sweep-Line.md
const int N=2e5+5;
ll n,q;
int parent[N][20];
vector <ii> vt[N];
ll mx[N][20];
int sz[N];
struct PT
{
    int x, y, id;
    bool operator < (const PT &p) const
    {
        return x == p.x ? y < p.y : x < p.x;
    }
} p[N];
struct node
{
    int val, id;
} t[N];
struct DSU
{
    int p[N];
    void init(int n)
    {
        for (int i = 1; i <= n; i++)  p[i] = i;
    }
    int find(int u)
    {
        return p[u] == u ? u : p[u] = find(p[u]);
    }
    void merge(int u, int v)
    {
        p[find(u)] = find(v);
    }
} dsu;
struct edge
{
    int u, v, w;
    bool operator < (const edge &p) const
    {
        return w < p.w;
    }
};
vector<edge> edges;
int query(int x)
{
    int r = 2e9 + 10, id = -1;
    for (; x <= n; x += (x & -x)) if (t[x].val < r) r = t[x].val, id = t[x].id;
    return id;
}
void modify(int x, int w, int id)
{
    for (; x > 0; x -= (x & -x)) if (t[x].val > w) t[x].val = w, t[x].id = id;
}
int dist(PT &a, PT &b)
{
    return abs(a.x - b.x) + abs(a.y - b.y);
}
void add(int u, int v, int w)
{
    edges.push_back({u, v, w});
}
long long Kruskal()
{
    dsu.init(n);
    sort(edges.begin(), edges.end());
    long long ans = 0;
    for (edge e : edges)
    {
        int u = e.u, v = e.v, w = e.w;
        if (dsu.find(u) != dsu.find(v))
        {
            ans += w;
            vt[u].push_back({v, w});
            vt[v].push_back({u, w});
            dsu.merge(u, v);
        }
    }
    return ans;
}
void Manhattan()
{
    for (int i = 1; i <= n; ++i) p[i].id = i;
    for (int dir = 1; dir <= 4; ++dir)
    {
        if (dir == 2 || dir == 4)
        {
            for (int i = 1; i <= n; ++i) swap(p[i].x, p[i].y);
        }
        else if (dir == 3)
        {
            for (int i = 1; i <= n; ++i) p[i].x = -p[i].x;
        }
        sort(p + 1, p + 1 + n);
        vector<int> v;
        static int a[N];
        for (int i = 1; i <= n; ++i) a[i] = p[i].y - p[i].x, v.push_back(a[i]);
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        for (int i = 1; i <= n; ++i) a[i] = lower_bound(v.begin(), v.end(), a[i]) - v.begin() + 1;
        for (int i = 1; i <= n; ++i) t[i].val = 2e9 + 10, t[i].id = -1;
        for (int i = n; i >= 1; --i)
        {
            int pos = query(a[i]);
            if (pos != -1) add(p[i].id, p[pos].id, dist(p[i], p[pos]));
            modify(a[i], p[i].x + p[i].y, i);
        }
    }
}
void dfs(int u,int vv)
{
    for (auto v:vt[u])
    {
        if (v.fi==vv)
        {
            continue;
        }
        parent[v.fi][0]=u;
        mx[v.fi][0]=v.se;
        sz[v.fi]=sz[u]+1;
        for (int i=1; i<=18; i++)
        {
            parent[v.fi][i]=parent[parent[v.fi][i-1]][i-1];
            mx[v.fi][i]=max(mx[parent[v.fi][i-1]][i-1],mx[v.fi][i-1]);
        }
        dfs(v.fi,u);
    }
}
ll get(int u,int v)
{
    if (sz[u]>sz[v])
    {
        swap(u,v);
    }
    ll res=0;
    for (int i=18; i>=0; i--)
    {
        if (sz[v]-mask(i)>=sz[u])
        {
            res=max(res,mx[v][i]);
            v=parent[v][i];
        }
    }
    if (u==v)
    {
        return res;
    }
    for (int i=18; i>=0; i--)
    {
        if (parent[u][i]!=parent[v][i])
        {
            res=max({res,mx[u][i],mx[v][i]});
            u=parent[u][i];
            v=parent[v][i];
        }
    }
    if (u!=v)
    {
        res=max({res,mx[u][0],mx[v][0]});
    }
    return res;
}
void onepunchac168()
{
    cin>>n>>q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i].x >> p[i].y;
    }
    Manhattan();
    Kruskal();
    sz[1]=0;
    dfs(1,-1);
    while (q--)
    {
        ll ida,idb;
        cin>>ida>>idb;
        cout<<get(ida,idb)<<nl;
    }
}
// goodbye see ya
