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

int A[202020];
bool visited[202020];
bool finished[202020];
int depth[202020];

int dfs(int v) {
    visited[v] = true;

    if (finished[A[v]]) return 0;

    if (visited[A[v]]) {
        return depth[v] - depth[A[v]] + 1;
    }

    depth[A[v]] = depth[v] + 1;
    return dfs(A[v]);
}
void finish(int v) {
    finished[v] = true;

    if (finished[A[v]]) return;
    finish(A[v]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    for (int i = 1; i <= N; i++) cin >> A[i];

    int ans = 0;
    for (int i = 1; i <= N; i++) {
        if (finished[i]) continue;
        ans += dfs(i);
        finish(i);
    }

    cout << ans;

    return 0;
}
