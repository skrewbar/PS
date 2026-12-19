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

int a[1010][1010];
bool pushed[1010][1010];

int dr[] = {1, -1, 0, 0};
int dc[] = {0, 0, 1, -1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            cin >> a[i][j];
        }
    }

    priority_queue<tuple<int, int, int>> pq;
    for (int i = 1; i <= N; i++) {
        pq.emplace(a[i][1], i, 1);
        pushed[i][1] = true;
        if (M != 1) {
            pq.emplace(a[i][M], i, M);
            pushed[i][M] = true;
        }
    }
    for (int j = 2; j <= M - 1; j++) {
        pq.emplace(a[1][j], 1, j);
        pushed[1][j] = true;
        if (N != 1) {
            pq.emplace(a[N][j], N, j);
            pushed[N][j] = true;
        }
    }

    int K;
    cin >> K;
    while (K--) {
        auto [_, r, c] = pq.top();
        pq.pop();

        cout << r << ' ' << c << '\n';

        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k];
            int nc = c + dc[k];

            if (not (1 <= nr and nr <= N and 1 <= nc and nc <= M)) continue;
            if (pushed[nr][nc]) continue;

            pushed[nr][nc] = true;
            pq.emplace(a[nr][nc], nr, nc);
        }
    }

    return 0;
}
