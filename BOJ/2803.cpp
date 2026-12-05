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
ll power(ll base, ll exp) {
    ll ret = 1;

    while (exp) {
        if (exp & 1) ret = ret * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }

    return ret;
}

int cnt[1 << 22];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    for (int i = 0; i < N; i++) {
        int K;
        cin >> K;

        int s = 0;
        for (int j = 0; j < K; j++) {
            int t;
            cin >> t;
            t--;

            s |= 1 << t;
        }

        cnt[s]++;
    }

    for (int i = 0; i < M; i++) {
        for (int s = 0; s < (1 << M); s++) {
            if (s & (1 << i)) cnt[s] += cnt[s ^ (1 << i)];
        }
    }

    ll ans = 0;
    for (int s = 0; s < (1 << M); s++) {
        int pop = popcount((unsigned)s);
        if (pop % 2 == M % 2) ans += power(2, cnt[s]);
        else ans -= power(2, cnt[s]);
        ans %= MOD;
    }

    cout << (ans + MOD) % MOD;

    return 0;
}
