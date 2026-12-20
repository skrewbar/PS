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

vector<int> adj[101010];
int order[101010];
int counter;
vector<int> bridge[101010];

int dfs(int v, int p) {
    int low = order[v] = ++counter;

    for (int c : adj[v]) {
        if (c == p) continue;

        if (order[c] == 0) {
            int cLow = dfs(c, v);
            minimize(low, cLow);

            if (cLow > order[v]) {
                bridge[v].push_back(c);
                bridge[c].push_back(v);
            }
        } else {
            minimize(low, order[c]);
        }
    }

    return low;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    for (int i = 0; i < M; i++) {
        int x, y;
        cin >> x >> y;

        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    for (int v = 1; v <= N; v++) { dfs(v, -1); }

    bool cactus = true;
    for (int v = 1; v <= N; v++) {
        int nonCut = adj[v].size() - bridge[v].size();

        if (nonCut != 0 and nonCut != 2) {
            cactus = false;
            break;
        }
    }

    cout << array{"Not cactus", "Cactus"}[cactus];

    return 0;
}
