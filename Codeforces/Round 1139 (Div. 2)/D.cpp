#include <bits/stdc++.h>
#include <cassert>
using namespace std;

using ll = long long;

#define all(v) (v).begin(), (v).end()
#define by(x) [](const auto &a, const auto &b) { return a.x < b.x; }
#define by_desc(x) [](const auto &a, const auto &b) { return a.x > b.x; }

#ifdef LOCAL
#define local_assert(...) assert(__VA_ARGS__)
#else
#define local_assert(...) (void(0))
#endif

template <typename T>
using MinHeap = priority_queue<T, vector<T>, greater<T>>;

template <typename T>
void compress(vector<T> &v) {
    sort(all(v));
    v.erase(unique(all(v)), v.end());
}

template <typename T>
bool minimize(T &target, type_identity_t<T> candidate) {
    return target > candidate ? (target = candidate, true) : false;
}
template <typename T>
bool maximize(T &target, type_identity_t<T> candidate) {
    return target < candidate ? (target = candidate, true) : false;
}

constexpr int INF = 1e9;
int minCnt[1 << 10];
int cnt[1 << 10];

void solve() {
    int n;
    cin >> n;

    fill(cnt, cnt + (1 << 7), 0);

    vector<int> a(n + 1);
    int msb = 0;
    int total = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        total |= a[i];
        cnt[a[i]]++;
        maximize(msb, bit_width((unsigned)a[i]) - 1);
    }

    int ans = 0;
    for (int k = msb; k >= 0; k--) {
        int p = 0;
        int kCnt = 0;
        for (int s = (1 << k); s < (1 << 7); s = (s + 1) | (1 << k)) {
            if (cnt[s]) {
                p |= s;
                kCnt += cnt[s];
            }
        }
        if (kCnt == 0) continue;

        fill(minCnt, minCnt + (1 << 7), INF);
        minCnt[0] = 0;
        for (int i = 0; i < (1 << 7); i++) {
            if (i & (1 << k) or cnt[i] == 0) continue;

            for (int s = 0; s < (1 << 7); s++) {
                minimize(minCnt[s | i], minCnt[s] + 1);
            }
        }

        int over = (1 << (msb + 1)) - (1 << (k + 1));
        over &= ~p;
        over &= total;
        int overCnt = INF;
        for (int s = over; s < (1 << 7); s = (s + 1) | over) {
            minimize(overCnt, minCnt[s]);
        }

        maximize(ans, n - kCnt - overCnt);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
