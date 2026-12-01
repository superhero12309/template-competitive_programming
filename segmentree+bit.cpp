// created by Dinh Manh Hung
// onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM
// Master go go

// list music when i code this problem
//
// https://www.youtube.com/watch?v=hGdxnBc6_iU&list=RDhGdxnBc6_iU&start_radio=1
// https://www.youtube.com/watch?v=oXI8Wb0DHh0
// https://www.youtube.com/watch?v=fPVY6YlrLI4&list=RDhGdxnBc6_iU&index=3
// chinese music orz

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
typedef pair <int,int> ii;
typedef pair <ll,ii> iii;
typedef pair <ii,ii> iiii;

ll dx[]= {1,-1,0,0,1,-1,1,-1};
ll dy[]= {0,0,-1,1,1,-1,-1,1};

const ldb PI = acos (-1);
const ll mod=978846151;
const ll base=29;
const int MXN = 1<<21;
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

// template SEGMENTREE+BIT
struct BIT{
    int n;
    vector<int> t;
    void init(int k){
        t.clear();
        n=k; t.resize(n+1);
    }
    void update(int a,int v){
        for(;a<=n;a+=a&-a)
            t[a]+=v;
    }
    int query(int p){
        int res = 0;
        for(;p>0;p-=p&-p)
            res += t[p];
        return res;
    }
};
struct Seg{
    int st;
    vector<vector<int>> tree;
    vector<BIT> f;
    Seg(int k=MXN){
        st = 1<<int(ceil(log2(k)));
        tree.resize(st<<1); f.resize(st<<1);
    }
    void build(){
        for(int i=st;i<2*st;i++)
            sort(all(tree[i]));
        for(int i=st-1;i>0;i--)
            merge(all(tree[i<<1]),all(tree[i<<1|1]),back_inserter(tree[i]));
        for(int i=1;i<2*st;i++)
            tree[i].erase(unique(all(tree[i])),tree[i].end()),f[i].init(tree[i].size());
    }
    vector<int>& elem(int k){
        return tree[st+k];
    }
    void upd(int p,int k,int c){
        for(p+=st;p>0;p>>=1){
            int i = lower_bound(all(tree[p]),k) - tree[p].begin();
            f[p].update(f[p].n-i,c);
        }
    }
    int count(int nd,int k){
        auto p = upper_bound(all(tree[nd]),k);
        return f[nd].query(f[nd].n-(p-tree[nd].begin()));
    }
    int query(int l,int r,int k){
        int ans = 0;
        l+=st; r+=st;
        while(l<=r){
            if(l&1) ans += count(l++,k);
            if(!(r&1)) ans += count(r--,k);
            l>>=1; r>>=1;
        }
        return ans;
    }
};

int n,q;
string s[500005];
vector <ll> HASH[500005];
ll bs[500005];
char a[500005];
vector <ii> check[500005];
vector <ii> vt;
set <ii> st;
int opt[500005];
int supermanl[500005],supermanr[500005];
ll GETHASH(int i,int u,int v)
{
    return (HASH[i][v]-HASH[i][u-1]*bs[v-u+1]+mod*mod)%mod;
}
int lcp (int u,int l,int v,int r)
{
    int kq=0;
    int left=0;
    int right=min(s[u].size()-l,s[v].size()-r);
    while (left<=right)
    {
        int mid=(left+right)/2;
        if (GETHASH(u,l,l+mid-1)==GETHASH(v,r,r+mid-1))
        {
            kq=mid;
            left=mid+1;
        }
        else right=mid-1;
    }
    return kq;
}
bool cmp(ii u,ii v)
{
    ll pp=lcp(u.fi,u.se,v.fi,v.se);
    if (pp==min(s[u.fi].size()-u.se,s[v.fi].size()-v.se))
    {
        return s[u.fi].size()-u.se<s[v.fi].size()-v.se;
    }
    return s[u.fi][u.se+pp]<s[v.fi][v.se+pp];
}
void optmushnpr()
{
    cin>>n;
    bs[0]=1;
    Seg f(5e5+5);
    for (int i=1;i<=5e5;i++)
    {
        bs[i]=(bs[i-1]*base)%mod;
    }
    for (int i=1;i<=n;i++)
    {
        cin>>s[i];
        s[i]=" "+s[i];
        HASH[i].pb(0);
        ll pp=0;
        for (int j=1;j<s[i].size();j++)
        {
            pp=(pp*base+s[i][j]-'a'+1)%mod;
            HASH[i].pb(pp);
            vt.pb({i,j});
        }
        st.insert({pp,i});
    }
    cin>>q;
    for (int i=1;i<=q;i++)
    {
        cin>>a[i]>>s[i+n];
        s[i+n]=" "+s[i+n];
        if (a[i]=='i'){
            HASH[n+i].pb(0);
            ll pp=0;
            for (int j=1;j<s[i+n].size();j++)
            {
                pp=(pp*base+s[i+n][j]-'a'+1)%mod;
                HASH[i+n].pb(pp);
                vt.pb({i+n,j});
            }

        }
        else if (a[i]=='q')
        {
            HASH[n+i].pb(0);
            ll pp=0;
            for (int j=1;j<s[i+n].size();j++)
            {
                pp=(pp*base+s[i+n][j]-'a'+1)%mod;
                HASH[i+n].pb(pp);
            }
            vt.pb({i+n,1});
        }
        else
        {

        }

    }
    sort (vt.begin(),vt.end(),cmp);
    for (int i=0;i<vt.size();i++)
    {
        check[vt[i].fi].pb({i,vt[i].se});
    }
    for (int i=1;i<=n;i++)
    {
        if (check[i].size()==0)
        {
            continue;
        }
        for (int j=0;j<check[i].size()-1;j++)
        {
            // update
            f.elem(check[i][j].fi).pb(check[i][j+1].fi);
        }
        // update
        f.elem(check[i][check[i].size()-1].fi).pb(500001);

    }
    for (int i=1;i<=q;i++)
    {
        if (a[i]=='e')
        {
            ll pp=0;
            for (int j=1;j<s[i+n].size();j++)
            {
                pp=(pp*base+s[i+n][j]-'a'+1)%mod;
            }
            auto pa=st.lower_bound({pp,0});
            st.erase(pa);
            opt[i]=(*pa).se;
        }
        else if (a[i]=='i')
        {
            for (int j=0;j<check[i+n].size()-1;j++)
            {
                // update
                f.elem(check[i+n][j].fi).pb(check[i+n][j+1].fi);
            }
            // update
            f.elem(check[i+n][check[i+n].size()-1].fi).pb(500001);
            ll pp=0;
            for (int j=1;j<s[i+n].size();j++)
            {
                pp=(pp*base+s[i+n][j]-'a'+1)%mod;
                HASH[i+n].pb(pp);
            }
            st.insert({pp,i+n});
        }
        else
        {
            ll la=check[i+n][0].fi,ra=check[i+n][0].fi;
            int left,right;
            left=0;
            right=check[i+n][0].fi;
            while (left<=right)
            {
                int mid=(left+right)/2;
                if (lcp(vt[mid].fi,vt[mid].se,i+n,1)==s[i+n].size()-1)
                {
                    la=mid;
                    right=mid-1;
                }
                else left=mid+1;
            }
            left=check[i+n][0].fi;
            right=vt.size()-1;
            while (left<=right)
            {
                int mid=(left+right)/2;
                if (lcp(vt[mid].fi,vt[mid].se,i+n,1)==s[i+n].size()-1)
                {
                    ra=mid;
                    left=mid+1;
                }
                else right=mid-1;
            }
            // la left
            // ra right
            // query
            supermanl[i]=la;
            supermanr[i]=ra;
        }

    }
    f.build();
    for (int i=1;i<=n;i++)
    {
        if (check[i].size()==0)
        {
            continue;
        }
        for (int j=0;j<check[i].size()-1;j++)
        {
            // update
            f.upd(check[i][j].fi,check[i][j+1].fi,1);
        }
        // update
        f.upd(check[i][check[i].size()-1].fi,500001,1);

    }
    for (int i=1;i<=q;i++)
    {
        if (a[i]=='e')
        {
            for (int j=0;j<check[opt[i]].size()-1;j++)
            {
                // update erase
                f.upd(check[opt[i]][j].fi,check[opt[i]][j+1].fi,-1);
            }
            // update
            f.upd(check[opt[i]][check[opt[i]].size()-1].fi,500001,-1);
        }
        else if (a[i]=='i')
        {
            for (int j=0;j<check[i+n].size()-1;j++)
            {
                // update erase
                f.upd(check[i+n][j].fi,check[i+n][j+1].fi,1);
            }
            // update
            f.upd(check[i+n][check[i+n].size()-1].fi,500001,1);
        }
        else
        {
            cout<<f.query(supermanl[i],supermanr[i],supermanr[i])<<nl;
        }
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
