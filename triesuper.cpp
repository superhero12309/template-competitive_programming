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
ll gmax=0;
ll n,q;
string a[100005];
ll l[100005];
ll r[100005];
string x[100005];
ll Nnode=0;
ll f[3000005];
ll T[3000005][2];
ll tmp[3000005];
vector <ll> gg[100005];
vector <ll> opt[100005];
ll dem=0;
ll gta[100005];
void prepare()
{
    Nnode++;
    f[0]=Nnode;
    for (int i=1;i<=gmax;i++)
    {
        Nnode++;
        f[i]=Nnode;
        T[Nnode-1][0]=Nnode;
    }
}
void add(string ss,int uu)
{
    ll pos=gmax-ss.size();
    pos=f[pos];
    opt[uu].pb(pos);
    for (auto vv:ss)
    {
        int v=vv-'0';
        if (T[pos][v]==0)
        {
            T[pos][v]=++Nnode;
        }
        pos=T[pos][v];
        opt[uu].pb(pos);
    }
    gta[uu]=pos;
}
ll dema[3000005];
ll ans[100005];
void add2(string ss,int uu)
{
    ll pos=gmax-ss.size();
    pos=f[pos];
    dema[pos]=uu;
    for (auto vv:ss)
    {
        int v=vv-'0';
        assert(T[pos][v]!=0);
        pos=T[pos][v];
        dema[pos]=uu;
    }
}
void calc(int u)
{
    dem++;
    tmp[u]=dem;
    for (int i=0;i<=1;i++)
    {
        if (T[u][i]!=0)
        {
            calc(T[u][i]);
        }
    }
}
ll Ta[400005];
void update(int node,int left,int right,int u,ll val)
{
    if (left>u||right<u)
    {
        return;
    }
    if (left==right)
    {
        Ta[node]=val;
        return;
    }
    update(node*2,left,(left+right)/2,u,val);
    update(node*2+1,(left+right)/2+1,right,u,val);
    Ta[node]=max(Ta[node*2],Ta[node*2+1]);

}
ll query(int node,int left,int right,int u,int v)
{
    if (left>v||right<u)
    {
        return 0;
    }
    if (left>=u&&right<=v)
    {
        return Ta[node];
    }
    return max(query(node*2,left,(left+right)/2,u,v),query(node*2+1,(left+right)/2+1,right,u,v));
}
void optmushnpr()
{

    cin>>n>>q;
    for (int i=1;i<=n;i++)
    {
        cin>>a[i];
        ll rr=a[i].size();
        gmax=max(gmax,rr);
    }
    for (int i=1;i<=q;i++)
    {
        cin>>l[i]>>r[i]>>x[i];
        gg[l[i]].pb(i);
        ll rr=x[i].size();
        gmax=max(gmax,rr);
    }
    prepare();
    for (int i=1;i<=n;i++)
    {
        add(a[i],i);
        update(1,1,n,i,gmax-a[i].size());
    }
    calc(1);
    vector <ll> vt;
    for (int i=n;i>=1;i--)
    {
        add2(a[i],i);
        while (!vt.empty()&&tmp[gta[vt.back()]]<tmp[gta[i]])
        {
            vt.pop_back();
        }
        vt.pb(i);
        for (auto v:gg[i])
        {
            int pos;
            int left=0;int right=vt.size()-1;
            while (left<=right)
            {
                int mid=(left+right)/2;
                if (vt[mid]<=r[v])
                {
                    pos=vt[mid];
                    right=mid-1;
                }
                else left=mid+1;
            }
            if (a[pos].size()<=x[v].size())
            {
                pos=f[gmax-x[v].size()];
            }
            else
            {
                pos=opt[pos][a[pos].size()-x[v].size()];
            }
            ll pp=query(1,1,n,l[v],r[v]);
            ll kk=f[pp];
            ll id=-1;
            ll demb=0;
            for (auto vv:x[v])
            {
                demb++;
                int uu=vv-'0';
                if (demb==x[v].size())
                {
                    if (T[pos][1-uu]!=0&&dema[T[pos][1-uu]]<=r[v]&&dema[T[pos][1-uu]]!=0)
                    {
                        id=dema[T[pos][1-uu]];
                    }
                    else
                    {
                        id=dema[T[pos][uu]];
                    }
                    continue;
                }
                if (T[pos][1-uu]!=0&&(T[pos][1-uu]<=kk||(dema[T[pos][1-uu]]!=0&&dema[T[pos][1-uu]]<=r[v])))
                {
                    pos=T[pos][1-uu];
                }
                else
                {
                    pos=T[pos][uu];
                }
            }
            ans[v]=id;
            assert(id!=-1);
        }
    }
    for (int i=1;i<=q;i++)
    {
        cout<<ans[i]<<nl;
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
