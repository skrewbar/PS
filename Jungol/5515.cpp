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

constexpr ll MOD = 2'052'506'102;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<ll> tribo(n + 5);
    tribo[0] = 1;
    tribo[1] = 1;
    tribo[2] = 2;
    for (int i = 3; i <= n; i++) {
        tribo[i] = tribo[i - 1] + tribo[i - 2] + tribo[i - 3];
        tribo[i] %= MOD;
    }

    vector<ll> dp(n + 1);
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        dp[i] += tribo[i] * tribo[i] % MOD;
        for (int j = 1; j <= i; j++) {
            dp[i] += dp[j - 1] * tribo[i - j] % MOD * tribo[i - j] % MOD;
            dp[i] %= MOD;
        }
    }

    cout << dp[n];

    return 0;
}
