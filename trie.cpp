// created by Dinh Manh Hung
// onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM
// Master go go

#include <bits/stdc++.h>
using namespace std;

#define task "bb"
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
ll res=0;
struct TT{
    int trie[300005][26];
    int nNode=1;
    int tmp[300005];
    bool check[300005];
    TT(){
        memset(trie,0,sizeof trie);
        memset(tmp,0,sizeof tmp);
        memset(check,0,sizeof check);
    }
    void add(string p)
    {
        int root=1;
        bool ok=true;
        for (int i=0;i<p.size();i++)
        {
            if (trie[root][p[i]-'a']==0)
            {
                ok=false;
                break;
            }
            root=trie[root][p[i]-'a'];
        }
        if (ok==true&&check[root]==1){return;}
        root =1;
        for (auto c:p)
        {
            if (trie[root][c-'a']==0)
            {
                trie[root][c-'a']=++nNode;
            }
            root=trie[root][c-'a'];
            tmp[root]++;
        }
        check[root]=1;
        //cout<<nNode<<nl;
    }
    void calc(string p)
    {
        int root=1;
        ll ida=-1,idb=-1;
        for (int i=0;i<p.size();i++)
        {
            if (trie[root][p[i]-'a']==0)
            {
                break;
            }

            root=trie[root][p[i]-'a'];
            if (check[root]==1)
            {
                idb=i;
            }
            if (tmp[root]==1&&ida==-1)
            {
                ida=i;
            }
        }

        //cout<<p<<" "<<ida<<" "<<idb<<nl;
        if (ida==-1||idb<=ida){return;}
        res-=idb-ida-1;
        //cout<<res<<nl;
    }
    void solve(string p)
    {
        calc(p);
        add(p);
    }
} Trie;
void optmushnpr()
{
    while (getline(cin,s))
    {
        string g;
        res+=s.size()+1;
        for (int i=0;i<s.size();i++)
        {
            if (s[i]>='a'&&s[i]<='z')
            {
                g.pb(s[i]);
            }
            else
            {
                if (!g.empty()){
                    Trie.solve(g);
                }
                g="";
            }
        }
        if (!g.empty())
        {
            Trie.solve(g);
        }
    }
    cout<<res;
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
