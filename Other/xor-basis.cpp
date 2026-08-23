/*
 * XOR BASIS (linear basis over GF(2)) — max subset XOR & friends
 * --------------------------------------------------------------
 * Maintains a basis of the span of inserted numbers. insert/contains/maxXor
 * are O(B) each, B = 63 bits. Basis holds at most B vectors regardless of n.
 *
 * USAGE:
 *   Basis bs;            // zero-initialized; bs = Basis() to reset per test
 *   bs.insert(x);        // false if x was already representable (rank unchanged)
 *   bs.maxXor();         // max XOR over ALL subsets (empty set = 0 allowed)
 *   bs.contains(x);      // is x the XOR of some subset?
 *   bs.rank;             // r -> number of DISTINCT subset XOR values = 2^r
 *
 * RECALL:
 *   - Triggers: "maximum XOR of a subset", "can we reach x by XOR",
 *     "count distinct XOR values", "XOR game on chosen numbers".
 *   - insert reduces x by existing vectors top bit down; if it survives
 *     non-zero it becomes the basis vector for its highest set bit.
 *   - maxXor: greedy from the top bit — r = max(r, r ^ v[b]) works because
 *     v[b]'s highest bit is exactly b.
 *   - Merge two bases: insert every vector of one into the other, O(B^2).
 *   - k-th smallest subset XOR: first make it row-echelon (eliminate bit b
 *     from every other vector), then the bits of k pick which vectors to XOR.
 */
struct Basis {
    static const int B = 63;
    long long v[B] = {};                  // v[b] = vector whose highest set bit is b
    int rank = 0;

    bool insert(long long x) {
        for (int b = B - 1; b >= 0; b--) {
            if (!(x >> b & 1)) continue;
            if (!v[b]) { v[b] = x; rank++; return true; }
            x ^= v[b];                    // eliminate bit b, keep reducing
        }
        return false;                     // x reduced to 0: already in the span
    }
    bool contains(long long x) {
        for (int b = B - 1; b >= 0; b--)
            if ((x >> b & 1) && v[b]) x ^= v[b];
        return x == 0;
    }
    long long maxXor() {
        long long r = 0;
        for (int b = B - 1; b >= 0; b--) r = max(r, r ^ v[b]);
        return r;
    }
};
