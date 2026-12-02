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
    int n;
    cin >> n;

    if (n == 1) {
        cout << "1" << '\n';
        return;
    }

    string s(n, '0');

    int q = (n + 1) / 3;
    int r = (n + 1) % 3;

    if (q % 2 == 0) {
        if (r == 0) {
            s[q - 1] = '1';
            s[2 * q - 1] = '1';
        } else {
            s[q] = '1';
            s[2 * q] = '1';
        }
    } else {
        if (r == 0) {
            s[0] = '1';
            s[q] = '1';
            s[2*q - 1] = '1';
        } else {
            s[q - 1] = '1';
            s[2 * q] = '1';
        }
    }

    cout << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
