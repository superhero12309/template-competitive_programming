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

/* END OF TEMPLATE*/

// ================= Solution =================//
struct Treap{

    ll l,r,val,prior,cnt;
    Treap()
    {

    }
    Treap(ll val)
    {
        prior=rand()*rand();
        l=0,r=0;
        cnt=1;
        this->val=val;
    }
} treap[200005];
ll root=0;
ll Nnode=0;
void update(ll u)
{
    treap[u].cnt=treap[treap[u].l].cnt+treap[treap[u].r].cnt+1;
}
ii split(ll u,ll val)
{
    if (u==0)
    {
        return {0,0};
    }
    if (treap[u].val < val )
    {
        ii tmp=split(treap[u].r,val);
        treap[u].r=tmp.fi;
        update(u);
        return {u,tmp.se};
    }
    ii tmp=split(treap[u].l,val);
    treap[u].l=tmp.se;
    update(u);
    return {tmp.fi,u};
}
ll inserta (ll u,ll v)
{
    if (u==0)
    {
        return v;
    }
    if (treap[u].prior< treap[v].prior)
    {
        ii pp=split(u,treap[v].val);
        treap[v].l=pp.fi;
        treap[v].r=pp.se;
        update(v);
        return v;
    }
    if (treap[v].val<treap[u].val)
    {
        ll pp=inserta(treap[u].l,v);
        treap[u].l=pp;
        update(u);
        return u;
    }
    ll pp=inserta(treap[u].r,v);
    treap[u].r=pp;
    update(u);
    return u;

}
ll mergea(ll u,ll v)
{
    if (u==0||v==0)
    {
        return (u!=0) ? u : v;
    }
    if (treap[u].prior<treap[v].prior)
    {
        ll pp=mergea(u,treap[v].l);
        treap[v].l=pp;
        update(v);
        return v;
    }
    ll pp=mergea(treap[u].r,v);
    treap[u].r=pp;
    update(u);
    return u;
}
ll erasea(ll u,ll val)
{
    if (u==0)
    {
        return 0;
    }
    if (treap[u].val==val)
    {
        return mergea(treap[u].l,treap[u].r);
    }
    if (treap[u].val<val)
    {
        ll pp=erasea(treap[u].r,val);
        treap[u].r=pp;
        update(u);
        return u;
    }
    ll pp=erasea(treap[u].l,val);
    treap[u].l=pp;
    update(u);
    return u;
}
ll finda(ll u,ll num)
{
    ll la=treap[treap[u].l].cnt;
    if (la>=num)
    {
        return finda(treap[u].l,num);
    }
    if (la+1==num)
    {
        return treap[u].val;
    }
    return finda(treap[u].r,num-la-1);
}

void optmushnpr()
{
    treap[++Nnode]= Treap(15);
    root=inserta(root,Nnode);
    root=erasea(root,15);
    cout<<finda(root,5);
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
