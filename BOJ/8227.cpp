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

struct Item {
    int c, a, b;
} items[1010];

struct Plan {
    int id, m, k, s;
} plans[1010101];
bool ans[1010101];

constexpr int maxK = 100'000;
int dp[101010];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        auto &[c, a, b] = items[i];
        cin >> c >> a >> b;
    }
    sort(items, items + n, by(a));

    int p;
    cin >> p;

    for (int i = 0; i < p; i++) {
        auto &[id, m, k, s] = plans[i];
        id = i;
        cin >> m >> k >> s;
    }
    sort(plans, plans + p, by(m));

    memset(dp, -1, sizeof(dp));
    dp[0] = 2e9;

    int front = 0;
    for (int i = 0; i < p; i++) {
        auto &[id, m, k, s] = plans[i];
        while (front < n and items[front].a <= m) {
            Item item = items[front++];

            for (int v = maxK; v >= item.c; v--) {
                if (dp[v - item.c] == -1) continue;

                int minB = min(item.b, dp[v - item.c]);
                maximize(dp[v], minB);
            }
        }

        if (m + s < dp[k]) ans[id] = true;
    }

    for (int i = 0; i < p; i++) { cout << array{"NIE", "TAK"}[ans[i]] << '\n'; }

    return 0;
}
