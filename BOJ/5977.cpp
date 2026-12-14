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

constexpr ll INF = 1e16;

struct SegmentTree {
    int n;
    vector<ll> t;

    SegmentTree(int n) : n(n), t(n << 1, -INF) {}

    void update(int i, ll v) {
        for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = max(t[i], t[i ^ 1]);
    }

    ll query(int l, int r) {
        maximize(l, 0);
        minimize(r, n - 1);

        ll ret = -INF;

        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) maximize(ret, t[l++]);
            if (~r & 1) maximize(ret, t[r--]);
        }

        return ret;
    }
};

ll E[101010];
ll prefix[101010];

ll prefDp[101010];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    for (int i = 1; i <= N; i++) {
        cin >> E[i];

        prefix[i] = prefix[i - 1] + E[i];
    }

    ll ans = 0;
    SegmentTree seg(N + 1);
    seg.update(0, -prefix[1]);
    for (int i = 1; i <= N; i++) {
        ll dp = seg.query(i - K - 1, i - 2) + prefix[i];
        maximize(dp, prefix[i] - prefix[max(i - K, 0)]);

        maximize(ans, dp);

        prefDp[i] = max(prefDp[i - 1], dp);

        seg.update(i, prefDp[i] - prefix[i + 1]);
    }

    cout << ans;

    return 0;
}
