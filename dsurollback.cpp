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

#define            task     "dsur"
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

const int N=1e5+5;
ll n,q;
ll t[N],ua[N],va[N];
string ans[N];

struct pt{
    ll l,r,u,v;
};
struct solve{
    ll u,labu,v,labv;
};
map <ii,int > mp;
vector <pt> cnt;
struct DSUROLLBACK{
    ll lab[N];
    vector <solve> history;
    void makeset(int u)
    {
        lab[u]=-1;
    }
    ll findset(int u)
    {
        if (lab[u]<0)
        {
            return u;
        }
        return findset(lab[u]);
    }
    void Union(int r,int s)
    {
        int aa=findset(r);
        int bb=findset(s);
        if (aa!=bb)
        {
            history.pb({aa,lab[aa],bb,lab[bb]});
            if (lab[aa]>lab[bb])
            {
                swap(aa,bb);
            }
            lab[aa]+=lab[bb];
            lab[bb]=aa;
        }
    }
    void rollback()
    {
        solve aa=history.back();
        history.pop_back();
        lab[aa.u]=aa.labu;
        lab[aa.v]=aa.labv;
    }
} dsu;
void solve(int l,int r,vector <pt> &vt)
{
    if (l==r)
    {
        ll times=dsu.history.size();
        for (auto v:vt)
        {
            if (v.l<=l&&v.r>=r)
            {
                dsu.Union(v.u,v.v);
            }
        }
        if (t[l]==3)
        {
            if (dsu.findset(ua[l])==dsu.findset(va[l]))
            {
                ans[l]="YES";
            }
            else ans[l]="NO";
        }
        while (dsu.history.size()>times)
        {
            dsu.rollback();
        }
        return;
    }
    vector <pt> target;
    ll times=dsu.history.size();
    for (auto v:vt)
    {
        if (v.l<=l&&v.r>=r)
        {
            dsu.Union(v.u,v.v);
            //cout<<l<<" "<<r<<" "<<v.u<<" "<<v.v<<nl;
        }
        else
        {
            if (v.r>=l&&v.l<=r)
            {
                //cout<<v.u<<" "<<v.v<<nl;
                target.pb(v);
            }
        }
    }
    solve(l,(l+r)/2,target);
    solve((l+r)/2+1,r,target);
    while (dsu.history.size()>times)
    {
        dsu.rollback();
    }
}
void onepunchac168()
{
    cin>>n>>q;
    for (int i=1;i<=q;i++)
    {
        cin>>t[i]>>ua[i]>>va[i];
        if (ua[i]>va[i])
        {
            swap(ua[i],va[i]);
        }
        if (t[i]==1)
        {
            mp[{ua[i],va[i]}]=i;
        }
        else if (t[i]==2)
        {
            ll aa=mp[{ua[i],va[i]}];
            cnt.pb({aa,i-1,ua[i],va[i]});
            mp[{ua[i],va[i]}]=0;
        }
        else
        {

        }
    }
    for (auto v:mp)
    {
        if (v.se!=0)
        {
            cnt.pb({v.se,q,v.fi.fi,v.fi.se});
        }
    }
    for (int i=1;i<=n;i++)
    {
        dsu.makeset(i);
    }
    solve(1,q,cnt);
    for (int i=1;i<=q;i++)
    {
        if (t[i]==3)
        {
            cout<<ans[i]<<nl;
        }
    }
}
// goodbye see ya
