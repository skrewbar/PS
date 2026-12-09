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
    vector<ll> t;

    SegmentTree(int n) : n(n), t(n << 1) {}

    // maximize
    void update(int i, ll v) {
        maximize(t[i += n], v);
        for (; i > 1; i >>= 1) t[i >> 1] = max(t[i], t[i ^ 1]);
    }

    ll getRangeMax(int l, int r) {
        ll ret = 0;

        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) maximize(ret, t[l++]);
            if (~r & 1) maximize(ret, t[r--]);
        }

        return ret;
    }
};

void solve() {
    int n;
    cin >> n;

    vector<ll> height(n);
    for (int i = 0; i < n; i++) cin >> height[i];

    vector<ll> hs(height);
    compress(hs);

    for (int i = 0; i < n; i++) {
        height[i] = lower_bound(all(hs), height[i]) - hs.begin();
    }

    vector<ll> inc(n, 1), dec(n, 1);
    for (int i = 1; i < n; i++) {
        if (height[i - 1] < height[i]) inc[i] = inc[i - 1] + 1;
    }
    for (int i = n - 2; i >= 0; i--) {
        if (height[i] < height[i + 1]) dec[i] = dec[i + 1] + 1;
    }

    SegmentTree seg(n);
    int ans = 0;
    for (int i = n - 1; i >= 0; i--) {
        maximize(ans, inc[i] + seg.getRangeMax(height[i] + 1, n - 1));
        seg.update(height[i], dec[i]);
    }
    assert(ans != 0);

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Z;
    cin >> Z;

    while (Z--) solve();

    return 0;
}
