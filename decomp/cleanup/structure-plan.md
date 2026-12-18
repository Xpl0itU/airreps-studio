# S865 cleanup — structure + Makefile design (Task FG, 2026-12-18)

Design only. FG2 executes it after the maintainer reviews
rename-map-s865.md. Ponytail rule applied throughout: the smallest
structure that looks like a legitimate project — no new build
system, no directory churn the proofs cannot afford.

## 1. What builds the tree today

- `scripts/build_custom_firmware.py` → `decomp/tools/build_segment.py
  --baseline custom` per model. The link map is GENERATED from the
  ledgers (never hand-written): each promoted function's own
  `.text.<symbol>` section is placed at its stock flash VMA;
  unconverted bytes are carried as generated residue (`.incbin`,
  `decomp/build/`, gitignored, never source).
- MagicPairing is compiled from `decomp/src/magicpairing/` and
  linked standalone at its slot from `targets.json` placement data.
- Toolchain: arm-none-eabi-gcc 13.2.1
  (`~/workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-*/`).

## 2. Target layout (FG2)

Keep `decomp/src/` as the source root — every tool, ledger and
runner already references it; moving the root buys nothing.

```
decomp/
  Makefile            NEW — thin wrapper (§3)
  ledger*.json        evidence — stays, NOT shipped tree
  names.json          evidence — stays
  cwork/              evidence — stays, reachable, not shipped
  cleanup/            this plan + rename maps
  src/                THE shipped tree
    include/          unchanged
    startup/          unchanged
    boot/             unchanged (boot-region sources)
    magicpairing/     unchanged (hand-written module)
    ultra/            unchanged (per-model native forms)
    data/  nvdm/      unchanged
    bt/lc/            from unassigned/, per modules.json attribution
    bt/dm2l/<sub>/    from unassigned/, per modules.json attribution
    app/              the honestly-unattributed remainder, grouped
                      by address band (the grouping claims nothing)
    reference/        unchanged — decompiled views, NOT shipped
```

Rules:
- A file moves to the directory its modules.json attribution names;
  `unassigned` attribution → `app/` band files. No file is split.
- Models stay apart BY LEDGER, not by directory — as today. The
  src tree is shared: identical code at the same address is one
  file serving every model whose ledger cites it (measured:
  S865∩S605 = 1 file, S705∩S605 = 10 files, S865∩S705 = 0;
  model-divergent forms already carry `_s705`/`_s605` suffixes).
  A rename therefore lands once, in the shared file, and FG2 must
  re-run the affected models' gates for every shared file it
  touches (the 11 shared files are listed in rename-map-s865.json's
  population by cross-checking the three ledgers).
- Evidence (ledgers, names.json, cwork/) is not shipped tree and
  does not move; the shipped tree is `src/` only, and every shipped
  file's provenance stays one ledger lookup away.

## 3. Makefile design

`decomp/Makefile`, a thin wrapper over the existing builders —
the link map is ledger-generated, so a pure-make link would
duplicate build_segment.py's core logic (rejected: two link
implementations to keep in proof-sync).

```make
GCC   ?= $(firstword $(wildcard ../../airreps/decomp-tools/arm-gnu-toolchain-13.2*/bin/arm-none-eabi-gcc))
segment-865 segment-705 segment-605:  python3 tools/build_segment.py --model <m> --baseline custom
custom:                               python3 ../scripts/build_custom_firmware.py
harness:                              the 93-check battery x3 models (as build_custom_firmware.run_harness)
verify: segment-865 segment-705 segment-605 harness
```

Plus variables for the harness python/nm exactly as
build_custom_firmware.py resolves them today. No other targets:
anything else is tooling nobody asked for.

## 4. Risks to the proof chain, and the costed options

Runners (`verify_ej`, `verify_ek`, `verify_band`, `pipeline`,
the cited verify_* carriers) reference (a) source PATHS from the
ledgers and (b) SYMBOLS derived from filenames (`func_<addr>`,
`fn_<addr>`, section `.text.func_<addr>`). FG2 changes both.

| Option | What | Cost | Verdict |
|---|---|---|---|
| (a) Symbol aliases | keep `func_<addr>` as an alias of each new symbol in the object | low | REJECTED as the main mechanism: fn_ names stay in the shipped objects — the maintainer asked for a tree that does not look like a decompilation |
| (b) Runner updates | teach the ~6 live runners to resolve symbols via the rename map JSON | medium: one edit per runner + re-proof sample | part of the recommendation |
| (c) Ledger symbol field | FG2 writes `symbol` into each ledger `c_conversion` record; runners read symbol+source from the ledger, filename derivation becomes fallback only | medium: one derivation-site edit per runner, shared pattern | RECOMMENDED with (b): the ledger is already the record; the map JSON is generated FROM it at FG2 time |

FG2 proof obligations (non-negotiable, from the FG (S) precedent —
that rename kept module.bin byte-identical and the battery at
93/93 x3):
1. build_segment byte-compare for all three models: segment
   outputs identical to pre-rename (Gate B/custom confinement).
2. MagicPairing harness battery 93/93 x3.
3. The EL-era cross-era regression sample of cited verify_*
   runners re-run against renamed sources (7/7 identical verdicts
   was the EL bar).
4. `git mv` for every renamed/moved file so history follows.

Residual risks named: cwork tooling that greps `func_` filenames
outside the live runner set (evidence carriers — they keep working
against git history, and RESULTS-FG2 must list any that break);
the one multi-function source file in the S865 set (819 files /
821 records) needs its two symbols renamed in one pass.
