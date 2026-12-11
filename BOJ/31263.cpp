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

int dp[5050];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    string S;
    cin >> S;
    S = '#' + S;

    for (int i = 1; i <= N; i++) {
        dp[i] = N;

        for (int j = max(1, i - 2); j <= i; j++) {
            if (S[j] == '0') continue;

            int day = 0;
            for (int k = j; k <= i; k++) {
                day *= 10;
                day += S[k] - '0';
            }
            if (day > 641) continue;

            minimize(dp[i], dp[j - 1] + 1);
        }
    }

    cout << dp[N];

    return 0;
}
