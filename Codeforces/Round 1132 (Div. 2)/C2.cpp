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

vector<ll> primes;

void solve() {
    ll a, b;
    cin >> a >> b;

    if (a == b) {
        cout << 0 << '\n';
        return;
    }

    if (gcd(a, b) == 1) {
        cout << 1 << '\n';
        cout << b - a << '\n';
        return;
    }

    ll p = *(lower_bound(all(primes), b) - 1);
    if (a < p) {
        if (b % p == 0) p = *(lower_bound(all(primes), p) - 1);

        cout << 2 << '\n';
        cout << p - a << ' ' << b - p << '\n';
        return;
    }

    vector<int> dp(b - a + 1, b);
    vector<ll> prev(b - a + 1, -1);
    auto getDp = [&](int i) -> int & { return dp[i - a]; };
    auto getPrev = [&](int i) -> ll & { return prev[i - a]; };

    getDp(a) = 0;
    for (int i = a; i <= b; i++) {
        for (int j = a; j < i; j++) {
            if (gcd(i, j) == 1 and minimize(getDp(i), getDp(j) + 1))
                getPrev(i) = j;
        }
    }

    vector<ll> ans;
    for (int i = b; i >= a; i = getPrev(i)) { ans.push_back(i); }

    cout << ans.size() - 1 << '\n';
    while (ans.size() >= 2) {
        ll back = ans.back();
        ans.pop_back();

        cout << ans.back() - back << ' ';
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    constexpr ll MX = 2e5;
    bitset<MX + 1> isPrime;
    isPrime.set();
    for (ll i = 2; i <= MX; i++) {
        if (not isPrime[i]) continue;

        primes.push_back(i);

        for (ll j = i * i; j <= MX; j += i) isPrime[j] = false;
    }

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
