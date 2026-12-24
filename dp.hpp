// Exact maximum of W(D) over the zig-zag (zz) and over the non-zig-zag (nz) orientations of a tree, by dynamic
// programming over partial orientations.
//
// State of an oriented rooted tree with root v:
//   a, s   number of vertices that reach v (v included) and the sum of their distances to v
//   b, t   number of vertices reached from v (v included) and the sum of their distances from v
//   val    W inside the rooted tree
//   fl     which kinds of paths start at v. A path has a letter (U: its edge at v points to v, D: it points away) and a
//          number of direction changes. Bits: U0 = 1, D0 = 2, U1 = 4, D1 = 8. The single value 16 means that some path
//          already changes direction twice, so the orientation is zig-zag whatever happens later.
// Later contributions to W are non-decreasing in a, s, b, t, val, and later flags depend only on fl. So a state that is
// at most another state with the same fl in all five numbers can be dropped without changing either maximum.
#pragma once
#include <algorithm>
#include <string>
#include <vector>

struct State { int a, s, b, t, val; unsigned char fl; };

// Flags of "edge at v, then a child c with flags f", as paths starting at v. up: the edge points from c to v.
inline int edge_flags(int f, bool up) {
    if (f & 16) return 16;
    int same0 = up ? 1 : 2, other0 = up ? 2 : 1, same1 = up ? 4 : 8, other1 = up ? 8 : 4;
    if (f & other1) return 16;                      // one change inside, one at c
    return same0 | ((f & (other0 | same1)) ? same1 : 0);
}

// Flags after gluing two rooted trees at a common root v. A path through v has the changes of both halves, plus one at v
// if both halves have the same letter.
inline int glue_flags(int f, int g) {
    if ((f | g) & 16) return 16;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++)   // bit i: letter i % 2, i / 2 changes
        if ((f >> i & 1) && (g >> j & 1) && i / 2 + j / 2 + (i % 2 == j % 2) >= 2) return 16;
    return f | g;
}
struct GlueTable {
    unsigned char at[17][17];
    GlueTable() { for (int i = 0; i < 17; i++) for (int j = 0; j < 17; j++) at[i][j] = glue_flags(i, j); }
};
static const GlueTable GLUE;

inline State glue(const State& P, const State& C) {
    return {P.a + C.a, P.s + C.s, P.b + C.b, P.t + C.t,
            P.val + C.val + C.s * P.b + C.a * P.t + C.t * P.a + C.b * P.s, GLUE.at[P.fl][C.fl]};
}

inline void prune(std::vector<State>& v) {
    std::sort(v.begin(), v.end(), [](const State& x, const State& y) {
        if (x.fl != y.fl) return x.fl < y.fl;
        if (x.val != y.val) return x.val > y.val;
        if (x.s != y.s) return x.s > y.s;
        if (x.t != y.t) return x.t > y.t;
        if (x.a != y.a) return x.a > y.a;
        return x.b > y.b;
    });
    size_t kept = 0, group = 0;
    for (size_t i = 0; i < v.size(); i++) {
        if (i && v[i].fl != v[i - 1].fl) group = kept;
        const State x = v[i];
        bool dominated = false;
        for (size_t j = group; j < kept && !dominated; j++)
            dominated = v[j].a >= x.a && v[j].s >= x.s && v[j].b >= x.b && v[j].t >= x.t && v[j].val >= x.val;
        if (!dominated) v[kept++] = x;
    }
    v.resize(kept);
}

// A rooted tree: its states, and the states of "a new root joined to it by an edge", without counting the new root.
struct Rooted {
    int size = 1;
    std::string name = "()";                        // nested brackets, one pair per vertex
    std::vector<State> st{{1, 0, 1, 0, 0, 0}}, branch;
};
inline void make_branch(Rooted& r) {
    r.branch.clear();
    for (const State& c : r.st) {
        r.branch.push_back({c.a, c.s + c.a, 0, 0, c.val, (unsigned char)edge_flags(c.fl, true)});
        r.branch.push_back({0, 0, c.b, c.t + c.b, c.val, (unsigned char)edge_flags(c.fl, false)});
    }
}
inline std::vector<State> attach(const std::vector<State>& cur, const Rooted& child) {
    std::vector<State> next;
    next.reserve(cur.size() * child.branch.size());
    for (const State& P : cur) for (const State& C : child.branch) next.push_back(glue(P, C));
    prune(next);
    return next;
}

struct Maxima { int nz = -1, zz = -1; };            // -1: there is no such orientation
inline void take(Maxima& m, const State& x) { int& best = (x.fl & 16) ? m.zz : m.nz; best = std::max(best, x.val); }
