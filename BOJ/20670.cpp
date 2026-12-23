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

int sign(ll x) { return (x > 0) - (x < 0); }

struct Point {
    ll x, y;

    Point operator+(Point p) const { return {x + p.x, y + p.y}; }
    Point operator-(Point p) const { return {x - p.x, y - p.y}; }
    auto operator<=>(const Point &) const = default;

    ll operator*(Point p) const { return x * p.x + y * p.y; }
    ll operator^(Point p) const { return x * p.y - y * p.x; }
    ll norm2() const { return *this * *this; }
};
int ccw(Point a, Point b, Point c) { return sign((b - a) ^ (c - a)); }

bool contains(const vector<Point> &poly, Point p) {
    if (ccw(poly[0], poly[1], p) < 0) return false;
    if (ccw(poly[0], poly.back(), p) > 0) return false;

    int lo = 1, hi = poly.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;

        if (ccw(poly[0], poly[mid], p) > 0) lo = mid + 1;
        else hi = mid;
    }

    return ccw(poly[lo - 1], p, poly[lo]) < 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<Point> A(N);
    for (auto &[x, y] : A) cin >> x >> y;

    vector<Point> B(M);
    for (auto &[x, y] : B) cin >> x >> y;

    int cnt = 0;
    while (K--) {
        int x, y;
        cin >> x >> y;

        if (not contains(A, {x, y}) or contains(B, {x, y})) cnt++;
    }

    if (cnt == 0) cout << "YES";
    else cout << cnt;

    return 0;
}
