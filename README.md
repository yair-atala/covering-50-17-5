# A covering design C(50,17,5) with 807 blocks

A (50,17,5) covering design is a collection of 17-element subsets (blocks) of {1,…,50} such that every 5-element subset is contained in at least one block. The file `C_50_17_5_807.txt` holds such a design with **807 blocks**, so

**C(50,17,5) ≤ 807.**

Archived with a DOI at Zenodo: https://doi.org/10.5281/zenodo.25665642 (version 1.0, 26 December 2026).

## What was known

| Source | Blocks | Read on |
|---|---|---|
| coveringrepository.com, live table (entry dated 25/12/2026, "Known design … Dynamic programming construction (includes non-free components)") | 814 | 26 December 2026, about 18:35 UTC |
| La Jolla Coverings Repository, final archive v1.2.1 (Franco Atzeni, local search, 16 December 2025) | 822 | — |
| Schönheim lower bound, as listed in both | 406 | — |

This design is not claimed to be optimal. Four of five search runs from the same starting design ended at exactly 807 blocks, with different designs; that is an observation, not a bound.

## How to check it

```
python3 check.py C_50_17_5_807.txt 50 17 5
```

`check.py` has no dependencies. It marks all 2,118,760 five-element subsets and reports any that no block contains. The design was also checked by two other programs written separately.

## How it was found

By local search (`search/rwls.c`, a weighted tabu search that removes one block at a time and repairs the covering), started from the 822-block design by **Franco Atzeni** in the La Jolla Coverings Repository archive:

> Daniel M. Gordon, *La Jolla Coverings Repository*, version 1.2.1, Zenodo, 10 November 2026, doi:10.5281/zenodo.24119701 (CC BY 4.0).

The search was run on 26 December 2026 by an AI agent (Claude, Anthropic) working for the author, who directed the work and takes responsibility for the result. The search code, the checker and this text were written with Claude.

## Files

- `C_50_17_5_807.txt` — the design, one block per line, points numbered 1 to 50.
- `check.py` — the checker.
- `search/rwls.c` — the search program (points numbered from 0 in its input and output).
- `SHA256SUMS` — checksums of the files above.

## Author and licence

Yair Nik Atala Ríos (GitHub: yair-atala), 26 December 2026.

The design is released under CC BY 4.0; the code under the MIT licence. Anyone is welcome to upload the design to a covering-design table, with credit to the author and to Franco Atzeni's starting design.
