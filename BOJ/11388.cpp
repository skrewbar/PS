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

ll prefix[1010101];
ll wPrefix[1010101];

struct Line {
    ll a, b, e;

    ll eval(ll x) { return a * x + b; }

    bool operator<(const Line &l) const { return e < l.e; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    for (int i = 1; i <= N; i++) {
        ll score;
        cin >> score;

        prefix[i] = prefix[i - 1] + score;
        wPrefix[i] = wPrefix[i - 1] + i * score;
    }

    vector<Line> lines;
    auto pushLine = [&](Line l) {
        while (not lines.empty()) {
            Line back = lines.back();
            l.e = (back.b - l.b) / (l.a - back.a);

            if (l.e < back.e) {
                lines.pop_back();
                continue;
            }
            break;
        }

        lines.push_back(l);
    };
    pushLine(Line(0, 0, -1e15));
    pushLine(Line(1, 0));

    ll prefDp = 0;
    for (int i = 2; i <= N + 1; i++) {
        ll x = -prefix[i - 1];

        Line l = *(lower_bound(all(lines), Line(0, 0, x)) - 1);

        ll dp = l.eval(x) + wPrefix[i - 1];
        maximize(prefDp, dp);

        pushLine(Line(i, prefDp - wPrefix[i] + i * prefix[i]));
    }

    cout << prefDp;

    return 0;
}
