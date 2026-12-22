#include <bits/stdc++.h>
#include <cassert>
using namespace std;

using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;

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

struct Trie {
    vector<array<int, 26>> nxt;
    vector<int> id;

    Trie() { newNode(); }

    int newNode() {
        nxt.push_back({});
        id.push_back(-1);
        return nxt.size() - 1;
    }

    void insert(const string& s, int _id) {
        int u = 0;
        if (id[u] < 0) id[u] = _id;

        for (char c : s) {
            int v = nxt[u][c - 'a'];
            if (!v) v = nxt[u][c - 'a'] = newNode();

            u = v;
            if (id[u] < 0) id[u] = _id;
        }
    }

    pair<int, int> findPrefix(const string& s) {
        int u = 0;

        for (int i = 0; i < s.size(); i++) {
            int v = nxt[u][s[i] - 'a'];
            if (!v) return {i, id[u]};

            u = v;
        }

        return {s.size(), id[u]};
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    Trie engP, engS;
    for (int i = 1; i <= N; i++) {
        string e;
        cin >> e;

        engP.insert(e, i);

        reverse(all(e));
        engS.insert(e, i);
    }

    int M;
    cin >> M;

    Trie japP, japS;
    for (int i = 1; i <= M; i++) {
        string j;
        cin >> j;

        japP.insert(j, i);

        reverse(all(j));
        japS.insert(j, i);
    }

    int Q;
    cin >> Q;
    while (Q--) {
        string f;
        cin >> f;

        for (char &c : f) c = tolower(c);

        string rf = f;
        reverse(all(rf));

        auto [el, i] = engP.findPrefix(f);
        auto [jl, j] = japS.findPrefix(rf);
        if (el + jl >= f.size()) {
            cout << format("engo {} {}\n", i, j);
            continue;
        }

        tie(jl, i) = japP.findPrefix(f);
        tie(el, j) = engS.findPrefix(rf);
        if (el + jl >= f.size()) {
            cout << format("nihonese {} {}\n", i, j);
            continue;
        }

        cout << "unknown\n";
    }

    return 0;
}
