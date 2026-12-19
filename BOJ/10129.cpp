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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> d(n + 1);
    for (int i = 1; i <= n; i++) cin >> d[i];

    vector<int> dp(n + 1);
    deque<int> dq;

    int q;
    cin >> q;
    while (q--) {
        int k;
        cin >> k;

        fill(all(dp), 0);
        dq.clear();
        dq.push_back(1);

        for (int i = 2; i <= n; i++) {
            while (i - dq.front() > k) dq.pop_front();
            int j = dq.front();
            dp[i] = dp[j] + (d[j] <= d[i]);

            while (not dq.empty()) {
                j = dq.back();

                if (d[j] > d[i] and dp[j] > dp[i]) dq.pop_back();
                else if (d[j] <= d[i] and dp[j] >= dp[i]) dq.pop_back();
                else break;
            }
            dq.push_back(i);
        }

        cout << dp[n] << '\n';
    }
}
