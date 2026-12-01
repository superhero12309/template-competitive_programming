// created by Dinh Manh Hung
// onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM
// Master go go

#include <bits/stdc++.h>
using namespace std;

#pragma GCC optimize("O3,unroll-loops,no-stack-protector")
#pragma GCC target("sse4,avx2,fma")
#define task ""
#define ldb long double
#define pb emplace_back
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

typedef int ll;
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
vector <ll> node[500005];
vector <ll> BIT[500005];
int bita[500005],bitb[500005];
ll n;
ll a[500005];
ll x[500005];
bool fee[500005];
ll id[500005];
void fakeUpdate(int x, int y) {
    for (; x <= n; x += x & -x)
        node[x].pb(y);
}
void fakeGet(int x, int y) {
    for (; x > 0; x -= x & -x)
        node[x].pb(y);
}
void update2D(int x, int yy, int val) {
    for (; x <= n; x += x & -x)
        for (int y = lower_bound(node[x].begin(), node[x].end(), yy) - node[x].begin() + 1; y <= node[x].size(); y += y & -y)
            BIT[x][y - 1] += val;
}
int get2D(int x, int yy) {
    int res = 0;
    for (; x > 0; x -= x & -x)
        for (int y = lower_bound(node[x].begin(), node[x].end(), yy) - node[x].begin() + 1; y > 0; y -= y & -y)
            res += BIT[x][y - 1];
    return res;
}
int getSuma(int p) {
    int idx = p, ans = 0;
    while (idx > 0) {
        ans += bita[idx];
        idx -= (idx & (-idx));
    }
    return ans;
}
void updatea(int u, int v) {
    int idx = u;
    while (idx <= n) {
        bita[idx] += v;
        idx += (idx & (-idx));
    }
}
int getSumb(int p) {
    int idx = p, ans = 0;
    while (idx > 0) {
        ans += bitb[idx];
        idx -= (idx & (-idx));
    }
    return ans;
}
void updateb(int u, int v) {
    int idx = u;
    while (idx <= n) {
        bitb[idx] += v;
        idx += (idx & (-idx));
    }
}
void optmushnpr()
{
    cin>>n;
    for (int i=1;i<=n;i++)
    {
        cin>>a[i];
        id[a[i]]=i;
        fakeUpdate(n-a[i]+1,i);
        fakeGet(n-a[i]+1,i);
    }
    for (int i=1;i<=n;i++)
    {
        uniquev(node[i]);
        BIT[i].resize(node[i].size(),0);
    }
    for (int i=1;i<=n-2;i++)
    {
        cin>>x[i];
        fee[x[i]]=1;
    }
    long long kq=0;
    vector <long long > tmp;
    for (int i=1;i<=n;i++)
    {
        if (fee[a[i]]==0)
        {
            int rr=get2D(n-a[i]+1,i);
            update2D(n-a[i]+1,i,1);
            kq+=rr+getSumb(a[i])-(getSuma(i)-rr);
            updateb(a[i],1);
            updatea(i,1);
        }
    }
    tmp.pb(kq);
    for (int i=n-2;i>=1;i--)
    {
        int u=x[i];
        int rr=get2D(n-u+1,id[u]);
        update2D(n-u+1,id[u],1);
        kq+=rr+getSumb(u)-(getSuma(id[u])-rr);
        updateb(u,1);
        updatea(id[u],1);
        tmp.pb(kq);
    }
    while (!tmp.empty())
    {
        cout<<tmp.back()<<' ';
        tmp.pop_back();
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
