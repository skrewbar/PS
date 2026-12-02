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

    DisjointSet(int n): parent(n, -1) {}

    int findParent(int x) {
        if (parent[x] < 0) return x;
        return parent[x] = findParent(parent[x]);
    }

    void unionParent(int u, int v) {
        u = findParent(u), v = findParent(v);

        if (u != v) {
            if (-parent[u] < -parent[v]) swap(u, v);
            parent[u] += parent[v];
            parent[v] = u;
        }
    }

    bool isConnected(int u, int v) {
        return findParent(u) == findParent(v);
    }
};

template <typename T>
T square(T x) { return x * x; }

int dist(pair<int, int> a, pair<int, int> b) {
    return square(a.first - b.first) + square(a.second - b.second);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << fixed << setprecision(8);

    int m, n;
    cin >> m >> n;

    int k;
    cin >> k;

    int top = k, down = k + 1;

    vector<pair<int, int>> pillars(k);

    for (auto &[x, y] : pillars) {
        cin >> x >> y;
    }

    auto canPass = [&](double sz) {
        DisjointSet ds(k + 2);

        for (int i = 0; i < k; i++) {
            if (square(pillars[i].second - 0) < square(sz))
                ds.unionParent(i, top);
            if (square(pillars[i].second - n) < square(sz))
                ds.unionParent(i, down);

            for (int j = i + 1; j < k; j++) {
                if (dist(pillars[i], pillars[j]) < square(sz))
                    ds.unionParent(i, j);
            }
        }

        return not ds.isConnected(top, down);
    };

    double lo = 0, hi = max(m, n);
    for (int i = 0; i < 50; i++) {
        double mid = (lo + hi) / 2;

        if (canPass(mid)) lo = mid;
        else hi = mid;
    }

    cout << lo / 2;

    return 0;
}
