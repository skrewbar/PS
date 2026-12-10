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

struct SegmentTree {
    int n;
    vector<int> t;

    SegmentTree(int n) : n(n), t(n << 1) {}

    void update(int i, int v) {
        maximize(t[i += n], v);
        for (; i > 1; i >>= 1) t[i >> 1] = max(t[i], t[i ^ 1]);
    }

    int getRangeMax(int l, int r) {
        maximize(l, 0);
        minimize(r, n - 1);

        int ret = 0;

        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) maximize(ret, t[l++]);
            if (~r & 1) maximize(ret, t[r--]);
        }

        return ret;
    }
};

constexpr int SIZE = 505050;
int A[505050];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, k, d;
    cin >> N >> k >> d;

    for (int i = 1; i <= N; i++) cin >> A[i];

    SegmentTree seg(SIZE);
    vector<int> maxByMod(k);

    int ans = 1;
    for (int i = 1; i <= N; i++) {
        int len = max(maxByMod[A[i] % k], seg.getRangeMax(A[i] - d, A[i] + d)) + 1;
        maximize(ans, len);

        maximize(maxByMod[A[i] % k], len);
        seg.update(A[i], len);
    }

    cout << ans;

    return 0;
}
