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

constexpr ll MOD = 998244353;
ll dp[202020][4][4];

void solve() {
    ll n;
    cin >> n;

    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    memset(dp, 0, sizeof(dp[0]) * (n + 1));
    for (int i = n; i >= 1; i--) {
        for (int d1 = 1; d1 <= 3; d1++) {
            int j = i + d1;
            if (j > n or a[i] + 3 < a[j]) continue;
            assert(a[i] < a[j]);

            for (int d2 = 1; d2 <= 3; d2++) {
                int k = j + d2;
                if (k > n or a[i] + 3 < a[k]) continue;
                assert(a[i] < a[k]);

                dp[i][d1][d2]++;
                for (int d3 = 1; d3 <= 3; d3++) {
                    int l = k + d3;
                    if (l > n or a[l] <= a[i] + 3) continue;
                    assert(a[i] < a[l]);

                    dp[i][d1][d2] += dp[j][d2][d3];
                    dp[i][d1][d2] %= MOD;
                }
            }
        }
    }

    ll ans = 0;
    ans += n * (n - 1) / 2 + n;
    ans %= MOD;
    for (int i = 1; i <= n; i++) {
        for (int d1 = 1; d1 < 3; d1++) {
            for (int d2 = 1; d2 < 3; d2++) {
                ans += dp[i][d1][d2];
                ans %= MOD;
            }
        }
    }
    assert(0 <= ans and ans < MOD);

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
