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
int n;
ll a[200005];
ll f[200005];
ll g[200005];
ll cnt[200005];
ll powermod(ll u,ll v)
{
    if (v==0)
    {
        return 1;
    }
    ll pp=powermod(u,v/2);
    pp=(pp*pp)%mod;
    if (v%2==1)
    {
        pp=(pp*u)%mod;
    }
    return pp;
}
void mobius()
{
    f[1]=1;
    for (int i=1;i<=2e5;i++)
    {
        for (int j=i*2;j<=2e5;j+=i)
        {
            f[j]-=f[i];
        }
    }
    for (int i=1;i<=2e5;i++)
    {
        for (int j=1;j<=sqrt(i);j++)
        {
            if (i%j==0)
            {
                g[i]+=j*f[j];
                if (i/j!=j)
                {
                    g[i]+=(i/j)*f[i/j];
                }
            }
        }
        g[i]=(g[i]+mod*mod)%mod;
        g[i]=(g[i]*powermod(i,mod-2))%mod;
    }
}
void optmushnpr()
{
    cin>>n;
    ll tmp=0;
    for (int i=1;i<=n;i++)
    {
        cin>>a[i];
        tmp+=a[i];
        cnt[a[i]]++;
    }
    ll res=0;
    for (int i=1;i<=2e5;i++)
    {
        ll gg=g[i];
        ll ans=0;
        for (int j=1;j<=2e5/i;j++)
        {
            ll pp=1LL*cnt[j*i]*i*j;
            pp%=mod;
            ans=(ans+pp)%mod;
        }
        ans=(ans*ans)%mod;
        res=(res+gg*ans)%mod;
    }
    res=(res-tmp+mod*mod)%mod;
    res=res*powermod(2,mod-2);
    res%=mod;
    cout<<res;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t;
    t=1;
    mobius();
    //cin>>t;
    while (t--){optmushnpr();}
}

// goodbye see ya
