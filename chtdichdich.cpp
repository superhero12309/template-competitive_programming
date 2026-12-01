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

#define            task     "wdtree"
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
vector <ii> vt[N];
ll n,C;
ll W[N];
ll sum[N];
vector <ii> st;
double giaodiem (ii aa,ii bb)
{
    double x=double(bb.se-aa.se)/ double (aa.fi-bb.fi);
    return x;
}
bool check(ii aa,ii bb, ii cc)
{
    if (giaodiem (aa,bb)>=giaodiem(bb,cc))
    {
        return false;
    }
    return true;
}
ll query (ll x)
{
    int left=0;
    int right=st.size()-1;
    while (left<=right)
    {
        int mid=(left+right)/2;
        double la,ra;
        if (mid==0)
        {
            la=-1e15-5;
        }
        else la=giaodiem(st[mid-1],st[mid]);
        if (mid==st.size()-1)
        {
            ra=1e15+5;
        }
        else ra=giaodiem (st[mid],st[mid+1]);
        if (x>=la&&x<=ra)
        {
            return st[mid].fi*x+st[mid].se;
        }
        if (x<=la)
        {
            right=mid-1;
        }
        else
        {
            left=mid+1;
        }
    }

}
ll dp[N];
void sub1()
{
    sum[1]=0;
    for (int i=2;i<=n;i++)
    {
        sum[i]=sum[i-1]+W[i];
    }
    dp[0]=0;
    for (int i=1;i<=n;i++)
    {
        ii aa;
        aa.fi=-2*sum[i];
        aa.se=dp[i-1]+sum[i]*sum[i];
        while (st.size()>=2&&check(st[st.size()-2],st.back(),aa)==false)
        {
            st.pop_back();
        }
        st.pb(aa);
        dp[i]=query(sum[i])+sum[i]*sum[i]+C;
    }
    cout<<dp[n];
}
ll in[N];
ll out[N];
ll node=0;
ll pos[N];
ll ss[N];
void dfs(int u)
{
    in[u]=++node;
    pos[in[u]]=u;
    for (auto v:vt[u])
    {
        sum[v.fi]=sum[u]+v.se;
        dfs(v.fi);
    }
    out[u]=node;
}
ll bit[N];
void update(int pos,ll val)
{
    while (pos<=n)
    {
        bit[pos]+=val;
        pos+=pos&(-pos);
    }
}
ll get(int pos)
{
    ll res=0;
    while (pos>0)
    {
        res+=bit[pos];
        pos-=pos&(-pos);
    }
    return res;
}
ll dem=0;
void dfsa(int u)
{
    dem++;
    ss[u]=0;
    for (auto v:vt[u])
    {
        dfsa(v.fi);
        ss[u]+=dp[v.fi];
    }
    ll cost=1e18+5;
    for (auto v:vt[u])
    {
        update(in[v.fi],ss[u]-dp[v.fi]);
        update(out[v.fi]+1,-ss[u]+dp[v.fi]);
    }
    update(in[u],ss[u]);
    update(in[u]+1,-ss[u]);
    for (auto v:vt[u])
    {
        for (int i=in[v.fi];i<=out[v.fi];i++)
        {
            int id=pos[i];
            cost=min(cost,get(i)+(sum[id]-sum[u])*(sum[id]-sum[u])+C);
        }
    }
    dp[u]=min(ss[u]+C,cost);
}
void sub2()
{
    sum[1]=0;
    dfs(1);
    dfsa(1);
    cout<<dp[1];
}
void onepunchac168()
{
    cin>>n>>C;
    bool check=true;
    for (int i=2;i<=n;i++)
    {
        ll aa,w;
        cin>>aa>>w;
        W[i]=w;
        if (aa!=i-1)
        {
            check=false;
        }
        vt[aa].pb({i,w});
    }
    if (check==true)
    {
        sub1();
    }
    else
    {
        sub2();
    }
}
// goodbye see ya
