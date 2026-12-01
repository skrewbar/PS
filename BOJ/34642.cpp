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

struct Person {
    int id;
    ll p, w, c;

    bool operator<(const Person &per) const {
        return w * per.c < per.w * c;
    }

    ll getTorque() const { return p * w; }
};

template <typename T>
int sign(T x) {
    return (x > 0) - (x < 0);
}

list<Person> people;
using ListIter = list<Person>::iterator;
ListIter itoi[202020];
bool removed[202020];
int nextId;

ll torqueSum = 0;

priority_queue<Person> pq;

Person merge(Person from, Person to) {
    ListIter it = itoi[from.id];
    removed[from.id] = removed[to.id] = true;
    people.erase(itoi[to.id]);

    from.id = nextId++;
    from.p = to.p;
    from.w += to.w;
    from.c += to.c;

    itoi[from.id] = it;

    *it = from;
    pq.push(from);

    return from;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << fixed << setprecision(12);

    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        Person p = Person(i, 0, 0, 1);
        cin >> p.p >> p.w;

        torqueSum += p.getTorque();

        people.push_back(p);
        pq.push(p);
        itoi[p.id] = prev(people.end(), 1);
    }
    nextId = n;

    ll intAns = 0;
    double floatAns = 0;
    while (true) {
        Person p = pq.top();
        pq.pop();
        if (removed[p.id]) continue;

        ListIter pIt = itoi[p.id];
        ListIter nxtIt;
        bool valid = true;

        if (torqueSum > 0) {
            if (pIt == people.begin()) valid = false;
            else nxtIt = prev(pIt, 1);
        } else {
            nxtIt = next(pIt, 1);
            if (nxtIt == people.end()) valid = false;
        }

        if (not valid) {
            // torqueSum - delta * p.w * p.c == 0
            // delta == torqueSum / p.w / p.c;
            floatAns += abs((double)torqueSum / p.w) * p.c;
            break;
        }

        if (valid and sign(torqueSum) == sign(torqueSum - p.getTorque() +
                                              nxtIt->p * p.w)) {
            intAns += abs(p.p - nxtIt->p) * p.c;

            torqueSum -= p.getTorque();
            torqueSum -= nxtIt->getTorque();

            Person m = merge(p, *nxtIt);

            torqueSum += m.getTorque();
            continue;
        }

        floatAns += abs((double)torqueSum / p.w) * p.c;
        break;
    }

    cout << intAns + floatAns;

    return 0;
}
