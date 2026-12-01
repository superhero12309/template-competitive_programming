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
const ll mod1=978846151;
const ll base1=29;
const ll mod2=1e9+9;
const ll base2=31;
const int maxn=1e6+5;
//const int mod=1e9+7;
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
ll BS[1000005][2];
ll HASH[1000005][2];
ll n;
char s[1000005];
ii gethash(int l,int r)
{
    return {(HASH[r][0]-HASH[l-1][0]*BS[r-l+1][0]+mod1*mod1)%mod1,(HASH[r][1]-HASH[l-1][1]*BS[r-l+1][1]+mod2*mod2)%mod2};
}
void optmushnpr()
{
    cin>>n;
    BS[0][0]=BS[0][1]=1;
    for (int i=1;i<=n;i++)
    {
        BS[i][0]=(BS[i-1][0]*base1)%mod1;
        BS[i][1]=(BS[i-1][1]*base2)%mod2;
    }

    for (int i=1;i<=n;i++)
    {
        cin>>s[i];
        HASH[i][0]=(HASH[i-1][0]*base1+s[i]-'a'+1)%mod1;
        HASH[i][1]=(HASH[i-1][1]*base2+s[i]-'a'+1)%mod2;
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
