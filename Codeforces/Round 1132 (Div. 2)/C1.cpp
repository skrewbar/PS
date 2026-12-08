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

vector<int> primes;

void solve() {
    int n;
    cin >> n;

    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;

        int p = *lower_bound(all(primes), a);
        assert(p - a <= a);
        assert(a == p or gcd(p - a, a) == 1);

        cout << p << ' ';
    }

    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    constexpr int LIMIT = 200'000;
    vector<bool> isPrime(LIMIT + 1, true);
    for (ll i = 2; i <= LIMIT; i++) {
        if (not isPrime[i]) continue;

        primes.push_back(i);
        for (ll j = i * i; j <= LIMIT; j += i) { isPrime[j] = false; }
    }

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
