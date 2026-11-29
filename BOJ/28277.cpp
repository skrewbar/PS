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

set<int> S[505050];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    for (int i = 1; i <= N; i++) {
        int n;
        cin >> n;

        while (n--) {
            int s;
            cin >> s;
            S[i].insert(s);
        }
    }

    while (Q--) {
        int t;
        cin >> t;

        if (t == 1) {
            int a, b;
            cin >> a >> b;

            bool swapped = false;
            if (S[a].size() < S[b].size()) {
                swapped = true;
                swap(a, b);
            }

            for (int e : S[b]) S[a].insert(e);

            if (swapped) {
                swap(a, b);
                swap(S[a], S[b]);
            }
            S[b].clear();
        } else {
            int a;
            cin >> a;

            cout << S[a].size() << '\n';
        }
    }

    return 0;
}
