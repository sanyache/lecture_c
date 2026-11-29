#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

const int MAXN = 100000, LOG = 17;
int st[LOG + 1][MAXN];   
int lg[MAXN + 1];

void build(const vector<int>& a) {
    int n = a.size();
    lg[1] = 0;
    for (int i = 2; i <= n; i++) lg[i] = lg[i / 2] + 1;

    for (int i = 0; i < n; i++) st[0][i] = a[i];          
    for (int k = 1; (1 << k) <= n; k++)             
        for (int i = 0; i + (1 << k) <= n; i++)       
            st[k][i] = min(st[k - 1][i],                      
                           st[k - 1][i + (1 << (k - 1))]);    
}

int query(int L, int R) {                                 
    int k = lg[R - L + 1];
    return min(st[k][L], st[k][R - (1 << k) + 1]);        
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m, a1, u, v;
    cin >> n >> m >> a1 >> u >> v;

    vector<int> a(n);
    a[0] = a1;
    for (int i = 1; i < n; i++)
        a[i] = (23LL * a[i - 1] + 21563) % 16714589;

    build(a);

    long long ans = 0;
    for (long long i = 1; i <= m; i++) {
        int L = min(u, v) - 1, R = max(u, v) - 1;  
        ans = query(L, R);
        if (i == m) break;                         
        u = ((17 * u + 751 + ans + 2 * i) % n) + 1;
        v = ((13 * v + 593 + ans + 5 * i) % n) + 1;
    }

    cout << u << " " << v << " " << ans << "\n";
    return 0;
}