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
ll f[1000005];
void mobius()
{
    f[1]=1;
    for (int i=1;i<=1e5;i++)
    {
        for (int j=i*2;j<=1e5;j+=i)
        {
            f[j]=(f[j]-f[i]+mod)%mod;
        }
    }
    for (ll i=1;i<=1e5;i++)
    {
        ll aa=i*i;
        aa%=mod;
        f[i]=(f[i]*aa)%mod;
        f[i]=(f[i-1]+f[i])%mod;
    }
}
int calc(int n,int m,ll k)
{
    if (n<=0||m<=0)
    {
        return 0;
    }
    ll res=0;
    int aa=n/k;
    int bb=m/k;
    if (aa<=0||bb<=0)
    {
        return 0;
    }
    for (int j=1;j<=min(aa,bb);)
    {
        int h=min(aa/(aa/j),bb/(bb/j));
        ll a1=n/(k*h);
        ll b1=m/(k*h);
        ll cc=((1+a1)*a1)/2;
        cc%=mod;
        ll dd=((1+b1)*b1)/2;
        dd%=mod;
        cc=(cc*dd)%mod;
        ll ee=f[h]-f[j-1];
        if (ee<0)
        {
            ee+=mod;
        }
        res=(res+cc*ee)%mod;
        j=h+1;
    }
    return res;
}
ll a,b,c,d,kk;
void optmushnpr()
{
    cin>>a>>b>>c>>d>>kk;
    if (kk<=0)
    {
        cout<<0<<nl;return;
    }
    ll sum=(calc(b,d,kk)-calc(b,c-1,kk)+mod)%mod;
    ll suma=(calc(a-1,c-1,kk)-calc(a-1,d,kk)+mod)%mod;
    ll opt=(sum+suma)%mod;
    opt=(opt*kk)%mod;
    opt=(opt*kk)%mod;
    cout<<opt<<nl;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    tt=1;
    mobius();
    cin>>tt;
    while (tt--){optmushnpr();}
}

// goodbye see ya
