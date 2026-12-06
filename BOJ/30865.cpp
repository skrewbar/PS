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

struct DynamicSegmentTree {
    DynamicSegmentTree *lChild = nullptr, *rChild = nullptr;
    ll count = 0;

    void add(ll node, ll s, ll e, ll i, ll v) {
        if (s == e) {
            count += v;
            return;
        }

        ll m = (s + e) / 2;
        if (i <= m) {
            if (not lChild) lChild = new DynamicSegmentTree();
            lChild->add(node << 1, s, m, i, v);
        } else {
            if (not rChild) rChild = new DynamicSegmentTree();
            rChild->add(node << 1 | 1, m + 1, e, i, v);
        }

        count = 0;
        if (lChild) count += lChild->count;
        if (rChild) count += rChild->count;
    }

    // k is 0-based
    ll kth(ll node, ll s, ll e, ll k, ll v, ll msb) {
        if (s == e) { return s; }

        ll m = (s + e) / 2;

        ll lCount = (lChild ? lChild->count : 0);
        ll rCount = (rChild ? rChild->count : 0);

        if (v & (1 << msb)) {
            // swapped
            if (k < rCount) {
                assert(rChild);
                return rChild->kth(node << 1 | 1, m + 1, e, k, v, msb - 1);
            } else {
                assert(lChild);
                return lChild->kth(node << 1, s, m, k - rCount, v, msb - 1);
            }
        } else {
            if (k < lCount) {
                assert(lChild);
                return lChild->kth(node << 1, s, m, k, v, msb - 1);
            } else {
                assert(rChild);
                return rChild->kth(node << 1 | 1, m + 1, e, k - lCount, v, msb - 1);
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    DynamicSegmentTree *seg = new DynamicSegmentTree();

    vector<int> a(N + 1);
    for (int i = 1; i <= N; i++) {
        cin >> a[i];

        seg->add(1, 0, INT_MAX, a[i], 1);
    }

    int Q;
    cin >> Q;
    while (Q--) {
        int t, i, x;
        cin >> t >> i >> x;

        if (t == 1) {
            seg->add(1, 0, INT_MAX, a[i], -1);
            a[i] = x;
            seg->add(1, 0, INT_MAX, a[i], 1);
        } else {
            cout << (seg->kth(1, 0, INT_MAX, N - i, x, 30) ^ x) << '\n';
        }
    }

    return 0;
}
