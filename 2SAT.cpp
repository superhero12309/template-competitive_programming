// created by Dinh Manh Hung
// onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM
// Master go go

#include <bits/stdc++.h>
using namespace std;

#pragma GCC optimize("O3,unroll-loops,no-stack-protector")
#pragma GCC target("sse4,avx2,fma")
#define task "aa"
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
int n,m;
vector <ll> vt[2*8005];
void add(int u,int idu ,int v,int idv)
{
    vt[(2*u+idu)^1].pb(2*v+idv);
    vt[(2*v+idv)^1].pb(2*u+idu);
}
int low[2*8005],num[2*8005];
int color[2*8005];
int times=0;
stack <ll> st;
bool check=true;
void setcolor(int u,int colora)
{
    if (color[u]!=-1&&color[u]!=colora)
    {
        check=false;
    }
    if (color[u^1]!=-1&&color[u^1]==colora)
    {
        check=false;
    }
    color[u]=colora;
    color[u^1]=colora^1;
}
void dfs(int u)
{
    st.push(u);
    low[u]=num[u]=++times;
    for (auto v:vt[u])
    {
        if (num[v]!=0)
        {
            low[u]=min(low[u],num[v]);

        }
        else
        {
            dfs(v);
            low[u]=min(low[u],low[v]);
        }
        if (color[v]==0)
        {
            setcolor(u,0);
        }

    }
    if (num[u]==low[u])
    {
        if (color[u]==-1)
        {
            setcolor(u,1);
        }
        low[u]=num[u]=1e9+5;
        int r=0;
        while (r!=u)
        {
            int v=st.top();
            low[v]=num[v]=1e9+5;
            st.pop();
            setcolor(v,color[u]);
            r=v;
        }
    }

}
void optmushnpr()
{
    cin>>n>>m;
    memset(color,-1,sizeof color );
    for (int i=1;i<=n;i++)
    {
        int u,v;
        cin>>u>>v;
        add(abs(u),u > 0 ? 0 : 1 ,abs(v), v > 0 ? 0 : 1);
    }
    for (int i=2;i<=2*m+1;i++)
    {
        if (num[i]==0)
        {
            dfs(i);
        }
    }
    if (check==false)
    {
        cout<<"NO"<<nl;
        return;
    }
    cout<<"YES"<<nl;
    vector <ll> res;
    for (int i=2;i<=2*m;i+=2)
    {
        if (color[i]==1)
        {
            res.pb(i/2);
        }
    }
    cout<<res.size()<<nl;
    for (auto v:res)
    {
        cout<<v<<' ';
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
