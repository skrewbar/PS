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

ll C[4][202020];
ll generalCap[4];
ll soldierCap[202020];

// for flow graph
set<pair<ll, int>> sole[2][4];  // sole[hasXCapcityOnly][X]: i -> X
set<pair<ll, int>>
    pairs[2][4][4];  // pairs[hasYCapacityOnly][X][Y]: remove i -> X, add i -> Y
bool flowing[202020][4];

int N, K;

void insert(int i, int X) {
    pair<ll, int> p = {C[X][i], i};

    if (generalCap[X] > 0) sole[1][X].insert(p);
    sole[0][X].insert(p);
}
void erase(int i, int X) {
    pair<ll, int> p = {C[X][i], i};

    for (int c = 0; c < 2; c++) { sole[c][X].erase(p); }
}

void insert(int i, int remove, int add) {
    pair<ll, int> p = {-C[remove][i] + C[add][i], i};

    if (generalCap[add] > 0) pairs[1][remove][add].insert(p);
    pairs[0][remove][add].insert(p);
}
void erase(int i, int remove, int add) {
    pair<ll, int> p = {-C[remove][i] + C[add][i], i};

    for (int c = 0; c < 2; c++) { pairs[c][remove][add].erase(p); }
}

void pushFlow(int i, int X) {
    assert(not flowing[i][X]);
    assert(soldierCap[i] > 0);
    assert(generalCap[X] > 0);

    flowing[i][X] = true;
    soldierCap[i]--;
    generalCap[X]--;

    if (generalCap[X] == 0) sole[1][X].clear();

    erase(i, X);

   for (int Y = 1; Y <= 3; Y++) {
        if (X == Y) continue;

        if (not flowing[i][Y]) insert(i, X, Y);

        erase(i, Y, X);
        if (generalCap[X] == 0) pairs[1][Y][X].clear();
    }
}
void changeFlow(int i, int remove, int add) {
    assert(flowing[i][remove]);
    assert(not flowing[i][add]);
    assert(generalCap[remove] >= 0);
    assert(generalCap[add] >= 0);

    flowing[i][remove] = false;
    flowing[i][add] = true;
    generalCap[remove]++;
    generalCap[add]--;

    if (generalCap[add] == 0) sole[1][add].clear();

    insert(i, remove);
    erase(i, add);

    for (int Y = 1; Y <= 3; Y++) {
        if (remove == Y) continue;

        if (flowing[i][Y]) insert(i, Y, remove);
        erase(i, remove, Y);
    }
    for (int Y = 1; Y <= 3; Y++) {
        if (add == Y) continue;

        if (not flowing[i][Y]) insert(i, add, Y);

        erase(i, Y, add);
        if (generalCap[add] == 0) pairs[1][Y][add].clear();
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> K;

    for (int X = 1; X <= 3; X++) generalCap[X] = N - K;
    fill(soldierCap, soldierCap + N + 1, 2);

    ll ans = 0;
    for (int X = 1; X <= 3; X++) {
        for (int i = 1; i <= N; i++) {
            cin >> C[X][i];
            ans += C[X][i];
            insert(i, X);
        }
    }

    for (int f = 0; f < 2 * N; f++) {
        tuple<ll, int, int, int> mn;
        get<0>(mn) = LLONG_MAX;

        for (int X = 1; X <= 3; X++) {
            for (int canPush = 0; canPush < 2; canPush++) {
                auto &s = sole[canPush][X];
                while (not s.empty() and soldierCap[s.begin()->second] == 0)
                    s.erase(s.begin());
            }

            if (not sole[1][X].empty())
                minimize(mn, {sole[1][X].begin()->first, X, -1, -1});

            if (sole[0][X].empty()) continue;

            for (int Y = 1; Y <= 3; Y++) {
                if (X == Y) continue;

                if (not pairs[1][X][Y].empty()) {
                    minimize(mn, {sole[0][X].begin()->first +
                                      pairs[1][X][Y].begin()->first,
                                  X, Y, -1});
                }

                int Z = 6 - X - Y;
                if (not pairs[0][X][Y].empty() and not pairs[1][Y][Z].empty()) {
                    minimize(mn, {sole[0][X].begin()->first +
                                      pairs[0][X][Y].begin()->first +
                                      pairs[1][Y][Z].begin()->first,
                                  X, Y, Z});
                }
            }
        }

        auto [c, X, Y, Z] = mn;
        assert(X != -1);

        ans -= c;

        if (Y == -1) {
            int i = sole[1][X].begin()->second;
            pushFlow(i, X);
            continue;
        }
        if (Z == -1) {
            int i = sole[0][X].begin()->second;
            int j = pairs[1][X][Y].begin()->second;

            changeFlow(j, X, Y);
            pushFlow(i, X);
            continue;
        }

        int i = sole[0][X].begin()->second;
        int j = pairs[0][X][Y].begin()->second;
        int k = pairs[1][Y][Z].begin()->second;

        changeFlow(k, Y, Z);
        changeFlow(j, X, Y);
        pushFlow(i, X);
    }

    cout << ans;

    return 0;
}
