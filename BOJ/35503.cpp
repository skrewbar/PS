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

ll probCnt[1 << 22];
ll learnable[1 << 22];
ll dp[22][1 << 22];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    for (int i = 0; i < N; i++) {
        string s;
        cin >> s;

        int req = 0;

        for (int j = 0; j < K; j++) {
            if (s[j] == '1') req |= (1 << j);
        }

        probCnt[req]++;
    }
    for (int i = 0; i < K; i++) {
        for (int s = 0; s < (1 << K); s++) {
            if (s & (1 << i)) probCnt[s] += probCnt[s ^ (1 << i)];
        }
    }

    for (int i = 0; i < K; i++) {
        int M;
        cin >> M;

        if (M == 0) learnable[0] |= 1 << i;

        for (int j = 0; j < M; j++) {
            int C;
            cin >> C;

            int req = 0;

            for (int k = 0; k < C; k++) {
                int tag;
                cin >> tag;
                tag--;

                req |= 1 << tag;
            }

            learnable[req] |= 1 << i;
        }
    }
    for (int i = 0; i < K; i++) {
        for (int s = 0; s < (1 << K); s++) {
            if (s & (1 << i)) learnable[s] |= learnable[s ^ (1 << i)];
        }
    }

    fill(&dp[0][0], &dp[K][1 << K], -1);

    dp[0][0] = probCnt[0];
    for (int j = 0; j < K; j++) {
        if (learnable[0] & (1 << j))
            maximize(dp[1][1 << j], dp[0][0] + probCnt[1 << j]);
    }

    for (int i = 1; i < K; i++) {
        int s = (1 << i) - 1;

        auto nextSet = [&](int s) {
            int c = s & -s;
            int r = s + c;
            return (((s ^ r) >> 2) / c) | r;
        };

        for (; s < (1 << K); s = nextSet(s)) {
            if (dp[i][s] == -1) continue;

            int l = learnable[s];
            for (int j = 0; j < K; j++) {
                if (~s & (1 << j) and l & (1 << j))
                    maximize(dp[i + 1][s | (1 << j)],
                             dp[i][s] + probCnt[s | (1 << j)]);
            }
        }
    }

    ll ans = dp[0][0];
    for (int i = 1; i <= K; i++) {
        for (int s = (1 << i) - 1; s < (1 << K);) {
            maximize(ans, dp[i][s]);

            int c = s & -s;
            int r = s + c;
            s = (((s ^ r) >> 2) / r) | r;
        }
    }

    cout << ans;

    return 0;
}
