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
typedef pair <double,double> iii;

ll dx[]= {1,-1,0,0,1,-1,1,-1};
ll dy[]= {0,0,-1,1,1,-1,-1,1};

const ldb PI = acos (-1);
//const ll mod=978846151;
//const ll base=29;
const int maxn=1e6+5;
const int mod=1e9+7;
const double ep = 1e-9;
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
iii a[100005];
ll n;
vector <iii> st;
iii timgiao (iii u,iii v)
{
    double x= (v.se-u.se) / (u.fi-v.fi);
    double y= (v.se* u.fi - u.se* v.fi ) / (u.fi-v.fi );
    return {x,y};

}
bool check(iii u,iii v,iii t)
{
    iii aa=timgiao(u,v);
    iii bb=timgiao(v,t);
    return aa.fi < bb.fi;
}
double query (double x)
{
    int left=0;int right=st.size()-1;
    while (left<=right)
    {
        int mid=(left+right)/2;
        double aa=-1e9-5,bb=1e9+5;
        if (mid>=1)
        {
            aa=timgiao(st[mid-1],st[mid]).fi;
        }
        if (mid<st.size()-1)
        {
            bb=timgiao(st[mid],st[mid+1]).fi;
        }
        if ((x>aa&&x<bb)||abs(x-aa)<ep||abs(x-bb)<ep)
        {
            return st[mid].fi*x+st[mid].se;
        }
        if (x>bb)
        {
            left=mid+1;
        }
        else
        {
            right=mid-1;
        }
    }
}
void optmushnpr()
{
    cin>>n;
    for (int i=1;i<=n;i++)
    {
        cin>>a[i].fi>>a[i].se;
    }
    sort (a+1,a+n+1,greater <iii>());
    //vector <iii> st;
    for (int i=1;i<=n;i++)
    {
        while (st.size()>=1&&st.back().fi==a[i].fi){ st.pop_back(); }
        while (st.size()>=2&&check(st[st.size()-1],st[st.size()-2],a[i])==false)
        {
            st.pop_back();
        }
        st.push_back(a[i]);
    }
    int q;
    cin>>q;
    while (q--)
    {
        double x;
        cin>>x;
        cout<<query(x)<<nl;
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
