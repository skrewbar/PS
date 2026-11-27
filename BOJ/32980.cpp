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

constexpr string_view trashTypes = "PCVSGFO";
bool canRecycle[256];
void buildTtoi() {
    for (int i = 0; i < trashTypes.size(); i++)
        canRecycle[trashTypes[i]] = true;
}
int cost[256];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    buildTtoi();

    int N;
    cin >> N;

    vector<string> trashes(N);
    for (int i = 0; i < N; i++) cin >> trashes[i];

    for (int i = 0; i < trashTypes.size(); i++) cin >> cost[trashTypes[i]];

    ll ans = 0;
    for (int i = 0; i < N; i++) {
        bool general = false;

        for (char c : trashes[i]) {
            if (not canRecycle[c] or trashes[i][0] != c) {
                general = true;
                break;
            }
        }

        ll c = cost['O'];
        if (not general) minimize(c, cost[trashes[i][0]]);

        ans += trashes[i].size() * c;
    }

    cout << ans;

    return 0;
}
