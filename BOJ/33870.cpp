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

int A[111];
int last[111];
bool tangle[111];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    for (int i = 1; i <= N; i++) cin >> A[i];

    for (int i = 1; i <= M; i++) {
        int b;
        cin >> b;

        if (i - last[b] > A[b]) tangle[b] = true;
        if (last[b] == i - 1) tangle[b] = false;

        last[b] = i;
    }

    int ans = 0;
    for (int i = 1; i <= N; i++) {
        if (M + 1 - last[i] > A[i] or tangle[i]) ans++;
    }

    cout << ans;

    return 0;
}
