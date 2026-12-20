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
        for (t[i += n] += v; i > 1; i >>= 1) { t[i >> 1] = t[i] + t[i ^ 1]; }
    }

    int query(int l, int r) {
        int ret = 0;

        for (l += n, r += n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) ret += t[l++];
            if (~r & 1) ret += t[r--];
        }

        return ret;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> plans(N);
    for (auto &[S, L] : plans) cin >> S >> L;
    sort(all(plans));

    ll ans = 0;
    MinHeap<pair<int, int>> pq;
    SegmentTree seg(2 * M + 1);
    for (auto &[S, L] : plans) {
        while (not pq.empty()) {
            auto [sl, s] = pq.top();
            if (sl < S) {
                pq.pop();
                seg.update(s, -1);
            } else {
                break;
            }
        }

        ans += seg.query(0, S + L - M);

        pq.emplace(S + L, S);
        seg.update(S, 1);
    }

    cout << ans;

    return 0;
}
