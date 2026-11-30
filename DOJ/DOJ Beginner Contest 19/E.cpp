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

constexpr ll MOD = 1e9 + 7;
ll power(ll base, ll exp) {
    ll ret = 1;

    while (exp) {
        if (exp & 1) ret = ret * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }

    return ret;
}

ll fact[202020], invfact[202020];
ll comb(ll n, ll r) {
    return fact[n] * invfact[n - r] % MOD * invfact[r] % MOD;
}

void solve() {
    int N, K;
    cin >> N >> K;

    vector<int> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    sort(1 + all(A));

    int mid = N / 2 + 1;
    ll ans = 0;
    for (int i = 0; i <= K / 2; i++) {
        if (A[mid] != A[mid - i] and A[mid] != A[mid + i]) break;

        ll L = K / 2 - i;
        ll R = K / 2 + i;

        ll cases = comb(N / 2 - i, L) * comb(N / 2 + i, R) % MOD;

        if (A[mid] == A[mid - i])
            ans += cases;
        if (i != 0 and A[mid] == A[mid + i])
            ans += cases;

        ans %= MOD;
    }

    ans *= power(comb(N, K), MOD - 2);
    ans %= MOD;

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    invfact[0] = 1;
    for (int i = 1; i <= 200'000; i++) {
        fact[i] = fact[i - 1] * i % MOD;
        invfact[i] = power(fact[i], MOD - 2);
    }

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
