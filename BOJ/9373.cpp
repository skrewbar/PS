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

    DisjointSet(int n) : parent(n, -1) {}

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

    bool isConnected(int u, int v) { return findParent(u) == findParent(v); }
};

template <typename T>
T square(T x) {
    return x * x;
}

struct Sensor {
    ll x, y, r;

    double dist(const Sensor &s) const {
        return sqrt(square(s.x - x) + square(s.y - y));
    }
};

void solve() {
    int w;
    cin >> w;

    int n;
    cin >> n;

    int left = n, right = n + 1;

    vector<Sensor> sensors(n);

    for (auto &[x, y, r] : sensors) { cin >> x >> y >> r; }

    auto canPass = [&](double radius) {
        double dia = radius * 2;

        DisjointSet ds(n + 2);

        for (int i = 0; i < n; i++) {
            if (sensors[i].x - sensors[i].r < dia) ds.unionParent(i, left);
            if (w - sensors[i].x - sensors[i].r < dia) ds.unionParent(i, right);

            for (int j = i + 1; j < n; j++) {
                if (sensors[i].dist(sensors[j]) - sensors[i].r - sensors[j].r <
                    dia)
                    ds.unionParent(i, j);
            }
        }

        return not ds.isConnected(left, right);
    };

    double lo = 0, hi = (double)w / 2;
    for (int i = 0; i < 50; i++) {
        double mid = (lo + hi) / 2;

        if (canPass(mid)) lo = mid;
        else hi = mid;
    }

    cout << lo << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << fixed << setprecision(12);

    int T;
    cin >> T;

    while (T--) solve();

    return 0;
}
