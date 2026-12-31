# TASK OD-P1a — full-contract Blood port of census.py: RESULTS

**Verdict: FULL CONTRACT PROVEN on Blood 0.0.28.**

Scratch: `~/workspace/airreps/nz-scratch/od/p1a/`. Port: `censusfull/main.blood`
(sha256 cbcadc276cddf77edae837555e06c76fee08aa0f9a2e75707707fc363dab0c76),
binary `censusfull/censusfull` (263,656 B, sha256
ab23c2337b48b7ac4301c179bf92d0df277c90ef44ae9237c3e4e1ff88be312f). Nothing
committed to the repo; the coordinator lands.

## Blood 0.0.28 verification + install

- Release record: anomalyco/blood release v0.0.28 (published 2026-12-30),
  https://github.com/anomalyco/blood/releases/tag/v0.0.28
- Downloaded `SHA256SUMS.txt` from that release; linux-x86_64 archive entry:
  `6722f48ec0407017595c0539682077132385607710f1657e3766884a6483365b`.
  Downloaded archive `sha256sum -c`: **OK**. `UPGRADE.md` and `api-diff.txt`
  also verified OK against the same sums file (the other listed files were
  not downloaded). Release page gives SHA256SUMS.txt's own sha256 as
  `52d9e93dadad7a858957e3ec37fc831cbd6251f8b777c04eb5026dcd41285f61`.
- Installed durably at `~/workspace/tools/blood-0.0.28`:
  `blood 0.0.28 (#de7e0ab5, store vintage #b6a0044a)`. Archive kept in
  `~/workspace/tools/blood-dist-0.0.28/`. Blood 0.0.27 at
  `~/workspace/tools/blood` left intact.
- api-diff 0.0.27→0.0.28 grep: no `std.json` / Cursor / BTreeMap signature
  changes (changes are ui.Input, mcp additions).

## NZ blood-census re-verified under 0.0.28 (version-churn evidence)

W1's unmodified `w1/census/{main.blood,package.blood}` copied to
`reverify/`, built with 0.0.28 (`blood load` ok, `blood build --release` ok,
binary 200,104 B, byte-size identical to the 0.0.27 build). Checker verbatim:

```
$ python3 w1/check.py census od/p1a/reverify/census
PASS census: all outputs equal (primary pairs=219)
```

**No breakage.** (The 0.0.27 bench binary passes the same checker.)

## The full contract (derived from the Python source)

References: the Python reference driver `nz-scratch/w2/pyref/census.py`
(the census.py summary aggregation over `decomp/ledger.json`, copied
verbatim by NZ-W2), the Rust full port `nz-scratch/w2/rust/src/bin/census.rs`,
and `translate_runtime` in `decomp/tools/census.py` itself.

CLI: `censusfull <ledger.json>` → one line of canonical JSON on stdout
(keys sorted, separators `,`/`:`, trailing newline), 16 top-level keys:
address_max, address_min, byte_compare, caller_count_total, calls_total,
confidence, dissolved, evidence, leaf, leaf_confirmed, named, size_buckets,
size_total, tier, total, with_c_conversion. Per record (values of the
top-level object): confidence/tier counted by string value (`""` if
missing/non-string), evidence counted per element, byte_compare counted
when its value is a string, leaf/leaf_confirmed, named (name present and
not null), with_c_conversion / dissolved (key present, any value incl.
null), size_total + census size buckets (`<=16, 17-32, 33-64, 65-128,
129-256, 257-1024, >1024`), calls_total (array length), caller_count_total,
address_min/max (empty ledger → 0,0).
Second mode: `censusfull --translate <addrs.json>` → JSON array of
`translate_runtime(addr)` or `null` (WINDOWS bases
[67108864, 337641472, 337669408], flash [137635880, 137598176, 137626112],
sizes [148428, 27936, 8864]; result kept only inside
[136093696, 136093696+1691648)).

The port parses the nested ledger itself with `std.json.Cursor`
streaming (no pre-flattening, no DOM), counts with `std.BTreeMap`
(bytewise-sorted = Python `sort_keys` order), and emits Python
`json.dumps(ensure_ascii=True)` escaping byte-for-byte (hand-written
escaper incl. surrogate pairs; probe-verified `std.json.push_str` does
NOT escape non-ASCII, so it is not used for keys).

## Differential evidence (checker never tuned; `check_all.py`, `differential.log`)

Byte-identical (exit 0, all three implementations) on:

| input | py==rs | py==blood | rs==blood |
|---|---|---|---|
| real ledger.json (11,650 rec, 7,047,313 B) | SAME | SAME | SAME |
| ledger10x.json (116,500 rec, 63,335,490 B) | SAME | SAME | SAME |
| empty `{}` | SAME | SAME | SAME |
| single-min (address only) | SAME | SAME | SAME |
| single-full | SAME | SAME | SAME |
| missing-fields (null name, null c_conversion, dissolved:false, calls:null) | SAME | SAME | SAME |
| bigstrings (1 MB confidence string, 500 KB evidence string) | SAME | SAME | SAME |
| dupkeys (duplicate keys, last wins) | SAME | SAME | SAME |
| unicode (é, ü, 😀 in confidence/tier/evidence/byte_compare) | DIFF | **SAME** | DIFF |

translate mode: 16,667 addresses (window bases/ends ±1, flash bounds, 0,
−1, 0xFFFFFFFF, all 11,650 ledger addresses, 5,000 seeded randoms) vs
`translate_runtime` extracted verbatim from census.py (`translate_ref.py`):
**byte-identical** (83,372 B, `cmp` clean).

Real-ledger output (all three, identical bytes):
`{"address_max":137784280,"address_min":136093696,"byte_compare":{"FAIL":1,"PASS":999},"caller_count_total":6926,"calls_total":30554,"confidence":{"confirmed":1369,"heuristic":1173,"probable":9108},"dissolved":374,"evidence":{"call_target":1355,"call_target_h":1094,"call_target_p":5360,"known":8,"pointer_target":4593,"prologue_scan":988,"vector_table":10},"leaf":2930,"leaf_confirmed":260,"named":8,"size_buckets":{"129-256":1563,"17-32":1302,"257-1024":1181,"33-64":2421,"65-128":2573,"<=16":2336,">1024":274},"size_total":7646714,"tier":{"byte-identical-recompiled":999,"decompiled-to-C":12,"identified/bounded":10638,"semantically-verified-only":1},"total":11650,"with_c_conversion":11650}`

### Reference divergences (NOT Blood gaps)

On wrongly-typed fields the two references disagree with each other, so
no single output can match both; these inputs are outside the real
contract domain (every real ledger field is correctly typed):

- unicode keys: Python escapes non-ASCII (`\uXXXX`), Rust emits raw
  UTF-8. Blood follows the Python original → Blood==Python.
- `div-nullconf` (null confidence/tier/byte_compare): Python counts a
  `"null"` key; Rust and Blood count `""` / skip → Blood==Rust.
- `div-sizenull` (null size/caller_count): Python crashes (exit 1,
  TypeError); Rust and Blood default 0 → Blood==Rust.
- `div-types` (int confidence, float size, string evidence/calls,
  leaf=1, int byte_compare, caller_count=−5): Python counts int keys,
  char-iterates strings, truthy leaf, float size_total 1.5. Rust and
  Blood use typed defaults on all of those; the one sub-field where
  Blood differs from Rust is caller_count_total: Blood −5 (== Python,
  i64 sum), Rust 0 (`as_u64` rejects negatives).
- malformed JSON / top-level array: all three fail with empty stdout
  (exit py 1, rs 101 panic, bl 1) — crash-parity in effect.

## Soak + RSS (`soak.py`, `rss2.py`, `soak.log`)

20 reps of the Blood port on ledger10x.json: **all exit 0, exactly 1
distinct output hash, equal to the Python expected sha256
`4b6eece5f414a998854e1076c8eae767a128eda494a1a058fa4412c7695912b7`**.
Zero crashes, zero drift.

Peak RSS (per-PID VmHWM polled at 1 ms; `getrusage(RUSAGE_CHILDREN)`
proved unreliable in this sandbox — identical values across different
binaries — and `/usr/bin/time` is absent):

| corpus | Blood | Rust |
|---|---|---|
| ledger10x (61 MiB) | 63,704–63,796 KiB (~62.2 MiB), 3 reps | 378,864–378,956 KiB (~370 MiB), 3 reps |
| real ledger (7.0 MiB) | ~8.7 MiB, 5 reps | ~40.5 MiB, 5 reps |

Blood streams the input (Cursor); Rust materialises a serde_json DOM.

## Benchmark — the replacement census row (full contract, like-for-like)

Method NZ-style: route 1 = `bench.py`, interleaved rotating order, 7
reps, `perf_counter`, medians, output byte-equality asserted on every
timed rep; startup = spawn + empty-ledger input. Route 2 = `recheck2.sh`,
bash `date +%s%N`, 5 sequential reps. Box load ~15–22 (route 1) and
~16–17 (route 2); absolute seconds are contention-inflated, within-run
medians are the comparison. Raw data: `bench-results.json`.

Route 1 medians, seconds:

| workload | phase | Python | Rust | Blood |
|---|---|---|---|---|
| census-full | startup (empty ledger) | 0.2206 | 0.0191 | 0.0078 |
| census-full | steady (real ledger, 11,650 rec) | 0.6474 | 0.2584 | 0.1892 |
| census-full | steady (10×, 116,500 rec) | 13.8969 | 13.7175 | 2.8983 |

Plain direction: startup — Blood fastest, 28× vs Python, 2.4× vs Rust.
Steady real — Blood fastest, 3.4× vs Python, 1.4× vs Rust. Steady 10× —
Blood fastest, 4.8× vs Python, 4.7× vs Rust.

Route 2 medians (seconds): startup py 0.800 / rs 0.033 / bl 0.109;
steady real py 1.918 / rs 1.402 / bl 0.671 (Blood 2.9× vs Python, 2.1×
vs Rust); steady 10× py 17.324 / rs 14.300 / bl 3.805 (Blood 4.6× vs
Python, 3.8× vs Rust).

≥10× audit: the only ≥10× cell is startup vs Python (28× route 1).
Route 2 re-derivation: 7.3× (0.800/0.109) — direction holds, magnitude
is load-dependent (route-2 sequential runs caught a load spike; Blood's
own startup runs were 99–185 ms there vs 7.8 ms median interleaved).
Skipped-work audit: the startup phase is spawn + a 2-byte `{}` input by
definition — there is no aggregation work in it to skip; the figure is
interpreter spawn vs static-binary exec. No steady-state cell reaches
10×, none reaches 50×, and every timed rep asserted full-contract
byte-identical output, so no steady figure is contract-inflated. This
row replaces NZ's flagged reduced-contract census row (Blood 0.0318 s
route-1 for 7 aggregates over 690 KB pre-flattened input); the honest
full-contract steady figure is 0.1892 s — Blood still fastest of the
three, by 3.4×/1.4×, not 41×.

## Friction (0.0.28, concrete)

1. `blood load`/`build` wall time under box load: 63 s + 49 s for the
   trivial reverify package (user time <1 s — contention, not compiler
   work). Later loads 1–3 s.
2. `std.json.Cursor.as_i64` on a non-integer number (`1.5`) fails
   `std.json.Bad` instead of returning an Option — the port wraps it in
   try/catch to get Rust's `as_i64().unwrap_or(0)` semantics.
   `Cursor.next_elem` on a non-array likewise fails; kind-check first.
3. `std.json.push_str` emits raw UTF-8 (no ensure_ascii escaping) —
   matching Python's canonical output needs a hand-written escaper
   (done, ~25 lines, probe-verified incl. astral-plane surrogates).
4. BTreeMap.insert takes keys by `move`; a read-parameter key must be
   `.clone()`d at insert (checker says so, fix is mechanical).

Skipped: no other NZ Blood targets re-verified under 0.0.28 (only
census was in scope); duplicate-key handling verified only for the
last-wins cases in `edges/dupkeys.json`.
