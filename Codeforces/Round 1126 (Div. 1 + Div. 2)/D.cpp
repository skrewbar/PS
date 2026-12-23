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
#define local_only
#else
#define local_only if constexpr (true) {} else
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

ll size(pair<ll, ll> rng) { return rng.second - rng.first + 1; }
bool contains(pair<ll, ll> rng, ll x) {
    return rng.first <= x and x <= rng.second;
}
constexpr ll INF = 1e18, LIM = 1e16;

void solve() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<pair<ll, ll>> rngs(n);
    for (auto &[l, r] : rngs) cin >> l >> r;
    rngs.emplace_back(INF, INF);

    ll infected = 0;
    int i = 0, j = -1;
    ll l = 1, r = m;
    while (j + 1 < n and rngs[j + 1].first <= r) {
        j++;
        infected += min(m - rngs[j].first + 1, size(rngs[j]));
    }
    if (j == -1) j = 0;
    else if (rngs[j].second < r + 1) j++;

    ll ans = -1;
    while (l <= LIM) {
        assert(i - 1 < 0 or rngs[i - 1].second < l);
        assert(l <= rngs[i].second);
        assert(j - 1 < 0 or rngs[j - 1].second < r + 1);
        assert(r + 1 <= rngs[j].second);

        ll lOffset;
        if (l < rngs[i].first) lOffset = rngs[i].first - l;
        else lOffset = rngs[i].second + 1 - l;

        ll rOffset;
        if (r < rngs[j].first - 1) rOffset = rngs[j].first - 1 - r;
        else rOffset = rngs[j].second - r;

        ll offset = min(lOffset, rOffset);
        int delta = contains(rngs[j], r + 1) - contains(rngs[i], l);

        if (delta != 0) {
            auto [lo, hi] = minmax({infected, infected + delta * offset});
            if (lo <= k and k <= hi) {
                ans = l + abs(infected - k);
                break;
            }
        }

        l += offset, r += offset;
        infected += delta * offset;
        if (rngs[i].second < l) i++;
        if (rngs[j].second < r + 1) j++;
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
