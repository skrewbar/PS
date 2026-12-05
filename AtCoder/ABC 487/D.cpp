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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> S(N), T(M);
    for (auto &[r, c] : S) cin >> r >> c;
    for (auto &[r, c] : T) cin >> r >> c;

    sort(all(S)), sort(all(T));

    set<pair<int, int>> black;

    int roff = T[0].first - S[0].first;
    int coff = T[0].second - S[0].second;
    for (auto &[r, c] : S) {
        black.emplace(r + roff, c + coff);
    }

    roff = T.back().first - S.back().first;
    coff = T.back().second - S.back().second;
    for (auto &[r, c] : S) {
        black.emplace(r + roff, c + coff);
    }

    for (auto p : T) {
        if (not black.contains(p)) {
            cout << -1;
            return 0;
        }
        black.erase(p);
    }
    if (not black.empty()) {
        cout << -1;
        return 0;
    }

    cout << 2 << '\n';
    cout << format("{} {}\n", T[0].first - S[0].first, T[0].second - S[0].second);
    cout << format("{} {}\n", T.back().first - S.back().first, T.back().second - S.back().second);

    return 0;
}
