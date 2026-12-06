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

constexpr ll MOD = 998244353;

ll power(ll base, ll exp) {
    ll ret = 1;

    while (exp) {
        if (exp & 1) ret = ret * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }

    return ret;
}

ll lcm(ll a, ll b) { return a * b / gcd(a, b); }

bool visited[1010101];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll A, B, K;
    cin >> A >> B >> K;

    ll r = 9 % A;
    visited[r] = true;

    int ALen = 1;
    while (r % A != 0) {
        r = (10 * r + 9) % A;
        ALen++;

        if (visited[r]) {
            cout << -1;
            return 0;
        }
        visited[r] = true;
    }

    fill(visited, visited + B, false);
    r = 9 % B;
    int BLen = 1;
    while (r % B != 0) {
        r = (10 * r + 9) % B;
        BLen++;

        if (visited[r]) { break; }
        visited[r] = true;
    }

    if (ALen % BLen == 0) {
        cout << -1;
        return 0;
    }

    if (r != 0) {
        cout << (power(10, ALen * K) - 1 + MOD) % MOD;
        return 0;
    }

    int t = BLen / gcd(ALen, BLen);
    K = K + (K - 1) / (t - 1);

    cout << (power(10, ALen * K) - 1 + MOD) % MOD;

    return 0;
}
