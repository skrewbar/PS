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

constexpr int INF = 1e9;
int A[555][555];
int dist[555][555];

int dx[] = {1, -1, 0, 0};
int dy[] = {0, 0, 1, -1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++) cin >> A[i][j];
    }

    queue<pair<int, int>> q;
    q.emplace(1, 1);
    fill(&dist[0][0], &dist[N][N] + 1, INF);
    dist[1][1] = 1;

    int ans = INF;
    while (not q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        int parity = (r + c) % 2;

        if (r == N and c == N) minimize(ans, dist[r][c]);

        for (int k = 0; k < 4; k++) {
            int nr = r + dx[k];
            int nc = c + dy[k];

            if (nr < 1 or N < nr or nc < 1 or N < nc) continue;
            if (dist[nr][nc] != INF) continue;
            if ((parity == 0 and A[r][c] <= A[nr][nc]) or (parity == 1 and A[r][c] >= A[nr][nc])) continue;

            dist[nr][nc] = dist[r][c] + 1;
            q.emplace(nr, nc);
        }
    }

    if (ans == INF) cout << -1;
    else cout << ans;

    return 0;
}
