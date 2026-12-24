#!/usr/bin/env python3
"""Checks every number of the README. Standard library only; prints results.md.

  python -I verify.py > out.md      the checks (reads small.txt, examples.txt, exhaustive.txt)
  python -I verify.py trees         the trees of parts 1 and 4 as bracket strings, input for "./exhaustive trees"

W(D) is the sum of the directed distances over all ordered pairs, 0 when unreachable. D is zig-zag if some path of the
tree changes direction at least twice. Nothing here is shared with the C++ programs except the text files.
"""
import re
import sys
from collections import Counter, defaultdict
from itertools import product

EXAMPLES = [("A", """
0>1 2>1 1>3 3>4 4>5 5>6 6>7 7>8 8>9 9>10 10>11 10>12 10>13 0>14 14>15 15>16 16>17 17>18 18>19 19>20 20>21 21>22
23>0 24>0 25>0 26>0 27>0 28>0 29>0 30>0 31>0 32>0 33>0 34>0 35>0 36>0 37>0 38>0 39>0 40>0 41>0 42>0 43>0 44>0
45>0 46>0"""), ("B", """
0>1 2>1 1>3 3>4 4>5 5>6 6>7 7>8 8>9 9>10 10>11 10>12 12>13 0>14 14>15 15>16 16>17 17>18 18>19 19>20 20>21 21>22
22>23 24>0 25>0 26>0 27>0 28>0 29>0 30>0 31>0 32>0 33>0 34>0 35>0 36>0 37>0 38>0 39>0 40>0 41>0 42>0 43>0 44>0
45>0 46>0 47>0"""), ("C", """
0>1 2>1 1>3 3>4 4>5 5>6 6>7 7>8 8>9 9>10 10>11 11>12 11>13 0>14 14>15 15>16 16>17 17>18 18>19 19>20 20>21 21>22
22>23 24>0 25>0 26>0 27>0 28>0 29>0 30>0 31>0 32>0 33>0 34>0 35>0 36>0 37>0 38>0 39>0 40>0 41>0 42>0 43>0 44>0
45>0 46>0 47>0""")]

# Number of trees on 2..24 unlabelled vertices, https://oeis.org/A000055/b000055.txt
A000055 = [1, 1, 2, 3, 6, 11, 23, 47, 106, 235, 551, 1301, 3159, 7741, 19320, 48629, 123867, 317955, 823065, 2144505,
           5623756, 14828074, 39299897]


def neighbours(n, arcs):
    adj = [[] for _ in range(n)]
    for a, b in arcs:
        adj[a].append(b)
        adj[b].append(a)
    return adj


def is_tree(n, arcs):
    adj, seen = neighbours(n, arcs), [0]
    for v in seen:
        seen += [u for u in adj[v] if u not in seen]
    return len(arcs) == n - 1 and len(seen) == n


def wiener(n, arcs):
    """W(D), by breadth-first search from every vertex."""
    out, total = [[] for _ in range(n)], 0
    for a, b in arcs:
        out[a].append(b)
    for source in range(n):
        dist, queue = {source: 0}, [source]
        for v in queue:
            for u in out[v]:
                if u not in dist:
                    dist[u] = dist[v] + 1
                    queue.append(u)
        total += sum(dist.values())
    return total


def zigzag_path(n, arcs):
    """A path of the tree that changes direction twice, or None: walks along every path from every vertex."""
    adj, forward = neighbours(n, arcs), set(arcs)
    for source in range(n):
        stack = [([source, u], (source, u) in forward, 0) for u in adj[source]]
        while stack:
            path, last, changes = stack.pop()
            if changes == 2:
                return path
            for u in adj[path[-1]]:
                if u != path[-2]:
                    step = (path[-1], u) in forward
                    stack.append((path + [u], step, changes + (step != last)))
    return None


def brute_force(n, edges):
    """(max W over non-zig-zag, max W over zig-zag orientations) from the definitions; -1 if there are none."""
    best = [-1, -1]
    for flips in product((False, True), repeat=n - 1):
        arcs = [(b, a) if f else (a, b) for (a, b), f in zip(edges, flips)]
        kind = zigzag_path(n, arcs) is not None
        best[kind] = max(best[kind], wiener(n, arcs))
    return tuple(best)


def max_without_zigzag(n, adj):
    """Maximum of W over the non-zig-zag orientations: the formula NZ(T) of the README. A branch at the core vertex w has
    b vertices, depth sum s and inner part i. Equal pairs (b, s) are grouped, so only the number of in-branches of each
    kind is enumerated."""
    best = -1
    for w in range(n):
        fixed, kinds = 0, Counter()
        for c in adj[w]:
            b = s = 0
            stack = [(c, w, 1)]
            while stack:
                v, parent, depth = stack.pop()
                b, s, fixed = b + 1, s + depth, fixed + depth + depth * (depth - 1) // 2
                stack += [(u, v, depth + 1) for u in adj[v] if u != parent]
            kinds[b, s] += 1
        for ins in product(*(range(k + 1) for k in kinds.values())):
            bi = sum(x * b for x, (b, s) in zip(ins, kinds))
            si = sum(x * s for x, (b, s) in zip(ins, kinds))
            bo = sum((k - x) * b for x, ((b, s), k) in zip(ins, kinds.items()))
            so = sum((k - x) * s for x, ((b, s), k) in zip(ins, kinds.items()))
            best = max(best, fixed + bi * so + si * bo)
    return best


def max_wiener(n, adj):
    """Maximum of W over all orientations. Uses W(D) = sum over arcs x>y of in(x) * out(y), where in(x) is the number of
    vertices that reach x and out(y) the number reached from y, both counting the vertex itself: directed paths in a tree
    are unique, and x>y lies on in(x) * out(y) of them.

    inside(v, parent, m) treats the arc parent>v, where m vertices reach v through it. For every possible number k of
    vertices reached from v it gives the maximum of the sum over the arcs below v. Reversing all arcs shows that the same
    table serves v>parent with m vertices reached through it and k vertices reaching v. For fixed totals I = in(v) and
    O = out(v), a child c with k vertices on its side adds I * k + inside(c, v, I)[k] if the arc is v>c, and
    O * k + inside(c, v, O)[k] if it is c>v. No state is ever discarded by comparison with another."""
    size, memo = {}, {}

    def count(v, parent):
        size[v, parent] = 1 + sum(count(u, v) for u in adj[v] if u != parent)
        return size[v, parent]

    def inside(v, parent, m):
        if (v, m) not in memo:
            children = sorted((u for u in adj[v] if u != parent), key=lambda u: size[u, v])
            leaves = sum(size[u, v] == 1 for u in children)
            total, result = size[v, parent], {}
            for i in range(1, total + 1):                       # i: vertices reaching v from below, v included
                for o in range(1, total + 2 - i):
                    value = best_split(v, children[leaves:], leaves, i, o, m + i, o)
                    if value is not None and value > result.get(o, -1):
                        result[o] = value
            memo[v, m] = result
        return memo[v, m]

    def best_split(v, children, leaves, i, o, I, O):
        states = {(1 + p, 1 + leaves - p): p * O + (leaves - p) * I for p in range(leaves + 1)}
        for index, c in enumerate(children):
            down = [(k, I * k + x) for k, x in inside(c, v, I).items()]
            up = [(k, O * k + x) for k, x in inside(c, v, O).items()]
            new = defaultdict(lambda: -1)
            if index == len(children) - 1:                      # the last child has to complete the totals
                down, up = dict(down), dict(up)
                for (a, b), x in states.items():
                    if a == i and o - b in down:
                        new[i, o] = max(new[i, o], x + down[o - b])
                    if b == o and i - a in up:
                        new[i, o] = max(new[i, o], x + up[i - a])
            else:
                for (a, b), x in states.items():
                    for k, y in down:
                        if a <= i and b + k <= o:
                            new[a, b + k] = max(new[a, b + k], x + y)
                    for k, y in up:
                        if a + k <= i and b <= o:
                            new[a + k, b] = max(new[a + k, b], x + y)
            states = new
        return states.get((i, o))

    root = max(range(n), key=lambda v: len(adj[v]))
    count(root, None)
    return max(inside(root, None, 0).values())


def brackets(adj, v=0, parent=None):
    """Canonical bracket string of the tree rooted at v."""
    return "(" + "".join(sorted(brackets(adj, u, v) for u in adj[v] if u != parent)) + ")"


def free_form(n, adj):
    """Equal for two trees exactly if they are isomorphic."""
    return min(brackets(adj, v) for v in range(n))


def parse(text):
    edges, stack, n = [], [], 0
    for ch in text:
        if ch == ")":
            stack.pop()
            continue
        if stack:
            edges.append((stack[-1], n))
        stack.append(n)
        n += 1
    return n, edges


def dankelmann(k):
    """T_k with the orientation D_k of arXiv:2209.08946, Figures 1 and 2; w_1..w_k are the vertices 0..k-1."""
    arcs = [(i, i + 1) for i in range(k - 1)]
    n = k
    for _ in range(k * k // 9):
        arcs.append((n, 0))
        n += 1
    previous = 1
    for _ in range(5):
        arcs.append((previous, n))
        previous, n = n, n + 1
    arcs.append((n, 2))
    return n + 1, arcs


def free_tree_counts(top):
    """A000055(2..top) from Otter's formula."""
    r = [0, 1]
    for m in range(1, top):
        r.append(sum(sum(d * r[d] for d in range(1, j + 1) if j % d == 0) * r[m - j + 1] for j in range(1, m + 1)) // m)
    return [r[m] - (sum(r[i] * r[m - i] for i in range(1, m)) - (r[m // 2] if m % 2 == 0 else 0)) // 2
            for m in range(2, top + 1)]


def main():
    examples = []
    for name, text in EXAMPLES:
        arcs = [tuple(map(int, a.split(">"))) for a in text.split()]
        examples.append((name, len(arcs) + 1, arcs, text.strip()))
    family = [(k, *dankelmann(k)) for k in range(3, 34, 3)]
    if sys.argv[1:] == ["trees"]:
        for _, n, arcs, *_ in examples + family:
            print(brackets(neighbours(n, arcs)))
        return
    dp = {}                                                     # the C++ maxima for the trees of parts 1 and 4
    for line in open("examples.txt"):
        tree, *numbers = line.split()
        dp[tree] = tuple(map(int, numbers))

    print("# Output of verify.py\n\n## 1. The examples\n")
    for name, n, arcs, text in examples:
        assert is_tree(n, arcs)
        adj = neighbours(n, arcs)
        w, path, nz, top = wiener(n, arcs), zigzag_path(n, arcs), max_without_zigzag(n, adj), max_wiener(n, adj)
        assert path and w == top >= nz
        assert dp[brackets(adj)] == (n, nz, w)
        print(f"Tree {name}, {n} vertices, with this orientation D (`a>b` is an arc from a to b):\n\n```\n{text}\n```\n")
        print(f"- W(D) = {w}, by breadth-first search")
        print(f"- D is zig-zag: the path {' '.join(map(str, path))} changes direction twice")
        print(f"- maximum of W over all orientations: {top}")
        print(f"- maximum of W over the non-zig-zag orientations: {nz}")
        print("- so " + ("every orientation of maximum W is zig-zag\n" if w > nz else
                         "some orientations of maximum W are zig-zag and some are not\n"))

    print("## 2. All methods against brute force on small trees\n")
    print("Every orientation of every tree, W and zig-zag from the definitions. `zz` and `nz` are the maxima over the")
    print("zig-zag and the non-zig-zag orientations.\n")
    small = defaultdict(list)
    for line in open("small.txt"):
        tree, *numbers = line.split()
        small[int(numbers[0])].append((tree, *map(int, numbers[1:])))
    counts = free_tree_counts(24)
    assert counts == A000055 and sorted(small) == list(range(2, 10))
    print("| n | trees | orientations | pairwise non-isomorphic, number as A000055 | dp.hpp, NZ(T), max_wiener |")
    print("|---|---|---|---|---|")
    for n, trees in sorted(small.items()):
        forms = set()
        for tree, nz, zz in trees:
            m, edges = parse(tree)
            adj = neighbours(n, edges)
            assert m == n and brute_force(n, edges) == (nz, zz)
            assert max_without_zigzag(n, adj) == nz and max_wiener(n, adj) == max(nz, zz)
            forms.add(free_form(n, adj))
        assert len(forms) == len(trees) == counts[n - 2]
        print(f"| {n} | {len(trees)} | {len(trees) * 2 ** (n - 1)} | yes | all equal to brute force |")

    print("\n## 3. The exhaustive search (exhaustive.txt)\n")
    print("| n | trees (= A000055) | without a zig-zag orientation | with zz >= nz | largest zz - nz |\n|---|---|---|---|---|")
    lines = open("exhaustive.txt").read().splitlines()
    assert len(lines) == 23
    for n, line in enumerate(lines, 2):
        found = re.match(r"n=(\d+) trees=(\d+) without_zigzag=(\d+) zz>=nz:(\d+) largest zz-nz=(\S+)", line).groups()
        assert found[:4] == (str(n), str(counts[n - 2]), "1", "0")
        print(f"| {n} | {found[1]} | 1 | 0 | {found[4]} |")

    print("\n## 4. Dankelmann's trees T_k with his orientation D_k\n")
    print("`nz` and the larger one of `nz` and `zz` are computed here and by dp.hpp, `zz` alone only by dp.hpp.\n")
    print("| k | vertices | W(D_k) | nz | zz | conjecture |\n|---|---|---|---|---|---|")
    for k, n, arcs in family:
        assert is_tree(n, arcs) and zigzag_path(n, arcs)
        adj = neighbours(n, arcs)
        w, nz, top = wiener(n, arcs), max_without_zigzag(n, adj), max_wiener(n, adj)
        size, nz2, zz = dp[brackets(adj)]
        assert (size, nz2, max(nz2, zz)) == (n, nz, top) and w <= zz
        verdict = "no counterexample" if zz < nz else "tie: counterexample" if zz == nz else \
            "every maximum orientation is zig-zag: counterexample"
        print(f"| {k} | {n} | {w} | {nz} | {zz} | {verdict} |")


main()
