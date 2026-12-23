# RESULTS-GN — ae2run hardening + further optimisation

Task GN (2026-12-23/24). Direction: reliability and negative
testing first, speed second; and (maintainer, 2026-12-23)
bring the numbers as close to 0 as possible while keeping
feature parity, no weird tricks — case counts, compare
rules, seed streams and verdict semantics are never reduced
or approximated; every lever must prove itself through the
same parity + mutation battery.

Contention caveat (all numbers): ~1.5 shared cores, Task GJ
(band 5) running on the Python chain throughout; timings
are medians of ≥3 repeats unless stated.

## §1 Item 1 — run_vma pre-mapped (the GM §1 latent shape, closed)

Change (`decomp/tools/ae2run/src/runner.rs`): `run_vma`'s
environment is now `_run_vma`'s own shape — image window
(16 MB) mapped and filled with the stock image + code
overlay, the three RAM windows mapped and pre-filled with
the seeded (or zero) window bytes served by the cover job's
file cache, then stack / scratch / sentinel as before. The
MEM_INVALID hook survives only for out-of-window accesses
(the Python model's own exposure). The snapshot reads the
RAM windows back whole and reports pages differing from
the fill, as `_snap` does; the demand ledger now carries
only out-of-window data pages (the GM poke-fallback upsert
is retained — its pages are pre-mapped now, so the
whole-window readback covers them by construction).

Why: GL's demand-fill shape is observably unsafe in
Unicorn 2.1.4 — a MEM_INVALID write-fault retry mid-run
leaves state in which a later code-hook callee redirect is
not honoured for the target's first instruction (convicted
on the coverage runner, 0x082a099c cases 11/35,
RESULTS-GM §1). In-window faults can no longer occur in
run_vma, so the shape is closed there, not merely unhit.

Cost, measured honestly: a run now pays the environment
build the Python runner pays. The first GN build served
the fills from GM's 3.2 GB on-disk window cache — on this
box, with GJ and the parity harness churning memory, those
reads cost ~400 ms per window set (measured: 20 read sets
in 8.0 s), making a 128-case check take 26–121 s, SLOWER
than Python. That sub-shape was reverted within the task:
fills are generated in-daemon (lever 3, §3) and cached in
memory. Warm numbers on the final build (same daemon,
repeat jobs): 128-case semantic check ≈ 22 s vs Python's
46.6 s (GL) — the pre-mapped shape's floor on this box is
the ~28 MB of environment writes + 12 MB snapshot readback
per run, and §3 records what remains on the table.

Regression battery after the change: §2 (GL parity fresh
re-run + GM fail probe + cover/formed spot re-runs) and
the §2 mutation battery, all on the final binary.
