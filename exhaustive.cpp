// exhaustive n [part parts]   every free tree on n >= 2 vertices, once; one summary line
// exhaustive list n           one line per tree: brackets, n, nz, zz
// exhaustive trees < file     the same line for every tree given as the first word of a line of the input
//
// Enumeration: a tree has either one centroid, all of whose branches have at most (n-1)/2 vertices, or two adjacent
// centroids that split it into two halves of n/2 vertices. So the trees are the multisets of rooted trees of size at most
// (n-1)/2 with total size n-1, and, for even n, the unordered pairs of rooted trees of size n/2.
#include "dp.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
using namespace std;

static vector<Rooted> all_;                         // all rooted trees up to size n/2, by size
static vector<int> upto;                            // upto[k] = number of rooted trees with at most k vertices
static int n;
static long part = 0, parts = 1, tick = 0;
static bool listing = false;

static long trees = 0, no_zz = 0, bad = 0;
static bool have = false;
static Maxima best;
static string best_name;

static string brackets(const vector<int>& ch) {
    string s = "(";
    for (int id : ch) s += all_[id].name;
    return s + ")";
}

static void gen_rooted(int size, int left, int maxid, vector<int>& ch, const vector<State>& cur) {
    if (left == 0) {
        Rooted r;
        r.size = size; r.name = brackets(ch); r.st = cur;
        make_branch(r);
        all_.push_back(r);
        return;
    }
    for (int id = min(maxid, upto[left] - 1); id >= 0; id--) {
        ch.push_back(id);
        gen_rooted(size, left - all_[id].size, id, ch, attach(cur, all_[id]));
        ch.pop_back();
    }
}

// The tree made of a root with states cur and one more branch id. name() is its bracket string.
template <class F> static void finish(const vector<State>& cur, int id, F name) {
    Maxima m;
    for (const State& P : cur) for (const State& C : all_[id].branch) take(m, glue(P, C));
    trees++;
    if (listing) printf("%s %d %d %d\n", name().c_str(), n, m.nz, m.zz);
    if (m.zz < 0) { no_zz++; return; }
    if (m.zz >= m.nz) bad++;
    if (!have || m.zz - m.nz > best.zz - best.nz) { have = true; best = m; best_name = name(); }
}

static void centroid_trees(int left, int maxid, vector<int>& ch, const vector<State>& cur) {
    for (int id = min(maxid, upto[min(left, (n - 1) / 2)] - 1); id >= 0; id--) {
        if (ch.size() == 1 && tick++ % parts != part) continue;
        ch.push_back(id);
        if (all_[id].size == left) finish(cur, id, [&] { return brackets(ch); });
        else centroid_trees(left - all_[id].size, id, ch, attach(cur, all_[id]));
        ch.pop_back();
    }
}

static void bicentroid_trees() {
    long k = 0;
    for (int i = upto[n / 2 - 1]; i < upto[n / 2]; i++) for (int j = i; j < upto[n / 2]; j++) {
        if (k++ % parts != part) continue;
        const string& half = all_[i].name;
        finish(all_[i].st, j, [&] { return half.substr(0, half.size() - 1) + all_[j].name + ")"; });
    }
}

static void enumerate() {
    const vector<State> one = Rooted().st;
    upto = {0};
    for (int k = 1; k <= n / 2; k++) {
        vector<int> ch;
        gen_rooted(k, k - 1, (int)all_.size() - 1, ch, one);
        upto.push_back(all_.size());
    }
    vector<int> ch;
    centroid_trees(n - 1, (int)all_.size() - 1, ch, one);
    if (n % 2 == 0) bicentroid_trees();
}

static Rooted parse(const string& s, size_t& i) {   // s[i] == '('
    Rooted r;
    vector<Rooted> ch;
    for (i++; i < s.size() && s[i] == '('; ) { ch.push_back(parse(s, i)); r.size += ch.back().size; }
    if (i >= s.size() || s[i] != ')') { fprintf(stderr, "bad tree\n"); exit(1); }
    i++;
    stable_sort(ch.begin(), ch.end(), [](const Rooted& x, const Rooted& y) { return x.size < y.size; });
    for (Rooted& c : ch) { make_branch(c); r.st = attach(r.st, c); }
    return r;
}

int main(int argc, char** argv) {
    if (argc == 2 && !strcmp(argv[1], "trees")) {
        string line, word;
        while (getline(cin, line)) {
            if (!(istringstream(line) >> word)) continue;
            size_t i = 0;
            Rooted r = parse(word, i);
            Maxima m;
            for (const State& x : r.st) take(m, x);
            printf("%s %d %d %d\n", word.c_str(), r.size, m.nz, m.zz);
        }
        return 0;
    }
    listing = argc == 3 && !strcmp(argv[1], "list");
    if (!listing && argc != 2 && argc != 4) { fprintf(stderr, "see the first lines of exhaustive.cpp\n"); return 1; }
    n = atoi(argv[listing ? 2 : 1]);
    if (n < 2) return 1;
    if (argc == 4) { part = atol(argv[2]); parts = atol(argv[3]); }
    enumerate();
    if (listing) return 0;
    printf("n=%d ", n);
    if (parts > 1) printf("part=%ld/%ld ", part, parts);
    printf("trees=%ld without_zigzag=%ld zz>=nz:%ld ", trees, no_zz, bad);
    if (have) printf("largest zz-nz=%d zz=%d nz=%d %s\n", best.zz - best.nz, best.zz, best.nz, best_name.c_str());
    else printf("largest zz-nz=none\n");
}
