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

int power(int base, int exp) {
    int ret = 1;

    for (int i = 0; i < exp; i++) {
        if (ret > INT_MAX / base) return INT_MAX;
        ret *= base;
    }

    return ret;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int A, B, N;
    cin >> A >> B >> N;

    ll ans = 0;
    for (int k = 2; k <= (A + B) / 2; k++) {
        int lo = max(A, 2 * k);

        ans += (A + B) / k;
        ans -= (lo - 1) / k;
    }

    for (int k = 2, p = power(k, N); p <= A + B; k++, p = power(k, N)) {
        ans -= (A + B) / p;
        ans += (A - 1) / p;
    }

    cout << ans;

    return 0;
}
