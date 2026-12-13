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

set<tuple<int, int, int>> mergeTime;
set<pair<ll, int>> dandelion;  // {pos, id}

ll lSum[202020], rSum[202020], lrSum[202020];

ll pos[202020], l[202020], r[202020], updateTime[202020];
bool merged[202020];
void update(int id, int q) {
    l[id] -= lSum[q] - lSum[updateTime[id]];
    r[id] += rSum[q] - rSum[updateTime[id]];

    updateTime[id] = q;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    dandelion.insert({0, 0});
    ll ans = 1;
    for (int q = 1; q <= N; q++) {
        auto merge = [&](int from, int to) {
            update(to, q);
            update(from, q);

            minimize(l[to], l[from]);
            maximize(r[to], r[from]);
            updateTime[to] = q;

            merged[from] = true;
        };

        auto addMergeTime = [&](int i) {
            update(i, q);

            auto right = dandelion.upper_bound({pos[i], 0});

            if (right != dandelion.begin()) {
                auto left = prev(right, 1);
                int j = left->second;
                update(j, q);

                ll d = l[i] - r[j] - 1;
                assert(d >= 0);
                mergeTime.emplace(lrSum[q] + d, j, i);
            }
            if (right != dandelion.end()) {
                int j = right->second;
                update(j, q);

                ll d = l[j] - r[i] - 1;
                assert(d >= 0);
                mergeTime.emplace(lrSum[q] + d, i, j);
            }
        };
        auto removeMergeTime = [&](int i) {
            update(i, q);

            auto right = dandelion.upper_bound({pos[i], 0});

            if (right != dandelion.begin()) {
                auto left = prev(right, 1);

                int j = left->second;
                update(j, q);

                ll d = l[i] - r[j] - 1;
                assert(d >= 0);
                mergeTime.erase({lrSum[q] + d, j, i});
            }
            if (right != dandelion.end()) {
                int j = right->second;
                update(j, q);

                ll d = l[j] - r[i] - 1;
                assert(d >= 0);
                mergeTime.erase({lrSum[q] + d, i, j});
            }
        };

        char cmd;
        cin >> cmd;

        lSum[q] += lSum[q - 1];
        rSum[q] += rSum[q - 1];
        lrSum[q] += lrSum[q - 1];

        if (cmd == 'L') {
            lSum[q]++;
            lrSum[q]++;

            ans += dandelion.size();
        } else if (cmd == 'R') {
            rSum[q]++;
            lrSum[q]++;

            ans += dandelion.size();
        } else if (cmd == 'C') {
            ll x;
            cin >> x;

            auto right = dandelion.upper_bound({x, 0});

            if (right != dandelion.begin()) {
                auto left = prev(right, 1);
                int id = left->second;
                update(id, q);
                if (x <= r[id]) continue;
            }
            if (right != dandelion.end()) {
                int id = right->second;
                update(id, q);
                if (l[id] <= x) continue;
            }

            pos[q] = l[q] = r[q] = x;
            updateTime[q] = q;

            addMergeTime(q);
            dandelion.insert({x, q});
            ans++;
        } else {
            cout << ans << '\n';
        }

        if (not mergeTime.empty()) assert(get<0>(*mergeTime.begin()) >= lrSum[q]);
        while (not mergeTime.empty() and get<0>(*mergeTime.begin()) == lrSum[q]) {
            auto [_, i, j] = *mergeTime.begin();
            mergeTime.erase(mergeTime.begin());
            if (merged[i] or merged[j]) continue;

            dandelion.erase({pos[i], i});
            dandelion.erase({pos[j], j});

            removeMergeTime(i);
            removeMergeTime(j);

            merge(j, i);
            addMergeTime(i);
            dandelion.insert({pos[i], i});
        }
    }

    return 0;
}
