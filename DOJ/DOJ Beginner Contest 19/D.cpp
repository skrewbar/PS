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

int A[202020];
vector<int> adj[202020];
int dist[202020];

void solve() {
    int N, M, K;
    cin >> N >> M >> K;

    fill(A + 1, A + N + 1, 0);
    fill(adj + 1, adj + N + 1, vector<int>());
    fill(dist + 1, dist + N + 1, -1);

    for (int i = 1; i <= N; i++) cin >> A[i];

    for (int i = 0; i < M; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    if (A[1] != 0) {
        cout << -1 << '\n';
        return;
    }

    queue<int> q;
    q.emplace(1);
    dist[1] = 0;

    while (not q.empty()) {
        int cur = q.front();
        q.pop();

        for (int nxt : adj[cur]) {
            if (dist[nxt] != -1 or A[nxt] != (dist[cur] + 1) % K) continue;
            dist[nxt] = dist[cur] + 1;
            q.push(nxt);
        }
    }

    cout << dist[N] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
