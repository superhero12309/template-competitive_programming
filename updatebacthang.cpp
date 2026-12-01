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
const int N=2e5+5;
ll n,q;
ll a[N];
ll T[8*N];
ll lazy[8*N];
void lazyupdate(int node,int l,int r)
{
    lazy[node*2]+=lazy[node];
    lazy[node*2+1]+=lazy[node];
    T[node]+=lazy[node]*(r-l+1);
    lazy[node]=0;
}
void update(int node,int l,int r,int u,int v,ll val)
{
    lazyupdate(node,l,r);
    if (l>v||r<u)
    {
        return;
    }
    if (l>=u&&r<=v)
    {
        lazy[node]+=val;
        lazyupdate(node,l,r);
        return;
    }
    update(node*2,l,(l+r)/2,u,v,val);
    update(node*2+1,(l+r)/2+1,r,u,v,val);
    T[node]=T[node*2]+T[node*2+1];
}
ll query(int node,int l,int r,int u,int v)
{
    lazyupdate(node,l,r);
    if (l>v||r<u)
    {
        return 0;
    }
    if (l>=u&&r<=v)
    {
        return T[node];
    }
    ll aa=query(node*2,l,(l+r)/2,u,v);
    ll bb=query(node*2+1,(l+r)/2+1,r,u,v);
    T[node]=T[node*2]+T[node*2+1];
    return aa+bb;
}
ll Ta[8*N];
ll lazya[8*N];
void lazyupdatea(int node,ll l,ll r)
{
    lazya[node*2]+=lazya[node];
    lazya[node*2+1]+=lazya[node];
    Ta[node]+=lazya[node]*((r-l+1)*(r+l)/2);
    lazya[node]=0;
}
void updatea(int node,int l,int r,int u,int v,ll val)
{
    lazyupdatea(node,l,r);
    if (l>v||r<u)
    {
        return;
    }
    if (l>=u&&r<=v)
    {
        lazya[node]+=val;
        lazyupdatea(node,l,r);
        return;
    }
    updatea(node*2,l,(l+r)/2,u,v,val);
    updatea(node*2+1,(l+r)/2+1,r,u,v,val);
    Ta[node]=Ta[node*2]+Ta[node*2+1];
}
ll querya(int node,int l,int r,int u,int v)
{
    lazyupdatea(node,l,r);
    if (l>v||r<u)
    {
        return 0;
    }
    if (l>=u&&r<=v)
    {
        return Ta[node];
    }
    ll aa=querya(node*2,l,(l+r)/2,u,v);
    ll bb=querya(node*2+1,(l+r)/2+1,r,u,v);
    Ta[node]=Ta[node*2]+Ta[node*2+1];
    return aa+bb;
}
void optmushnpr()
{
    cin>>n>>q;
    for (int i=1;i<=n;i++)
    {
        cin>>a[i];
        update(1,1,n,i,i,a[i]);
    }
    while (q--)
    {
        ll aa;
        cin>>aa;
        ll left,right;
        cin>>left>>right;
        if (aa==1)
        {
            update(1,1,n,left,right,-left+1);
            updatea(1,1,n,left,right,1);
        }
        else
        {
            cout<<query(1,1,n,left,right)+querya(1,1,n,left,right)<<nl;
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
