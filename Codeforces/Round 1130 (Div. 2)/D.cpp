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

struct Tree {
    int n;
    vector<vector<int>> adj;

    Tree() = default;
    Tree(int n) : n(n), adj(n + 1) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // return {excl, incl}
    pair<int, int> getMaxIndependentSetSize(int v = 1, int p = -1) {
        pair<int, int> ret = {0, 1};

        for (int c : adj[v]) {
            if (c == p) continue;

            pair<int, int> sizes = getMaxIndependentSetSize(c, v);
            ret.first += max(sizes.first, sizes.second);
            ret.second += sizes.first;
        }

        return ret;
    }
};

void solve() {
    int k;
    cin >> k;

    vector<Tree> trees(k + 1);
    for (int i = 1; i <= k; i++) {
        int n;
        cin >> n;

        trees[i] = Tree(n);
        for (int j = 0; j < n - 1; j++) {
            int u, v;
            cin >> u >> v;
            trees[i].addEdge(u, v);
        }
    }

    int center = 1;
    for (int i = 1; i <= k; i++) {
        if (trees[i].n != 1) {
            center = i;
            break;
        }
    }

    int target;
    if (trees[center].n == 1) target = 1;
    else {
        pair<int, int> sizes = trees[center].getMaxIndependentSetSize();
        target = (sizes.first < sizes.second ? trees[center].adj[1].front() : 1);
    }

    for (int i = 1; i <= k; i++) {
        if (i == center) continue;
        cout << format("{} {} {} 1\n", center, target, i);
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
