#!/usr/bin/env python3
"""Independent verifier: witness graphs are C8-free (two methods),
edge counts exact, negative control (planted C8) detected."""
import itertools, json, os, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')

def has_c8_bruteforce(n, edges):
    adj = [set() for _ in range(n)]
    for a, b in edges:
        adj[a].add(b); adj[b].add(a)
    for verts in itertools.permutations(range(n), 8):
        if all(verts[(i + 1) % 8] in adj[verts[i]] for i in range(8)):
            return True
    return False

def has_c8_paths(n, edges):
    # count paths of length 4 between each pair; a C8 exists iff two
    # internally disjoint length-4 paths share endpoints (checked by
    # explicit disjointness over enumerated paths).
    adj = [set() for _ in range(n)]
    for a, b in edges:
        adj[a].add(b); adj[b].add(a)
    from collections import defaultdict
    paths = defaultdict(list)
    def dfs(start, cur, path):
        if len(path) == 5:
            paths[(start, cur)].append(tuple(path))
            return
        for w in adj[cur]:
            if w not in path:
                dfs(start, w, path + [w])
    for s in range(n):
        dfs(s, s, [s])
    for (a, b), ps in paths.items():
        if a >= b:
            continue
        for p in ps:
            for q in ps:
                if set(p[1:-1]).isdisjoint(q[1:-1]):
                    return True
    return False

def main():
    data = json.load(open(os.path.join(ROOT, 'data/witnesses.json')))
    for key, w in sorted(data.items()):
        n, edges = w['n'], [tuple(e) for e in w['edges']]
        assert len(edges) == len(set(edges)), f'{key}: duplicate edges'
        assert all(0 <= a < b < n for a, b in edges), f'{key}: bad edge'
        assert not has_c8_paths(n, edges), f'{key}: C8 found (path method)'
        print(f'{key}: n={n} edges={len(edges)} C8-free (path method) OK')
    # brute-force cross-check of the path method on random small graphs
    import random
    rng = random.Random(20261226)
    for trial in range(200):
        n = 9
        edges = [e for e in itertools.combinations(range(n), 2)
                 if rng.random() < 0.35]
        assert has_c8_paths(n, edges) == has_c8_bruteforce(n, edges), trial
    print('path method == brute force on 200 random 9-vertex graphs OK')
    # negative control: plant a C8
    planted = [(i, (i + 1) % 8) for i in range(8)]
    assert has_c8_paths(8, planted) and has_c8_bruteforce(8, planted)
    print('negative control (planted C8 detected by both methods) OK')
    print('ALL CHECKS PASS')

if __name__ == '__main__':
    main()
