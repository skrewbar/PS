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

template <typename T, typename Container = vector<T>,
          typename Compare = less<T>>
struct ErasablePriorityQueue {
    priority_queue<T, Container, Compare> base, erased;

    void normalize() {
        while (not base.empty() and not erased.empty() and
               base.top() == erased.top()) {
            base.pop();
            erased.pop();
        }
    }

    ErasablePriorityQueue() = default;

    bool empty() { return base.empty(); }
    const T &top() const { return base.top(); }

    void push(T x) { base.push(move(x)); }

    void pop() {
        base.pop();
        normalize();
    }

    void erase(T x) {
        erased.push(move(x));
        normalize();
    }
};

ll C[4][202020];
ll capacity[4];

// for flow graph
set<pair<ll, int>> sole[4];      // sole[X]: i -> X
set<pair<ll, int>> pairs[4][4];  // pairs[X][Y]: i -/> Y, i -> X
bool contains[4][202020];        // contains[X][i]: i in X

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    for (int X = 1; X <= 3; X++) capacity[X] = N - K;

    ll ans = 0;
    for (int X = 1; X <= 3; X++) {
        for (int i = 1; i <= N; i++) {
            int a;
            cin >> a;

            C[X][i] = a;
            sole[X].emplace(a, i);
            ans += a;
        }
    }

    auto connect = [&](int i, int X) {
        contains[X][i] = true;
        capacity[X]--;

        auto it = sole[X].find({C[X][i], i});
        assert(it != sole[X].end());
        sole[X].erase(it);

        for (int Y = 1; Y <= 3; Y++) {
            if (X == Y) continue;

            if (contains[Y][i]) {
                pairs[Y][X].erase({C[X][i] - C[Y][i], i});
            } else if (capacity[Y]) {
                pairs[Y][X].insert({C[Y][i] - C[X][i], i});
            }
        }

        if (capacity[X]) return;
        for (int Y = 1; Y <= 3; Y++) {
            for (int j = 1; j <= N; j++) {
                if (contains[Y][j]) pairs[X][Y].erase({C[X][i] - C[Y][i], i});
            }
        }
    };
    auto disconnect = [&](int i, int X) {

    };

    for (int f = 0; f < 2 * N; f++) {
        auto calc = [&](int X, int Y, int Z) {
            ll cost = sole[X].rbegin()->first;

            if (not pairs[Y][X].empty()) cost += pairs[Y][X].rbegin()->first;
            if (not pairs[Z][Y].empty()) cost += pairs[Z][Y].rbegin()->first;

            return cost;
        };

        pair<ll, tuple<int, int, int>> m;
        m.first = 2e9;

        for (int X = 1; X <= 3; X++) {
            if (capacity[X] == 0) continue;

            for (int Y = 1; Y <= 3; Y++) {
                if (X == Y) continue;

                int Z = 6 - X - Y;

                minimize(m, {calc(X, Y, Z), {X, Y, Z}});
            }
        }

        ans += m.first;
        auto [X, Y, Z] = m.second;

        int i = sole[X].rbegin()->second;
        connect(i, X);

        sole[X].erase(prev(sole[X].end(), 1));
        if (not pairs[Y][X].empty()) {
            connect(pairs[Y][X].rbegin()->second, Y);

            pairs[Y][X].erase(prev(pairs[Y][X].end(), 1));
        }
        if (not pairs[Z][Y].empty())
            pairs[Z][Y].erase(prev(pairs[Z][Y].end(), 1));
    }

    return 0;
}
