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

void solve() {
    ll N, x, y;
    cin >> N >> x >> y;

    bool swapped = false;
    if (x > y) {
        swapped = true;
        swap(x, y);
    }

    ll lo = 0, hi = N;
    while (lo < hi) {
        ll mid = (lo + hi) / 2;

        ll l = mid;
        ll r = N - mid * x / y;

        if (r - l >= 1) lo = mid + 1;
        else hi = mid;
    }
    lo--;

    map<ll, ll> love;

    ll l = lo;
    love[l] = x;

    ll r = N - lo * x / y;
    love[r] = y - lo * x % y;
    love[r - 1] += lo * x % y;

    while (r - l > 1) {
        if (love[l] <= love[r]) {
            // love[l] -= love[l];
            love[l + 1] += love[l];

            love[r] -= love[l];
            love[r - 1] += love[l];

            love.erase(l++);
            if (love[r] == 0) love.erase(r--);
        } else {
            love[l] -= love[r];
            love[l + 1] += love[r];

            // love[r] -= love[r];
            love[r - 1] += love[r];

            if (love[l] == 0) love.erase(l++);
            love.erase(r--);
        }
    }

    cout << love.size() << '\n';
    vector<pair<ll, ll>> ans;
    for (auto &[k, L] : love) {
        ll i = (swapped ? N - k : k);
        ans.emplace_back(i, L);
    }
    sort(all(ans));

    for (auto [i, L] : ans) cout << format("{} {}\n", i, L);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    while (Q--) solve();

    return 0;
}
