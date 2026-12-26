#!/usr/bin/env python3
"""Checks that a file is a (v,k,t) covering design: every t-subset of {1..v} lies in at least one block.

Usage:  python3 check.py C_50_17_5_807.txt 50 17 5
No dependencies. One block per line, points separated by spaces, numbered 1..v.
"""
import sys
from itertools import combinations
from math import comb

def main(path, v, k, t):
    blocks = [sorted(set(int(x) for x in line.split())) for line in open(path) if line.strip()]
    assert blocks, "no blocks"
    assert all(len(b) == k for b in blocks), "a block does not have k distinct points"
    assert all(1 <= p <= v for b in blocks for p in b), "a point is outside 1..v"
    total = comb(v, t)
    seen = bytearray(total)
    for b in blocks:
        for s in combinations(b, t):                      # s is increasing
            seen[sum(comb(p - 1, i + 1) for i, p in enumerate(s))] = 1   # colex rank
    covered = sum(seen)
    print(f"blocks: {len(blocks)}   distinct blocks: {len(set(map(tuple, blocks)))}")
    print(f"{t}-subsets covered: {covered} of {total}   uncovered: {total - covered}")
    print("VALID covering design" if covered == total else "NOT a covering design")
    return covered == total

if __name__ == "__main__":
    ok = main(sys.argv[1], *(int(a) for a in sys.argv[2:5]))
    sys.exit(0 if ok else 1)
