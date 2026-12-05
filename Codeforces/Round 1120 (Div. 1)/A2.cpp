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

constexpr ll MOD = 1e9 + 7;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<int> excl(n);

    vector<int> maxL(n, -1);
    for (int i = 1; i <= n; i++) {
        ll l = i * a[i], r = i * (a[i] + 1);

        if (l < n) excl[l]++;
        if (r < n) excl[i * (a[i] + 1)]--;

        for (ll j = 0; j < a[i]; j++) {
            r = i * (j + 1) - 1;
            maximize(maxL[min(r, (ll)n - 1)], i * j);
        }
    }
    for (int i = 1; i < n; i++) maximize(maxL[i], maxL[i - 1]);

    for (int i = 1; i < n; i++) excl[i] += excl[i - 1];

    vector<ll> dp(n), dpSum(n);
    if (not excl[0]) dp[0] = dpSum[0] = 1;

    for (int i = 1; i < n; i++) {
        if (excl[i]) {
            dpSum[i] = dpSum[i - 1];
            continue;
        }

        int L = maxL[i - 1];
        if (L == -1) dp[i] = 1;
        dp[i] += dpSum[i - 1];
        if (L > 0) dp[i] -= dpSum[L - 1];
        dp[i] %= MOD;

        dpSum[i] = (dpSum[i - 1] + dp[i]) % MOD;
    }

    ll ans = 0;
    if (maxL[n - 1] == -1) ans++;

    for (int i = max(0, maxL[n - 1]); i < n; i++) {
        ans += dp[i];
        ans %= MOD;
    }

    cout << (ans + MOD) % MOD << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
