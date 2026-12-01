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

random_device rd;
mt19937 gen(rd());

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll w, h;
    cin >> w >> h;

    vector<int> order(w);
    iota(all(order), 1);
    shuffle(all(order), gen);

    int q = 0;
    int tallest = 1;
    ll maxHeight = 0;
    for (int c : order) {
        q++;
        assert(q <= 12'000);

        cout << format("? {} {}", c, maxHeight + 1) << endl;

        string res;
        cin >> res;

        if (res == "sky") continue;

        ll lo = maxHeight + 2, hi = h + 1;
        while (lo < hi) {
            ll mid = (lo + hi) / 2;

            q++;
            assert(q <= 12'000);

            cout << format("? {} {}", c, mid) << endl;
            cin >> res;

            if (res == "sky") hi = mid;
            else lo = mid + 1;
        }

        maxHeight = lo - 1;
        tallest = c;

        if (maxHeight == h) break;
    }
    assert(tallest != -1);

    cout << format("! {} {}", tallest, maxHeight) << endl;

    return 0;
}
