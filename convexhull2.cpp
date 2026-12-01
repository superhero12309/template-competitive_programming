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

const int N=1e2+5;
ll n;
ll l,h;
long double a[N],b[N],c[N];
using ld = long double;
#define double ld

using Point = std::pair<double, double>;

double cross(Point A, Point B) {
  return A.first * B.second - B.first * A.second;
}

double cross(Point A, Point B, Point C) {
  double vx = B.first - A.first;
  double vy = B.second - A.second;
  double ux = C.first - B.first;
  double uy = C.second - B.second;
  return vx * uy - ux * vy;
}

double area(const std::vector<std::pair<double, double>>& points) {
  if (points.size() <= 2) return 0;
  double res = cross(points.back(), points.front());
  for (int i = 1; i < int(points.size()); i++) {
    res += cross(points[i - 1], points[i]);
  }
  return std::abs(res) / 2;
}

double convex_hull(std::vector<std::pair<double, double>>& points) {
  std::sort(points.begin(), points.end());
  std::vector<Point> upper, lower;

  int n = points.size();
  for (int i = 0; i < n; i++) {
    while (upper.size() >= 2 && cross(upper[upper.size() - 2], upper.back(), points[i]) >= 0) {
      upper.pop_back();
    }
    upper.push_back(points[i]);
    while (lower.size() >= 2 && cross(lower[lower.size() - 2], lower.back(), points[i]) <= 0) {
      lower.pop_back();
    }
    lower.push_back(points[i]);
  }

  for (int i = lower.size() - 2; i > 0; i--) {
    upper.push_back(lower[i]);
  }

  return area(upper);
}
void onepunchac168()
{
    cin>>n>>l>>h;
    for (int i=1; i<=n; i++)
    {
        cin>>a[i]>>b[i]>>c[i];
    }
    for (int j=1; j<=h-l+1; j++)
    {
        double pp=l+j-1;
        vector <Point> vt;
        for (int i1=1; i1<=n; i1++)
        {
            if (c[i1]==pp)
            {
                vt.pb({a[i1],b[i1]});
            }
            for (int j1=1; j1<=n; j1++)
            {
                if (c[j1]==pp)
                {
                    continue;
                }
                bool ok=false;
                if (c[i1]<=pp&&pp<=c[j1])
                {
                    ok=true;
                }
                else if (c[i1]>=pp&&pp>=c[j1])
                {
                    ok=true;
                }
                if (ok==true)
                {
                    double a3=pp-c[i1];
                    double b3=c[j1]-c[i1];
                    double x=(double)(a3)*(double) (a[j1]-a[i1])/b3;
                    x+=(double)(a[i1]);
                    double y=(double) (a3)*(double) (b[j1]-b[i1]) /b3;
                    y+=(double)(b[i1]);
                    vt.pb({x,y});
                }
            }
        }
//        vector <Point> cnt=vt;
//        double resb=0;
//        for (int i=0; i<cnt.size(); i++)
//        {
//            int id;
//            if (i==0)
//            {
//                id=cnt.size()-1;
//            }
//            else id=i-1;
//            resb= resb + (double) (cnt[i].x- cnt[id].x)*(double) (cnt[i].y+cnt[id].y);
//        }
//        resb=abs(resb);
//        resb/=(double)(2);
        cout<<fixed<<setprecision(18)<<convex_hull(vt)<<nl;
    }
}
// goodbye see ya
