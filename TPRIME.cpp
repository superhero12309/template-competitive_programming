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
bool check[100005];
ll f[100005];
void sieve()
{
    check[0]=1;
    check[1]=1;
    for (int i=2;i*i<=1e5;i++)
    {
        if (check[i]==0){
            for (int j=i*i;j<=1e5;j+=i)
            {
                check[j]=1;
            }
        }
    }
    for (int i=1;i<=1e5;i++)
    {
        if (check[i]==0)
        {
            f[i]=1;
        }
        else {f[i]=0;}
    }
}
void mobius()
{
    f[1]=0;
    for (int i=1;i<=1e5;i++)
    {
        for (int j=i*2;j<=1e5;j+=i)
        {
            f[j]-=f[i];
        }
    }
    for (int i=1;i<=1e5;i++)
    {
        f[i]+=f[i-1];
    }
}
void optmushnpr()
{
    cin>>n>>m;
    ll res=0;
    for (int j=1;j<=min(n,m);)
    {
        ll h=min(n/(n/j),m/(m/j));
        res+=1LL*(n/j)*(m/j)*(f[h]-f[j-1]);
        j=h+1;
    }
    cout<<res<<nl;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t;
    t=1;
    sieve();
    mobius();
    cin>>t;
    while (t--){optmushnpr();}
}

// goodbye see ya
