# PROGRESS — CP-References (ECPC team notebook)

## 🆕 What changed in this update (2026-12-18, 12th)

- **`functional-graph.cpp`: `depth` is now an array** (`depth[u]`), filled in `build()` (0 on a cycle, `depth[par] + 1` on a tail). It used to be a function `depth(u)`; `kth`, `dist` and `key` now read the array.
  - Checked: stress test re-run on the repo file (also asserts `depth[u] == len[u] - len[entry[u]]`): ~6.2M checks pass, compiles clean with `-Wall`.
- `CP-Reference.pdf` rebuilt with `tools/build-pdf.py`: still 71 pages; only p. 31–32 (Functional Graph) changed, no wrapped lines (viewed as images).
- Seif's Planets Queries II in `D:\CP\main.cpp`: precomputation fixed by Seif (`anc` built after reading `par`; tail loop starts at `sz(path) - 1`). Checked on a copy: 3000/3000 random graphs match brute force, ~180–250 ms at n = 2e5. The query loop isn't written yet.
- Committed and pushed to `origin/main` on 2026-12-18.

**Recommended next step:** Seif writes the Planets Queries II query loop (`dist` logic), then it gets stress-tested on a copy. Then the functional-graph ladder (saved in memory).

### Earlier (2026-12-18, 11th) — committed + pushed as `cc2f5b8`

- **`CP-Reference.pdf` rebuilt: 71 pages** (was 69), TOC = 70 entries, all 54 templates.
  - New pages: **Functional Graph** (p. 31–32), the **subset-XOR** line in Contest Notes › Bits (p. 2), and the fixed **Mo with Rollback** header (p. 49–50).
  - How: **`python tools/build-pdf.py`** (new, in the repo). It takes the old Word file from git (`CP-Reference.docx` at `59eefa0`) for the styles, title page and TOC, regenerates everything else from NOTES.md and the 54 `.cpp` files, then Word updates the TOC and exports the PDF. Needs Windows + Word; Python stdlib only.
  - Checked: the script reproduces 51 of the 53 old templates and all 92 Contest Notes paragraphs exactly, so its rules match the original build. Every TOC entry lands on a page that has that title. Every page outside the changed ones is text-identical to the old PDF (just shifted by 2 after p. 30). Viewed p. 2, 31, 32, 49 as images.
  - Small layout differences from the old PDF: Mo on Tree now has one blank line its source has (the old PDF dropped it), and a comment-only code line now stays on the same page as the line after it. Neither moved any page.
- `functional-graph.cpp`: shortened 2 trailing comments that wrapped in print. Stress test re-run on the repo file: still passes.
- README: new line under NOTES.md saying how to rebuild the PDF.
- Committed and pushed to `origin/main` on 2026-12-18.

### Earlier (2026-12-16, 10th) — committed + pushed as `db3bdda`

- **New template: `Graph & Trees/functional-graph.cpp`.** For graphs where every node has one out-edge (`x → a[x]`, permutations).
  - What it gives: `len`, `entry`, `depth`, `cyc`, `pos`, and `cn` (each cycle's nodes in order), plus `kth(u, k)` for k up to 1e18, `dist(u, v)` and a collision `key(u)`.
  - Header lists what each array means and the classic uses, with problem references.
  - Checked: stress-tested against brute force on the exact repo file (20,000 random graphs with n ≤ 12, a fifth of them permutations; ~6.2M checks), and it compiles with `-Wall` without warnings. The test harness lives outside the repo.
- README index: added the `functional-graph` row. Index and files checked equal, 54 = 54.
- Committed (with the 9th update's "pushed" line) and pushed to `origin/main` on 2026-12-18.

### Earlier (2026-12-15, 9th) — committed + pushed as `b075817`
- Committed the 7th and 8th updates (the subset-XOR line in NOTES.md, and this file), and pushed to `origin/main`.

### Earlier (2026-12-15, 8th)

- **PST (persistent segment tree) in progress.** Seif is writing it in `D:\CP\main.cpp`, outside this repo, and it isn't in the notebook yet.
  - Fixed 2 bugs: `build` defaulted to `r = 0`, so it built one leaf and later crashed, and `update`'s right branch recursed on `[lx, mid]` instead of `[mid+1, rx]`, which gave wrong sums.
  - Checked: stress-tested against brute force (3000 random runs, updates and range-sum queries on any old version). Fails before the fix, passes after.
  - Decided: **keep pointers (`new`)** — Seif finds them easier. Measured cost: ~470 ms vs ~190 ms for a static-array pool at n = q = 2e5. Fine for normal limits.
  - Fixed the int overflow. `val`, `Node(x)`, `newLeaf`, `update`'s value and `query`'s return are all `ll` now. Re-tested with values up to 1e9 (3000 random runs), and the big benchmark now matches the array version's checksum.
  - [x] CSES "Range Queries and Copies" in `D:\CP\main.cpp`: Seif fixed `solve()` himself (one `roots` list, an update replaces `roots[k]`, a copy pushes `roots[k]`). Tested on a copy of his file: 1000 random tests match brute force; the worst case (n = q = 2e5) runs in ~430 ms locally against a 1 s limit. Not submitted to CSES from here.
  - Not done yet: k-th smallest in a range (the main PST use) and a repo-style header.

### Earlier (2026-12-15, 7th)
- NOTES.md › Bits: added the subset-XOR trick. With 0/1 values and at least one 1, exactly 2^(n−1) subsets have XOR = 1. Applied per bit, the sum of XOR over all subsets = OR · 2^(n−1).
- Checked both claims by brute force before adding: every 0/1 array with n ≤ 10, plus 3000 random arrays.
- ⚠️ The PDF's "Contest Notes" pages (p. 2–3) don't have this line yet.
- Committed in the 9th update.

### Earlier (2026-12-15, 6th) — committed + pushed as `86d048e`
- Repo cleanup, as Seif chose:
  - **Removed** `Virtual-Tree-Addendum.pdf` and `.docx`. Their pages are already in `CP-Reference.pdf` (p. 37).
  - **Removed** `CP-Reference.docx`. The PDF is what gets printed.
  - **Kept all 53 templates**, including the 3 that overlap others: sieve/linear-sieve, seg-tree/seg-tree-iterative, bridges-using-tarjan/bridge-tree.
- `.gitignore` now ignores `*.docx` and `Virtual-Tree-Addendum.*`, so the generator's outputs won't get re-added by accident.
- The deleted files are still in git history. The `.git` folder stays ~8 MB because of 30 old PDF/DOCX versions; shrinking it would mean rewriting history.
- Committed and pushed in one batch together with the `ull` README change (5th update).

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

## 1. Templates in repo (54 files)

Verified = compiles. Only `functional-graph` is runtime-verified (stress test kept outside the repo); no other template has a runnable test.

- [x] Range Queries (11): fenwick ×2, seg-tree, seg-tree-iterative, lazy-seg-tree, sparse-table, mo, mo-on-tree, mo-with-rollback, sqrt-decomposition, sliding-window-minmax
- [x] Graph & Trees (15): dijkstra, bellman-ford, floyd-warshall, topological-sort, dsu, dsu-rollback, mst-kruskal, lca, functional-graph, scc, bridges-using-tarjan, articulation-points, bridge-tree, hld, virtual-tree
- [x] Number Theory (6): sieve, linear-sieve, miller-rabin, ext-gcd-crt, euler-phi, divisors
- [x] Combinatorics (3): combinatorics, ncr-pascal, euler-pentagonal-partitions
- [x] Strings (6): hashing, kmp, manacher, multiset-hashing, trie, binary-trie
- [x] Geometry (2): geometry-basics, closest-pair
- [x] DP (6): lis, digit-dp, matrix-exponentiation, tree-knapsack, rerooting, sos-dp
- [x] Other (5): coordinate-compression, ordered-multiset, random, bit-tricks, xor-basis
- [ ] Runtime check per template (a tiny assert/stress main) — none in the repo yet; `functional-graph` was stress-tested outside it

### Known issues
- [x] `Range Queries/mo-with-rollback.cpp` — fixed 2026-12-15. The header now says to use globals, and `class` became `struct`, so it can actually be created and called. Compiled and ran as the header says.
- [x] `Number Theory/miller-rabin.cpp` uses `ull`. Added to README's "template assumptions" list 2026-12-15.

## 2. README index

- [x] Index has no dead entries: max-flow-dinic, 2-sat, z-function and convex-hull were deleted in `0dabb7b`. Seif chose to drop them, so they're out of the index and now listed under "Still missing". The old code is still in git if they're ever wanted: `git checkout e7061b1 -- "<path>"`.
- [x] Every template is in the index: the 7 that were missing (rerooting, sos-dp, dsu-rollback, mst-kruskal, virtual-tree, xor-basis, sliding-window-minmax) were added 2026-12-15, and `functional-graph` on 2026-12-16. Index and files checked equal, 54 = 54.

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
- [~] Persistent structures — PST being written by Seif in `D:\CP\main.cpp` (point assign + range sum works and is stress-tested; k-th-in-range not written yet)

## 4. NOTES.md (contest facts + tricks)

- [x] Sections: setup, number theory, bits, games (Grundy), expected value, misc, tricks (attack picking, arrays, graphs/trees, when stuck, constraints→complexity)

## 5. Printable notebook

- [x] `CP-Reference.pdf` — rebuilt 2026-12-18: 71 pages, TOC = 70 entries, all 54 templates on disk. Includes the mo-with-rollback header fix, the subset-XOR line, and `functional-graph`.
- [x] `Virtual-Tree-Addendum.pdf/.docx` and `CP-Reference.docx` removed 2026-12-15 (duplicates; now gitignored). Only `CP-Reference.pdf` is tracked.
- [x] PDF generator is in the repo: `python tools/build-pdf.py` (2026-12-18). Exercised: it built the current 71-page PDF. Needs Windows + Microsoft Word. A new template needs a title in the script's `TITLES`, otherwise the file name is used.
