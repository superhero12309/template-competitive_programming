// created by Dinh Manh Hung
// tht.onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM

#include <bits/stdc++.h>
using namespace std;

//#pragma GCC optimize("O3,unroll-loops,no-stack-protector")
//#pragma GCC target("sse4,avx2,fma")
#define task "STR5"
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
const ll mod1=978846151;
const ll base1=29;
const ll mod2=1e9+9;
const ll base2=31;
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

ll BS[1005][2];
ll HASH[15][1005][2];
ll HASHa[15][1005][2];
ii gethash(int id,int l,int r)
{
    return {(HASH[id][r][0]-HASH[id][l-1][0]*BS[r-l+1][0]+mod1*mod1)%mod1,(HASH[id][r][1]-HASH[id][l-1][1]*BS[r-l+1][1]+mod2*mod2)%mod2};
}
ii gethasha(int id,int l,int r)
{
    return {(HASHa[id][l][0]-HASHa[id][r+1][0]*BS[r-l+1][0]+mod1*mod1)%mod1,(HASHa[id][l][1]-HASHa[id][r+1][1]*BS[r-l+1][1]+mod2*mod2)%mod2};
}
ll n;
string s[15];
map <ii,bool> mp[15];
bool check(ll mid)
{
    for (int i=1;i<=n;i++)
    {
        mp[i].clear();
    }
    for (int i=1;i<=n;i++)
    {
        for (int j=s[i].size();j>=1;j--)
        {
            ii gg;
            ii ga;
            if (s[i].size()-j+1<mid)
            {
                int id=mid-(s[i].size()-j+1);
                ii aa=gethash(i,1,id);
                ii bb=gethash(i,j,s[i].size());
                gg={(bb.fi*BS[id][0]+aa.fi)%mod1,(bb.se*BS[id][1]+aa.se)%mod2};
                aa=gethasha(i,1,id);
                bb=gethasha(i,j,s[i].size());
                ga={(aa.fi*BS[mid-id][0]+bb.fi)%mod1,(aa.se*BS[mid-id][1]+bb.se)%mod2};
            }
            else
            {
                gg=gethash(i,j,j+mid-1);
                ga=gethasha(i,j,j+mid-1);
            }
            if (i==1)
            {
                mp[i][gg]=1;
                mp[i][ga]=1;
                if (i==n)
                {
                    return true;
                }
            }
            else
            {
                if (mp[i-1][gg]==1)
                {
                    mp[i][gg]=1;
                    if (i==n)
                    {
                        return true;
                    }
                }
                if (mp[i-1][ga]==1)
                {
                    mp[i][ga]=1;
                    if (i==n)
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
void optmushnpr()
{
    cin>>n;
    BS[0][0]=BS[0][1]=1;
    for (int i=1;i<=1000;i++)
    {
        BS[i][0]=(BS[i-1][0]*base1)%mod1;
        BS[i][1]=(BS[i-1][1]*base2)%mod2;
    }
    ll ans=1e9+5;
    for (int i=1;i<=n;i++)
    {
        cin>>s[i];
        ans=min(ans,ll(s[i].size()));
        for (int j=0;j<s[i].size();j++)
        {
            HASH[i][j+1][0]=(HASH[i][j][0]*base1+s[i][j]-'a'+1)%mod1;
            HASH[i][j+1][1]=(HASH[i][j][1]*base2+s[i][j]-'a'+1)%mod2;
        }
        for (int j=s[i].size()-1;j>=0;j--)
        {
            HASHa[i][j+1][0]=(HASHa[i][j+2][0]*base1+s[i][j]-'a'+1)%mod1;
            HASHa[i][j+1][1]=(HASHa[i][j+2][1]*base2+s[i][j]-'a'+1)%mod2;
        }
    }
    ll kq=0;
    ll left=1;
    ll right=ans;
    while (left<=right)
    {
        ll mid=(left+right)/2;
        if (check(mid)==true)
        {
            kq=mid;
            left=mid+1;
        }
        else right=mid-1;
    }
    cout<<kq;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    if (fopen(task".inp","r"))
    {
        freopen(task".inp","r",stdin);
        freopen(task".out","w",stdout);
    }
    int tests;
    tests=1;
    //cin>>tests;
    while (tests--)
    {
        optmushnpr();
    }
}

// goodbye see ya
