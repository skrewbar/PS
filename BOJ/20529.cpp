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

int dist(const string &a, const string &b) {
    assert(a.size() == b.size());

    int ret = 0;
    for (int i = 0; i < a.size(); i++) {
        if (a[i] != b[i]) ret++;
    }

    return ret;
}

void solve() {
    int N;
    cin >> N;

    vector<string> mbtis;
    for (int i = 0; i < min(N, 16 * 3); i++) {
        string s;
        cin >> s;
        mbtis.push_back(s);
    }

    for (int i = 16 * 3; i < N; i++) {
        string s;
        cin >> s;
    }

    int n = mbtis.size();
    int ans = 12;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                minimize(ans, dist(mbtis[i], mbtis[j]) +
                                  dist(mbtis[j], mbtis[k]) +
                                  dist(mbtis[k], mbtis[i]));
            }
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
