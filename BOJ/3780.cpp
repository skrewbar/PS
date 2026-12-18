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

struct DisjointSet {
    vector<int> parent;
    vector<int> len;

    DisjointSet(int n): parent(n, -1), len(n) {}

    int findLen(int x) {
        if (parent[x] == -1) return 0;

        findLen(parent[x]);
        len[x] += len[parent[x]];

        if (parent[parent[x]] != -1) parent[x] = parent[parent[x]];

        return len[x];
    }

    void attach(int rt, int to) {
        assert(rt != to);
        assert(parent[rt] == -1);

        len[rt] = abs(rt - to) % 1000;
        parent[rt] = to;
    }
};

void solve() {
    int N;
    cin >> N;

    DisjointSet ds(N + 1);

    while (true) {
        char cmd;
        cin >> cmd;

        if (cmd == 'O') break;

        if (cmd == 'E') {
            int I;
            cin >> I;
            cout << ds.findLen(I) << '\n';
        } else {
            int I, J;
            cin >> I >> J;
            ds.attach(I, J);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
