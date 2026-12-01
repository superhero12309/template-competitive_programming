//------------------------------------\\
//   ------------------------------   \\
//  |  created by Dinh Manh Hung   |  \\
//  |      tht.onepunchac168       |  \\
//  |     THPT CHUYEN HA TINH      |  \\
//  |      HA TINH, VIET NAM       |  \\
//  |           Siuuu              |  \\
//   ------------------------------   \\
//------------------------------------\\

#include <bits/stdc++.h>
using namespace std;

#define            task     ""
#define       file(name)    if (fopen(name".inp", "r")) { freopen(name".inp", "r", stdin); freopen(name".out", "w", stdout); }
#define             ldb     long double
#define              pb     push_back
#define              eb     emplace_back
#define              fi     first
#define              se     second
#define           all(x)    begin(x),end(x)
#define       uniquev(v)    v.resize(unique(all(v))-v.begin())
#define       rep(i,a,b)    for (int i=a;i<=b;i++)
#define        cntbit(v)    __builtin_popcountll(v)
#define         gcd(a,b)    __gcd(a,b)
#define         lcm(a,b)    ((1LL*a*b)/__gcd(a,b))
#define          mask(x)    (1LL<<(x))
#define     readbit(x,i)    ((x>>i)&1)
#define             Yes     cout << "Yes"
#define             YES     cout << "YES"
#define              No     cout << "No"
#define              NO     cout << "NO"

typedef long long ll;
typedef pair <ll,ll> ii;
typedef pair <ll,ii> iii;
typedef pair <ii,ii> iiii;

ll dx[]= {1,-1,0,0,1,-1,1,-1};
ll dy[]= {0,0,-1,1,1,-1,-1,1};

const ldb PI = acos (-1);
//const ll mod=978846151;
//const ll base=29;
const ll mod=1e9+7;
const char nl = '\n';

inline int ReadInt()
{
    char co;
    for (co = getchar(); co < '0' || co > '9'; co = getchar());
    int xo = co - '0';
    for (co = getchar(); co >= '0' && co <= '9'; co = getchar())
        xo = (xo<<1) + (xo<<3) + co - '0';
    return xo;
}

void WriteInt(int xo)
{
    if (xo > 9)
        WriteInt(xo / 10);
    putchar(xo % 10 + '0');
}

// DEBUG
/*
void __print(int x) {cerr << x;}
void __print(long x) {cerr << x;}
void __print(long long x) {cerr << x;}
void __print(unsigned x) {cerr << x;}
void __print(unsigned long x) {cerr << x;}
void __print(unsigned long long x) {cerr << x;}
void __print(float x) {cerr << x;}
void __print(double x) {cerr << x;}
void __print(long double x) {cerr << x;}
void __print(char x) {cerr << '\'' << x << '\'';}
void __print(const char *x) {cerr << '\"' << x << '\"';}
void __print(const string &x) {cerr << '\"' << x << '\"';}
void __print(bool x) {cerr << (x ? "true" : "false");}

template<typename T, typename V>
void __print(const pair<T, V> &x) {cerr << '{'; __print(x.first); cerr << ','; __print(x.second); cerr << '}';}
template<typename T>
void __print(const T &x) {int f = 0; cerr << '{'; for (auto &i: x) cerr << (f++ ? "," : ""), __print(i); cerr << "}";}
void _print() {cerr << "]\n";}
template <typename T, typename... V>
void _print(T t, V... v) {__print(t); if (sizeof...(v)) cerr << ", "; _print(v...);}


#ifndef ONLINE_JUDGE
#define debug(x...) cerr << "[" << #x << "] = ["; _print(x)
#else
#define debug(x...)
#endif
*/

/* END OF TEMPLATE*/

// ================= Solution =================//


void onepunchac168();

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    file(task);
    int tests;
    tests=1;
    //cin>>tests;
    while (tests--)
    {
        onepunchac168();
    }
}

const int N=1e6+5;
ll n,k;
ll a[N];
vector <ll> opt;
ll dp_before[N];
ll dp_after[N];
ll res=0;
int l1, r1;
ll bit[N];
void updatea(int pos,int val)
{
    while (pos<=opt.size())
    {
        bit[pos]+=val;
        pos+=pos&(-pos);
    }
}
ll get(int pos)
{
    ll resa=0;
    while (pos>0)
    {
        resa+=bit[pos];
        pos-=pos&(-pos);
    }
    return resa;
}
void update(int u,int v)
{
    while (u<l1)
    {
        res+=get(a[l1-1]-1);
        l1--;
        updatea(a[l1],1);
    }
    while (u>l1)
    {
        res-=get(a[l1]-1);
        if (l1!=0){
            updatea(a[l1],-1);
        }
        l1++;
    }
    while (v<r1)
    {
        res-=get(opt.size())-get(a[r1]);
        if (r1!=0){
            updatea(a[r1],-1);
        }
        r1--;
    }
    while (v>r1)
    {
        res+=get(opt.size())-get(a[r1+1]);
        r1++;
        updatea(a[r1],1);
    }
}
void solve(int l,int r,int optl,int optr)
{
    if (l>r)
    {
        return;
    }
    int mid=(l+r)/2;
    ii siu = {1e15, -1};

    for (int i=optl;i<=min(mid,optr);i++) {
        update(i,mid);
        siu = min(siu, {(i ? dp_before[i - 1] : 0) + res, i});
    }

    dp_after[mid] = siu.fi;
    int opt = siu.se;
    solve(l, mid - 1, optl, opt);
    solve(mid + 1, r, opt, optr);
}
void onepunchac168()
{
    cin>>n>>k;
    for (int i=1;i<=n;i++)
    {
        cin>>a[i];
        opt.pb(a[i]);
    }
    sort (opt.begin(),opt.end());
    uniquev(opt);
    for (int i=1;i<=n;i++)
    {
        a[i]=lower_bound(opt.begin(),opt.end(),a[i])-opt.begin()+1;
    }
    dp_before[0]=0;
    for (int i=1;i<=n;i++)
    {
        dp_before[i]=1e15+5;
    }
    for (int i=1;i<=k;i++)
    {
        for (int j=0;j<=opt.size();j++)
        {
            bit[j]=0;
        }
        res=0;
        l1=0;
        r1=0;
        solve(1,n,1,n);

        for (int j=1;j<=n;j++)
        {
            dp_before[j]=dp_after[j];
        }
    }
    cout<<dp_before[n];
}
// goodbye see ya
