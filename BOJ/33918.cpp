#include <bits/stdc++.h>
#include <cassert>
using namespace std;

using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;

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

struct SegmentTree {
    int n;
    vector<int> t;

    SegmentTree(int n) : n(n), t(n << 1) {}

    void update(int i, int v) {
        for (t[i += n] = v; i > 1; i >>= 1) t[i >> 1] = max(t[i], t[i ^ 1]);
    }

    int query(int l, int r) {
        int ret = 0;

        maximize(l, 0);
        minimize(r, n - 1);

        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) maximize(ret, t[l++]);
            if (~r & 1) maximize(ret, t[r--]);
        }

        return ret;
    }
};

int b[222];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, C, D;
    cin >> N >> M >> C >> D;

    int heatRadius = D / C;

    for (int i = 1; i <= N; i++) cin >> b[i];

    vector<SegmentTree> dp(C, SegmentTree(M / C + 1));
    for (int t = 1; t <= N; t++) {
        vector<SegmentTree> nxtDp(C, SegmentTree(M / C + 1));

        for (int k = 1; k <= M; k++) {
            int q = k / C;
            int r = k % C;

            int maxTaste = dp[r].query(q - heatRadius, q + heatRadius) + M - abs(b[t] - k);
            nxtDp[r].update(q, maxTaste);
        }

        swap(dp, nxtDp);
    }

    int ans = 0;
    for (auto seg : dp) maximize(ans, seg.query(0, seg.n - 1));

    cout << ans;

    return 0;
}
