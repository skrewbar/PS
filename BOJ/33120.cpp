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

    ll N, D, S;
    cin >> N >> D >> S;

    ll mx = D / S * 2 * S;
    if (N < mx) mx = N / (2 * S) * 2 * S;

    ll ans = max(mx, S);

    ll cand = ans + S;
    if (N < cand) {
        cout << ans;
        return 0;
    }

    for (ll i = 1; i <= cand / S / i+1; i++) {
        if ((cand / S) % i != 0) continue;
        assert(i * S <= N);

        ll j = cand / S / i;

        // cout << format("{} {}\n", i, j);
        // cout << format("{} {}\n", i*S, (i*j - j) * S);

        assert(i*j*S == cand);

        if (i * S <= D and (i * j - i) * S <= D) {
            cout << cand;
            return 0;
        }

        if (j * S <= D and (i * j - j) * S <= D) {
            cout << cand;
            return 0;
        }
    }

    cout << ans;

    return 0;
}
