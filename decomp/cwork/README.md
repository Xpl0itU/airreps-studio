# cwork — C-conversion staging area (Task AE)

Staging for turning the decomp from asm leaves into a real C
source tree. Nothing here is part of the consolidated tree yet;
the parent integrates proven tranches into `decomp/src/`.

- `FEASIBILITY.md` — Phase 1 report: compiler fingerprint,
  acquisition attempts (armclang is behind an account + licence
  wall; LLVM-ET-Arm identified but its download was blocked by a
  VM exec write fault), and the GCC 13.2.1 baseline measured from
  on-disk compiled artefacts (13 functions, 9 byte-identical at
  -Os, shape-concentrated).
- `tools/cprobe.py` — the conversion pipeline: candidate C →
  compile (GCC 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET clang
  × -Os/-O2/-O1/-O0) → object or VMA-linked byte extraction →
  byte-compare → mismatch classification → Unicorn semantic check
  → tier record (C-byte / C-semantic / asm). A function changes
  form only on a passing proof.
- `sample/sample.json` — the 30-function Phase-1 sample. Group A:
  existing candidates with measured GCC results. Group B: 18 new
  readable-C candidates in `sample/*.c`, authored from the
  original disassembly, **staged and unverified** (compilation was
  blocked during Task AE — see FEASIBILITY.md §5). They are the
  probe's first input, not conversion results.

Ledger-form census (unchanged by Task AE — no proofs could run):

| Tier | Before | After |
|---|---|---|
| byte-identical, asm form | 999 | 999 |
| C-byte (compiles byte-identical) | 1 known (scatter_copy, counted in the 999 as its .S) | 1 known |
| C-semantic | 1 (nvdm_cksum_section) | 1 |
| .c files in decomp/src | 2 | 2 |
| staged C candidates awaiting proof | 0 | 18 (+13 sample entries with GCC data) |
