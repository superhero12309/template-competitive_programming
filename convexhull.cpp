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
typedef pair <double,double> ii;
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


const int N = 30000;

struct Point {
    double x, y;
    bool operator<(const Point &v) const { return x == v.x ? y < v.y : x < v.x; }
    double cross(const Point &p, const Point &q) const { return (p.x - x) * (q.y - y) - (p.y - y) * (q.x - x); }
} p[N], poly[N];

double w[30005];
double a[30005];
double b[30005];
ll n;
double M;
double x[30005];
double y[30005];
void optmushnpr()
{
    cin>>n>>M;
    for (int i=1;i<=n;i++)
    {
        cin>>w[i]>>a[i]>>b[i];
    }
    for (int i=0;i<n;i++)
    {
        x[i]=a[i+1]*M/w[i+1];
        y[i]=b[i+1]*M/w[i+1];
        p[i]={x[i],y[i]};
    }
    sort(p, p + n);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        while (k >= 2 && poly[k - 2].cross(poly[k - 1], p[i]) <= 0) --k;
        poly[k++] = p[i];
    }
    for (int i = n - 2, t = k + 1; i >= 0; --i) {
        while (k >= t && poly[k - 2].cross(poly[k - 1], p[i]) <= 0) --k;
        poly[k++] = p[i];
    }
    double gmax=0;
    for (int i=2;i<=k;i++)
    {
        ii aa,bb;
        aa.fi=poly[i].x;
        aa.se=poly[i].y;
        bb.fi=poly[i-1].x;
        bb.se=poly[i-1].y;
        double opta=(aa.se-bb.se)/(aa.fi-bb.fi);
        double optb=aa.se-aa.fi*opta;
        double left,right;
        left=aa.fi;
        right=bb.fi;
        if (left>right)
        {
            swap(left,right);
        }
        int N_ITER = 100;

        for (int i = 0; i < N_ITER; i++) {
            double x1 = left + (right - left) / 3.0;
            double x2 = right - (right - left) / 3.0;
            double a1=x1*(opta*x1+optb);
            double a2=x2*(opta*x2+optb);
            if (a1 > a2) right = x2;
            else left = x1;
        }
        double pp=left*(opta*left+optb);
        gmax=max(gmax,pp);
    }
    cout<<fixed<<setprecision(2)<<gmax;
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
