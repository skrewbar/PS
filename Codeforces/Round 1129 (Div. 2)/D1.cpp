#include <bits/stdc++.h>
#include <cassert>
using namespace std;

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

constexpr ll MOD = 998244353;

ll smallF[] = {0, 1, 3, 2};
ll f(ll x) {
    if (x <= 3) return smallF[x];

    if (has_single_bit((ull)x + 1)) { return bit_width((ull)x); }

    ll msb = bit_width((ull)x);
    ll flr = bit_floor((ull)x);

    return min(f(x - flr + 2) + msb, msb + (flr * 2 - 1) - x) % MOD;
}

void solve() {
    ll l, r;
    cin >> l >> r;

    ll ans = 0;
    for (ll x = l; x <= r; x++) ans += f(x);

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
