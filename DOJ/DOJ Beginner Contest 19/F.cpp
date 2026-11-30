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

struct DisjointSet {
    vector<int> parent;
    vector<int> size;

    DisjointSet(int n): parent(n), size(n) {
        iota(all(parent), 0);
    }

    int findParent(int x) {
        if (x == parent[x]) return x;
        return parent[x] = findParent(parent[x]);
    }

    int getSize(int x) {
        return size[findParent(x)];
    }

    void unionParent(int u, int v) {
        u = findParent(u);
        v = findParent(v);

        if (u != v) {
            size[u] += size[v];
            parent[v] = u;
        }
    }
};

void solve() {
    int N;
    cin >> N;

    DisjointSet ds(N + 1);

    for (int i = 1; i <= N; i++) cin >> ds.size[i];

    vector<tuple<ll, int, int>> edges(N - 1);
    for (auto& [L, u, v] : edges) {
        cin >> u >> v >> L;
    }
    sort(all(edges));
    reverse(all(edges));

    ll ans = 0;
    for (auto &[L, u, v] : edges) {
        ans += L * ds.getSize(u) * ds.getSize(v);
        ds.unionParent(u, v);
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
