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
string s;
ll f[2000005];
void optmushnpr()
{
    deque <char > dq;
    cin>>s;
    for (auto v:s)
    {
        dq.pb(v);
    }
    string sa,sb;
    while (dq.size()>=2)
    {
        if (dq.front()==dq.back())
        {
            sa.pb(dq.front());
            sb.pb(dq.front());
            dq.pop_front();
            dq.pop_back();
        }
        else break;
    }
    s="";
    s.pb('@');
    while (!dq.empty())
    {
        char aa=dq.front();
        s.pb('#');
        s.pb(aa);
        dq.pop_front();
    }
    s.pb('#');
    s.pb('*');
    ll l=0,r=0;
    ll gmax=0,id=0;
    for (int i=1;i<s.size()-1;i++)
    {
        if (i<=r)
        {
            f[i]=min(f[l+r-i],r-i+1);
        }
        else f[i]=1;
        while (s[i+f[i]]==s[i-f[i]])
        {
            f[i]++;
        }
        if (i+f[i]-1>r)
        {
            r=i+f[i]-1;
            l=i-f[i]+1;
        }
        if (f[i]==i||i+f[i]-1==s.size()-2)
        {
            if (f[i]>gmax)
            {
                gmax=f[i];
                id=i;
            }
        }
    }
    for (int i=id-f[id]+1;i<=id+f[id]-1;i++)
    {
        if (s[i]!='#')
        {
            sa.pb(s[i]);
        }
    }
    reverse(all(sb));
    cout<<sa+sb<<nl;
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
    cin>>t;
    while (t--){optmushnpr();}
}

// goodbye see ya
