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
struct Edge
{
    Edge(ll _a, ll _b, ll _c, ll _f, ll _w) {
        a = _a; b = _b; c = _c; f = _f; w = _w;
    }
    ~Edge() { };
    ll a; //from
    ll b; //to
    ll c; //capacity
    ll f; //flow
    ll w; //weight
    Edge* r;
};

const ll MAX_NODES = 2000;
const ll MAX_DIST = 2e15+5; //do not choose ll_MAX because you are adding weights to it
vector<Edge*> adj[MAX_NODES];
ll distances[MAX_NODES];
Edge* parents[MAX_NODES];
ll node_count;
ll n;


bool find_path(ll from, ll to, vector<Edge*>& output)
{
    fill(distances, distances+node_count, MAX_DIST);
    fill(parents, parents+node_count, (Edge*)0);
    distances[from] = 0;

    bool updated = true;
    while(updated)
    {
        updated = false;
        for(ll j = 0; j < node_count; ++j)
            for(ll k = 0; k < (ll)adj[j].size(); ++k){
                Edge* e = adj[j][k];
                if( e->f >= e->c ) continue;
                if( distances[e->b] > distances[e->a] + e->w )
                {
                    distances[e->b] = distances[e->a] + e->w;
                    parents[e->b] = e;
                    updated = true;
                }
            }
    }
    output.clear();
    if(distances[to] == MAX_DIST) return false;
    ll cur = to;
    while(parents[cur])
    {
        output.push_back(parents[cur]);
        cur = parents[cur]->a;
    }
    return true;
}

ll min_cost_max_flow(ll source, ll sink)
{
    ll total_cost = 0;
    vector<Edge*> p;
    while(find_path(source, sink, p))
    {
        ll flow = LLONG_MAX;
        for(ll i = 0; i < p.size(); ++i)
            if(p[i]->c - p[i]->f < flow) flow = p[i]->c - p[i]->f;

        ll cost = 0;
        for(ll i = 0; i < p.size(); ++i) {
            cost += p[i]->w;
            p[i]->f += flow;
            p[i]->r->f -= flow;
        }
        cost *= flow; //cost per flow
        total_cost += cost;
    }
    return total_cost;
}

void add_edge(ll a, ll b, ll c, ll w)
{
    Edge* e = new Edge(a, b, c, 0, w);
    Edge* re = new Edge(b, a, 0, 0, -w);
    e->r = re;
    re->r = e;
    adj[a].push_back(e);
    adj[b].push_back(re);
}
ll m,k;
ll aa[20][20];
void run()
{
    //node_count
    node_count=1000;
    cin>>n>>m>>k;
    for (ll i=1;i<=n;i++)
    {
        for (ll j=1;j<=m;j++)
        {
            cin>>aa[i][j];
        }
    }
    for (ll i=1;i<=n;i++)
    {
        for (ll j=1;j<=m;j++)
        {
            if ((i+j)%2==0)
            {
                for (ll h=0;h<=3;h++)
                {
                    ll a1=dx[h]+i;
                    ll a2=dy[h]+j;
                    if (a1<1||a2<1||a1>n||a2>m)
                    {
                        continue;
                    }
                    ll p1=(i-1)*m+j;
                    ll p2=(a1-1)*m+a2;
                    add_edge(p1,p2,1,1e9-(aa[a1][a2]*aa[i][j]));
                }
                ll rr=(i-1)*m+j;
                add_edge(n*m+1,rr,1,0);
            }
            else
            {
                ll rr=(i-1)*m+j;
                add_edge(rr,n*m+2,1,0);
            }
        }
    }
    add_edge(n*m+3,n*m+1,k,0);
    add_edge(n*m+2,n*m+4,k,0);

    //add_edge
    ll rrr=1e9;
    rrr*=k;
    cout << rrr-min_cost_max_flow(n*m+3, n*m+4);
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    if (fopen(task".inp","r")){
    freopen(task".inp","r",stdin);
    freopen(task".out","w",stdout);}
    ll t;
    t=1;
    //cin>>t;
    while (t--){run();}
}
