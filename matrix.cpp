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
struct matrix
{
    int hang,cot;
    vector <vector <ll> > a;
    matrix(int h,int c)
    {
        hang=h;
        cot=c;
        a.resize(h+1,vector <ll> (c+1,0));
    }
};
matrix nhan(matrix aa,matrix bb)
{
    matrix cc(aa.hang,bb.cot);
    for (int i=1;i<=cc.hang;i++)
        for (int j=1;j<=cc.cot;j++)
            for (int h=1;h<=aa.cot;h++)
                cc.a[i][j]=(cc.a[i][j]+aa.a[i][h]*bb.a[h][j])%mod;
    return cc;
}
matrix Powa(matrix D,ll p)
{
    matrix res(3,3);
    for (int i=1;i<=3;i++)
    {
        res.a[i][i]=1;
    }
    for (ll tmp=p;tmp>0;tmp/=2)
    {
        if (tmp%2==1)
        {
            res=nhan(res,D);
        }
        D=nhan(D,D);
    }
    return res;
}
void optmushnpr()
{
    //matrix C(3,4 ); // hang, cot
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
