#include <bits/stdc++.h>
using namespace std;
const string NAME = "C";
const int NTEST = 100;

mt19937 rd(5432);

long long Rand(long long l, long long h) {
    return l + abs(rd() * 1LL * rd()) % (h - l + 1);
}

int n;

int main()
{
    for (int iTest = 1; iTest <= NTEST; iTest++)
    {
        ofstream inp((NAME + ".inp").c_str());
        int n=Rand(1,2000);
        int x=Rand(1,n);
        int y=Rand(1,n);
        inp << n <<' ';

        inp << x<<" "<< y<< '\n';
        inp.close();
        system(("ca.exe"));
        system(("c_trau.exe"));
        if (system(("fc " + "c.out " + "c.ans")) != 0)
        {
            cout << "Test " << iTest << ": WRONG!\n";
            return 0;
        }
        cout << "Test " << iTest << ": CORRECT!\n";
    }
    return 0;
}
