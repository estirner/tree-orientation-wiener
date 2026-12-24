// family nlo nhi [threads]    heuristic search: the exact zz and nz maxima for the trees of one family, nlo <= n <= nhi.
//
// The trees: a hub joined to
//   arm A: a path of 4..14 vertices ending in one of the 8 end trees below, with 1 or 2 extra leaves at a vertex put in
//          front of it (or 1 leaf there and one more vertex in front),
//   arm B: a path of 0..13 vertices ending in one of the 8 end trees,
//   0 or 1 cherry (a vertex with two leaves), 0..4 paths of 2 vertices, and leaves up to n vertices.
// Trees whose two arms and hub have more than nhi-5 vertices are skipped. One line per n: number of candidates, how many
// have zz >= nz, and the first candidate with the largest zz-nz. Isomorphic candidates are counted separately.
#include "dp.hpp"
#include <cstdio>
#include <cstdlib>
#include <thread>
using namespace std;

static Rooted node(const vector<Rooted>& children) {
    Rooted r;
    r.name = "(";
    for (const Rooted& c : children) { r.st = attach(r.st, c); r.size += c.size; r.name += c.name; }
    r.name += ")";
    make_branch(r);
    return r;
}

struct Best { long candidates = 0, bad = 0, at = -1; Maxima m; string name; };

int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "see the first line of family.cpp\n"); return 1; }
    const int nlo = atoi(argv[1]), nhi = atoi(argv[2]), threads = argc > 3 ? atoi(argv[3]) : 1;
    const Rooted leaf = node({}), two = node({leaf}), three = node({two}), cherry = node({leaf, leaf});
    const vector<Rooted> ends = {leaf, cherry, node({leaf, two}), node({leaf, leaf, leaf}), node({two, two}),
                                 node({leaf, three}), node({leaf, leaf, two}), node({leaf, cherry})};
    vector<Rooted> A, B;
    for (const Rooted& e : ends) {
        Rooted x = e;
        for (int len = 0; len <= 14; len++, x = node({x})) {
            if (len <= 13) B.push_back(x);
            if (len < 4) continue;
            A.push_back(node({x, leaf}));
            A.push_back(node({node({x, leaf})}));
            A.push_back(node({x, leaf, leaf}));
        }
    }
    vector<vector<Best>> found(threads, vector<Best>(nhi + 1));
    auto work = [&](int id) {
        for (size_t i = id; i < A.size() * B.size(); i += threads) {
            const Rooted &a = A[i / B.size()], &b = B[i % B.size()];
            if (a.size + b.size + 1 > nhi - 5) continue;
            Rooted arms = node({a, b});
            for (int k = 0; k <= 1; k++) for (int r = 0; r <= 4; r++) {
                vector<State> st = arms.st;
                string name = arms.name.substr(0, arms.name.size() - 1);
                int n = arms.size + 3 * k + 2 * r;
                if (k) { st = attach(st, cherry); name += cherry.name; }
                for (int j = 0; j < r; j++) { st = attach(st, two); name += two.name; }
                while (n < nhi) {
                    st = attach(st, leaf); name += "()"; n++;
                    if (n < nlo) continue;
                    Maxima m;
                    for (const State& x : st) take(m, x);
                    Best& f = found[id][n];
                    f.candidates++;
                    f.bad += m.zz >= m.nz;
                    if (f.at < 0 || m.zz - m.nz > f.m.zz - f.m.nz) { f.at = i; f.m = m; f.name = name + ")"; }
                }
            }
        }
    };
    vector<thread> pool;
    for (int t = 0; t < threads; t++) pool.emplace_back(work, t);
    for (thread& t : pool) t.join();
    for (int n = nlo; n <= nhi; n++) {
        Best r;
        for (const vector<Best>& f : found) {
            r.candidates += f[n].candidates; r.bad += f[n].bad;
            if (f[n].at < 0) continue;
            int gap = f[n].m.zz - f[n].m.nz, old = r.m.zz - r.m.nz;
            if (r.at < 0 || gap > old || (gap == old && f[n].at < r.at)) { r.at = f[n].at; r.m = f[n].m; r.name = f[n].name; }
        }
        printf("n=%d candidates=%ld zz>=nz:%ld", n, r.candidates, r.bad);
        if (r.at >= 0) printf(" largest zz-nz=%d zz=%d nz=%d %s", r.m.zz - r.m.nz, r.m.zz, r.m.nz, r.name.c_str());
        printf("\n");
    }
}
