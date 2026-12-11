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

tuple<int, int, int> testimonies[404040];
int lastBad[404040][13];
int lastTest[202020][13][2];
int minLastBad[404040];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, Q;
    cin >> N >> M >> Q;

    for (int i = 1; i <= N; i++) {
        auto &[s, x, v] = testimonies[i];
        cin >> s >> x >> v;

        for (int g = 1; g <= 12; g++) {
            if (g == s) lastBad[i][g] = 0;
            else lastBad[i][g] = lastTest[x][g][v ^ 1];
        }

        for (int g = 1; g <= 12; g++) {
            if (g == s) continue;
            lastTest[x][g][v] = i;
        }
    }

    int maxLastBad[13] = {};
    for (int i = 1; i <= N; i++) {
        for (int g = 1; g <= 12; g++) {
            maximize(maxLastBad[g], lastBad[i][g]);
        }

        minLastBad[i] = N + 1;
        for (int g = 1; g <= 12; g++) {
            minimize(minLastBad[i], maxLastBad[g]);
        }
        assert(minLastBad[i] != N + 1);
    }

    while (Q--) {
        int L, R;
        cin >> L >> R;

        if (L <= minLastBad[R]) cout << "Yes\n";
        else cout << "No\n";
    }

    return 0;
}
