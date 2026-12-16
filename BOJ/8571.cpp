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

ll c[1010101];
ll dp[1010101];

struct Line {
    ll m, b, s;

    ll eval(ll x) { return m * x + b; }

    bool operator<(const Line &l) const { return s < l.s; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i <= n; i++) cin >> c[i];

    vector<Line> lines;
    auto pushLine = [&](Line l) {
        while (not lines.empty()) {
            Line b = lines.back();

            ll nu = l.b - b.b;
            ll de = b.m - l.m;
            l.s = nu / de + (nu % de > 0);

            if (l.s <= b.s) {
                lines.pop_back();
                continue;
            }
            break;
        }
        lines.push_back(l);
    };
    pushLine(Line(0, 0, LLONG_MIN));

    for (int i = 1; i <= n; i++) {
        Line l = *(upper_bound(all(lines), Line(0, 0, c[i])) - 1);

        dp[i] = l.eval(c[i]) + i * c[i];

        pushLine(Line(-i, dp[i]));
    }

    cout << dp[n];

    return 0;
}
