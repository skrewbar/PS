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

int captive[303030];
int N, Q, W;

struct SegmentTree {
    struct Node {
        int l = -1, r = -1;  // ranges
        int total = 1;       // whole
        int exl = 0;         // except left one
        int exr = 0;         // except right one
        int exlr = 0;        // except left one and right one

        Node operator+(const Node &rhs) const {
            assert(l != -1 or rhs.l != -1);
            if (l == -1) return rhs;
            if (rhs.l == -1) return *this;

            Node ret;
            ret.l = l;
            ret.r = rhs.r;

            ret.total = total + rhs.total;
            ret.exl = exl + rhs.total;
            ret.exr = total + rhs.exr;
            ret.exlr = exl + rhs.exr;

            if (captive[r] + captive[rhs.l] <= W) {
                minimize(ret.total, exr + rhs.exl + 1);
                minimize(ret.exl, exlr + rhs.exl + 1);
                minimize(ret.exr, exr + rhs.exlr + 1);
                minimize(ret.exlr, exlr + rhs.exlr + 1);
            }

            return ret;
        }
    };

    int n;
    vector<Node> t;

    SegmentTree(int _n) : n(bit_ceil((unsigned)_n)), t(n << 1) {
        for (int i = 0; i < n; i++) { t[i + n] = Node(i, i); }
        for (int i = n - 1; i >= 1; i--) { t[i] = t[i << 1] + t[i << 1 | 1]; }
    }

    void change(int i, int w) {
        assert(captive[i] == w);

        t[i + n] = Node(i, i);
        i = (i + n) >> 1;
        for (; i > 0; i >>= 1) { t[i] = t[i << 1] + t[i << 1 | 1]; }
    }

    int minPlt() {
        Node lRes, rRes;

        for (int l = 1 + n, r = N + n; l <= r; l >>= 1, r >>= 1) {
            if (l & 1) lRes = lRes + t[l++];
            if (~r & 1) rRes = t[r--] + rRes;
        }

        Node res = lRes + rRes;
        assert(res.l == 1 and res.r == N);

        int ret = res.total;
        if (captive[res.l] + captive[res.r] <= W)
            minimize(ret, res.exlr + 1);

        return ret;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> Q >> W;

    for (int i = 1; i <= N; i++) cin >> captive[i];
    SegmentTree seg(N + 1);
    cout << seg.minPlt() << '\n';

    for (int q = 0; q < Q; q++) {
        int a, b;
        cin >> a >> b;

        captive[a] = b;
        seg.change(a, b);
        cout << seg.minPlt() << '\n';
    }

    return 0;
}
