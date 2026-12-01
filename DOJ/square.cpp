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

int spf[1010101];

int A[1010101];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    iota(spf, spf + 1'000'101, 0);
    for (int i = 2; i <= 1'000'000 / i; i++) {
        if (spf[i] != i) continue;

        for (int j = i * i; j <= 1'000'000; j += i) {
            if (spf[j] == j) spf[j] = i;
        }
    }

    int N;
    cin >> N;

    for (int i = 1; i <= N; i++) cin >> A[i];

    map<int, vector<int>> odds;
    for (int i = 1; i <= N; i++) {
        int a = A[i];

        vector<int> factor;

        while (spf[a] > 1) {
            if (not factor.empty() and factor.back() == spf[a]) factor.pop_back();
            else factor.push_back(spf[a]);

            a /= spf[a];
        }

        for (int f : factor) a *= f;
        odds[a].push_back(A[i]);
    }

    int maxLen = 0;
    int ansKey = -1;
    for (auto &[k, v] : odds) {
        sort(all(v));
        if (maximize(maxLen, v.size())) ansKey = k;
    }
    assert(maxLen > 0);
    assert(ansKey != -1);
    assert(odds[ansKey].size() == maxLen);

    for (auto &[k, v] : odds) {
        if (v.size() < maxLen) continue;

        if (v.front() < odds[ansKey].front()) ansKey = k;
    }

    cout << maxLen << '\n';
    for (int i : odds[ansKey]) cout << i << ' ';

    return 0;
}
