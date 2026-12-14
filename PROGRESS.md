# PROGRESS — CP-References (ECPC team notebook)

## 🆕 What changed in this update (2026-12-15, 6th)

- Repo cleanup, as Seif chose:
  - **Removed** `Virtual-Tree-Addendum.pdf` and `.docx`. Their pages are already in `CP-Reference.pdf` (p. 37).
  - **Removed** `CP-Reference.docx`. The PDF is what gets printed.
  - **Kept all 53 templates**, including the 3 that overlap others: sieve/linear-sieve, seg-tree/seg-tree-iterative, bridges-using-tarjan/bridge-tree.
- `.gitignore` now ignores `*.docx` and `Virtual-Tree-Addendum.*`, so the generator's outputs won't get re-added by accident.
- The deleted files are still in git history. The `.git` folder stays ~8 MB because of 30 old PDF/DOCX versions; shrinking it would mean rewriting history.
- Committed and pushed in one batch together with the `ull` README change (5th update).

**Recommended next step:** regenerate `CP-Reference.pdf` with the generator kept outside this repo, so the mo-with-rollback page matches.

### Earlier (2026-12-15, 5th)
- Added `ull` to the README's list of template macros (`miller-rabin.cpp` needs it). That closed the last "Known issue".

### Earlier (2026-12-15, 4th) — committed + pushed as `ea8c7cf`
- Fixed `mo-with-rollback.cpp`. Its header said to paste it into `solve()`, which is a compile error, and it was a `class` with everything private. It now says to use globals and is a `struct`. Compiled and ran as its header says.
- ⚠️ `CP-Reference.pdf` still shows the old header for this template.

### Earlier (2026-12-15, 3rd)
- Added the 7 unindexed templates to the README index; index and files checked equal, 53 = 53.

### Earlier (2026-12-15, 2nd)
- Seif decided to **drop** the 4 deleted templates (max-flow-dinic, 2-sat, z-function, convex-hull). They're out of the README index and now listed under "Still missing".

### Earlier (2026-12-15, 1st)
- PROGRESS.md created; all 53 templates compile-checked with g++ 14.2 (`-std=c++17 -fsyntax-only`); index gaps and the mo-with-rollback issue found.

---

## Marks

`[x]` done and verified · `[~]` in progress · `[ ]` not started · `[!]` blocked (on what)

## 1. Templates in repo (53 files)

Verified = compiles. **No template has a runnable test** — nothing below is runtime-verified.

- [x] Range Queries (11): fenwick ×2, seg-tree, seg-tree-iterative, lazy-seg-tree, sparse-table, mo, mo-on-tree, mo-with-rollback, sqrt-decomposition, sliding-window-minmax
- [x] Graph & Trees (14): dijkstra, bellman-ford, floyd-warshall, topological-sort, dsu, dsu-rollback, mst-kruskal, lca, scc, bridges-using-tarjan, articulation-points, bridge-tree, hld, virtual-tree
- [x] Number Theory (6): sieve, linear-sieve, miller-rabin, ext-gcd-crt, euler-phi, divisors
- [x] Combinatorics (3): combinatorics, ncr-pascal, euler-pentagonal-partitions
- [x] Strings (6): hashing, kmp, manacher, multiset-hashing, trie, binary-trie
- [x] Geometry (2): geometry-basics, closest-pair
- [x] DP (6): lis, digit-dp, matrix-exponentiation, tree-knapsack, rerooting, sos-dp
- [x] Other (5): coordinate-compression, ordered-multiset, random, bit-tricks, xor-basis
- [ ] Runtime check per template (a tiny assert/stress main) — none exist yet

### Known issues
- [x] `Range Queries/mo-with-rollback.cpp` — fixed 2026-12-15. The header now says to use globals, and `class` became `struct`, so it can actually be created and called. Compiled and ran as the header says.
- [x] `Number Theory/miller-rabin.cpp` uses `ull`. Added to README's "template assumptions" list 2026-12-15.

## 2. README index

- [x] Index has no dead entries: max-flow-dinic, 2-sat, z-function and convex-hull were deleted in `0dabb7b`. Seif chose to drop them, so they're out of the index and now listed under "Still missing". The old code is still in git if they're ever wanted: `git checkout e7061b1 -- "<path>"`.
- [x] Every template is in the index: the 7 that were missing (rerooting, sos-dp, dsu-rollback, mst-kruskal, virtual-tree, xor-basis, sliding-window-minmax) were added 2026-12-15. Index and files checked equal, 53 = 53.

## 3. Topics not written yet (README "Still missing")

- [ ] Max flow (Dinic) — dropped 2026-12-15, old code in `e7061b1`
- [ ] 2-SAT — dropped 2026-12-15, old code in `e7061b1`
- [ ] Z-function — dropped 2026-12-15, old code in `e7061b1`
- [ ] Convex hull (monotone chain) — dropped 2026-12-15, old code in `e7061b1`
- [ ] Suffix array / suffix automaton
- [ ] Aho-Corasick
- [ ] FFT / NTT
- [ ] Min-cost max-flow
- [ ] Convex hull trick / Li Chao tree
- [ ] Centroid decomposition
- [ ] Persistent structures

## 4. NOTES.md (contest facts + tricks)

- [x] Sections: setup, number theory, bits, games (Grundy), expected value, misc, tricks (attack picking, arrays, graphs/trees, when stuck, constraints→complexity)

## 5. Printable notebook

- [~] `CP-Reference.pdf` — 69 pages, TOC matches the 53 templates on disk. **Out of date for one page:** the mo-with-rollback header was fixed on 2026-12-15 after the last rebuild (`59eefa0`).
- [x] `Virtual-Tree-Addendum.pdf/.docx` and `CP-Reference.docx` removed 2026-12-15 (duplicates; now gitignored). Only `CP-Reference.pdf` is tracked.
- [ ] The PDF generator is **not in the repo** — the notebook can't be rebuilt from this repo alone.
