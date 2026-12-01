// created by Dinh Manh Hung
// tht.onepunchac168
// THPT CHUYEN HA TINH
// HA TINH, VIET NAM

#include <bits/stdc++.h>
using namespace std;

//#pragma GCC optimize("O3,unroll-loops,no-stack-protector")
//#pragma GCC target("sse4,avx2,fma")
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
const ll mod=1e9+7;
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

const int MAX_N=1e3+5;
int n, m, source, sink;

struct FlowEdge {
	int to, rev;
	int flow, cap;
};

vector<FlowEdge> adj[MAX_N];

void addEdge(int u, int v, int cap) {
	FlowEdge U = {v, (int) adj[v].size(), 0, cap};
	FlowEdge V = {u, (int) adj[u].size(), 0, 0};
	adj[u].push_back(U);
	adj[v].push_back(V);
}

int dist[MAX_N];
bool bfs() {
	for (int i = 1; i <= n; i++) {
		dist[i] = 0;
	}
	queue<int> q;
	q.push(source);
	dist[source] = 1;
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (auto e : adj[u]) {
			int v = e.to;
			if (!dist[v] && e.flow < e.cap) {
				dist[v] = dist[u] + 1;
				q.push(v);
			}
		}
	}
	return dist[sink] > 0;
}

int work[MAX_N];
int dfs(int u, int f) {
	if (u == sink) {
		return f;
	}
	for (int &i = work[u]; i < (int) adj[u].size(); i++) {
		auto &e = adj[u][i];
		int v = e.to;
		if (dist[v] == dist[u] + 1 && e.flow < e.cap) {
			if (int x = dfs(v, min(f, e.cap - e.flow))) {
				e.flow += x;
				adj[v][e.rev].flow -= x;
				return x;
			}
		}
	}
	return 0;
}
void optmushnpr()
{
    int ans = 0;
	while (bfs()) {
		for (int i = 1; i <= n; i++) {
			work[i] = 0;
		}
		while (int x = dfs(source, 1e9)) {
			ans += x;
		}
	}
	cout<<ans;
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
