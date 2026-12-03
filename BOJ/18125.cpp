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

string_view cat = R"DEL(|>___/|     /}
| O O |    / }
( =0= )""""  \
| ^  ____    |
|_|_/    ||__|)DEL";

string_view wink = R"DEL(|>___/|        /}
| O < |       / }
(==0==)------/ }
| ^  _____    |
|_|_/     ||__|)DEL";

int pic[111][111];
int food[111][111];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    cin >> R >> C;

    for (int i = 0; i < C; i++) {
        for (int j = 0; j < R; j++) cin >> pic[i][j];
    }

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) cin >> food[i][j];
    }

    for (int i = 0; i < C; i++) {
        for (int j = 0; j < R; j++) {
            if (pic[i][j] != food[j][C - i - 1]) {
                cout << cat;
                return 0;
            }
        }
    }

    cout << wink;

    return 0;
}
