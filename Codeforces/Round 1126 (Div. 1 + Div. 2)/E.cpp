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

int n, k;
bool isPossible(priority_queue<int> pq, int c) {
    int S = k + c*2 + n - 1;

    int split = 0;
    for (int i = 0; i < n + c; i++, S--) {
        if (pq.empty()) break;

        while (pq.top() > S) {
            int t = pq.top();
            pq.pop();
            pq.push((t + 1) / 2);
            pq.push((t + 1) / 2);
            split++;

            if (split > c) return false;
        }

        pq.pop();
    }

    assert(pq.empty());

    return true;
}

void solve() {
    cin >> n >> k;

    priority_queue<int> pq;
    for (int i = 1; i <= n; i++) {
        int a;
        cin >> a;
        pq.push(a);
    }

    int lo = 0, hi = 20 * n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;

        if (isPossible(pq, mid)) hi = mid;
        else lo = mid + 1;
    }

    cout << 2*lo + n << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) solve();

    return 0;
}
