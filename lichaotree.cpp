// created by Dinh Manh Hung
// onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM
// Master go go

#include <bits/stdc++.h>
using namespace std;

#pragma GCC optimize("O3,unroll-loops,no-stack-protector")
#pragma GCC target("sse4,avx2,fma")
#define task "lichaotree"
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
ll n;
ll get(ii u,ll x)
{
    return u.fi*x+u.se;
}
ii T[800005];
void update(int node,int l,int r,int u,int v,ii val)
{
    if (l>v||r<u)
    {
        return;
    }
    if (l>=u&&r<=v)
    {
        if (get(T[node],l)<=get(val,l)&&get(T[node],r)<=get(val,r))
        {
            return;
        }
        if (get(T[node],l)>=get(val,l)&&get(T[node],r)>=get(val,r))
        {
            T[node]=val;
            return;
        }
        int mid=(l+r)/2;
        if (get(T[node],l)<=get(val,l)&&get(T[node],mid)<=get(val,mid))
        {
            update(node*2+1,mid+1,r,u,v,val);
            return;
        }
        if (get(T[node],l)>=get(val,l)&&get(T[node],mid)>=get(val,mid))
        {
            update(node*2+1,mid+1,r,u,v,T[node]);
            T[node]=val;
            return;
        }
        if (get(T[node],r)<=get(val,r)&&get(T[node],mid+1)<=get(val,mid+1))
        {
            update(node*2,l,mid,u,v,val);
            return;
        }
        if (get(T[node],r)>=get(val,r)&&get(T[node],mid+1)>=get(val,mid+1))
        {
            update(node*2,l,mid,u,v,T[node]);
            T[node]=val;
            return;
        }
        return;

    }
    update(node*2,l,(l+r)/2,u,v,val);
    update(node*2+1,(l+r)/2+1,r,u,v,val);

}
ll query (int node,int l,int r,int x)
{
    if (l>x||r<x)
    {
        return 1e18;
    }
    ll aa=get(T[node],x);
    if (l==r)
    {
        return aa;
    }
    int mid=(l+r)/2;
    if (x<=mid)
    {
        return min(query(node*2,l,mid,x),aa);
    }
    else return min(aa,query (node*2+1,mid+1,r,x));
}
void optmushnpr()
{
    cin>>n;
    for (int i=0;i<=4*10;i++)
    {
        T[i]={0,1e9+5};
    }
    for (int i=1;i<=n;i++)
    {
        ll l,r,a,b;
        cin>>l>>r>>a>>b;
        update(1,1,10,l,r,{a,b});
    }
    for (int i=1;i<=n;i++)
    {
        ll x;
        cin>>x;
        cout<<query(1,1,10,x)<<nl;
    }
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    if (fopen(task".inp","r")){
    freopen(task".inp","r",stdin);
    freopen(task".out","w",stdout);
    }
    int t;
    t=1;
    //cin>>t;
    while (t--){optmushnpr();}
}

// goodbye see ya
