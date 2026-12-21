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

int a[1 << 19];

constexpr int MAX_VALUE = 60;
int dp[1 << 19][MAX_VALUE + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    for (int i = 1; i <= N; i++) cin >> a[i];

    int ans = 0;
    for (int i = N; i >= 1; i--) {
        fill(dp[i], dp[i] + MAX_VALUE + 1, N + 1);

        dp[i][a[i]] = i;
        maximize(ans, a[i]);

        for (int j = a[i] + 1; j <= MAX_VALUE; j++) {
            int k = dp[i][j - 1] + 1;
            if (k > N) break;

            dp[i][j] = dp[k][j - 1];
            if (dp[i][j] <= N) maximize(ans, j);
        }
    }

    assert(ans != 0);
    cout << ans;

    return 0;
}
