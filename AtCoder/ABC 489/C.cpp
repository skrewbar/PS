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

    int N, Q;
    cin >> N >> Q;

    vector<int> L(N), R(N);
    for (int i = 0; i < N; i++) {
        cin >> L[i] >> R[i];
    }
    sort(all(L));
    sort(all(R));

    while (Q--) {
        int S, E;
        cin >> S >> E;

        int ans = 0;
        ans += upper_bound(all(R), S) - R.begin();
        ans += L.end() - lower_bound(all(L), E);

        cout << ans << '\n';
    }

    return 0;
}
