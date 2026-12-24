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
#define local_only
#else
#define local_only if constexpr (true) {} else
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

template <typename T>
int sign(T x) {
    return (x > 0) - (x < 0);
}

struct Point {
    double x, y;

    Point operator-(Point p) const { return {x - p.x, y - p.y}; }

    double operator*(Point p) const { return x * p.x + y * p.y; }
    double operator^(Point p) const { return x * p.y - y * p.x; }
    double norm2() const { return *this * *this; }
};

int n, m;
vector<vector<Point>> islands;
vector<array<tuple<int, int, int>, 2>> paths;

double calcAngle(array<tuple<int, int, int>, 2> path, Point p) {
    auto [x1, y1, z1] = path[0];
    auto [x2, y2, z2] = path[1];

    Point s(x1, y1);
    Point e(x2, y2);
    Point d = e - s;

    double t = d * (p - s);
    if (t < 0 or t > d.norm2()) {
        return 180;
    }

    double h = abs(d ^ (p - s)) / sqrt(d.norm2());
    double z = z1 + (z2 - z1) * t / d.norm2();

    return atan(h / z) * 180 / numbers::pi;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << fixed << setprecision(12);

    cin >> n >> m;

    islands.resize(n);
    for (int i = 0; i < n; i++) {
        int ni;
        cin >> ni;
        while (ni--) {
            int x, y;
            cin >> x >> y;
            islands[i].emplace_back(x, y);
        }
    }

    paths.resize(m);
    for (int i = 0; i < m; i++) {
        for (auto &[x, y, z] : paths[i]) cin >> x >> y >> z;
    }

    double ans = 0;
    for (int i = 0; i < n; i++) {
        double minAngle = 180;

        for (int j = 0; j < m; j++) {
            double maxAngle = 0;

            for (Point p : islands[i]) {
                maximize(maxAngle, calcAngle(paths[j], p));
            }

            if (maxAngle > 90) continue;
            minimize(minAngle, maxAngle);
        }

        if (minAngle > 90) {
            cout << "impossible";
            return 0;
        }

        maximize(ans, minAngle);
    }

    cout << ans;

    return 0;
}
