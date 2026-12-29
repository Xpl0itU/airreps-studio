# RESULTS-MO — snapshot 3's top outliers chased

**Every instruction count in this report is an EMULATOR
number**: executed-instruction counts under Unicorn (the
ae2run daemon), measured on MJ's counting route
(RESULTS-MJ §2: iu_driver capture wrapper, counting
daemon pinned via AE2RUN_BIN, ratios over the case-key
intersection of the C and RS legs). Instruction counts
are not hardware cycles (RESULTS-MJ §7 applies
verbatim).

## §0 Method and the pre-registered keep rule

ME's method, unchanged (RESULTS-ME §0): each record's
standing port was re-run through the counting route in
this tree before any fix was attempted; a fix is kept
only if (a) the exact-hold gate passes — driver verdict
C-semantic (the standing tier), comparable EQUAL to the
standing port's baseline, 0 failures, blocks_covered ≥
baseline — and (b) the recounted RS instruction total
over the intersection drops by ≥10% relative to the
standing port's. Discards restore the standing port
byte-identical. All fixes attempted here are
behaviour-preserving; no deliberate divergences.

Daemon: the IU/LB/MJ counting build of the ae2run
daemon (`decomp/tools/ae2run/target-iu/release/ae2run`,
sha256 `70316643…`), copied byte-identical from the
shared tree into this worktree and pinned per run via
AE2RUN_BIN — the same build that produced snapshots
1–3. It is **not** the LV-pinned iv4-wt binary
(sha `dfbca956…`) that RESULTS-MF §2 found dying with
SIGILL on this host; that binary was never used here.
Validation of the build on this host: all eight
examined records' baselines reproduce MJ's stored
figures to the digit (driver aggregates and recount
totals alike, §1/§3), with 0 cross-leg original-count
mismatches and 0 per-case status mismatches on every
recount.

## §1 Results (emulator numbers)

| record | ratio before | ratio after | RS insns before → after | Δ | .text before → after | verdict |
|---|---|---|---|---|---|---|
| 0x082131d4 | 2.3094 | **1.1320** | 3,919 → 1,921 | −51.0% | 62 → 84 B | keep |
| 0x082ee9f8 | 2.0147 | **1.4523** | 824 → 594 | −27.9% | 62 → 58 B | keep |
| 0x081f2e9c | 1.8931 | **1.1042** | 5,685 → 3,316 | −41.7% | 82 → 84 B | keep |
| 0x0824b828 | 1.5574 | **0.2459** | 19,570 → 3,090 | −84.2% | 144 → 80 B | keep |
| 0x081d1738 | 3.0000 | — | 114 | — | 6 B | class C, inherent — left alone (§3.1) |
| 0x081d7d6e | 3.0000 | — | 309 | — | 6 B | class C, inherent — left alone (§3.1) |
| 0x0833e464 | 1.8308 | — | 476 | — | 66 B | class B/D composition — left alone (§3.6) |
| 0x081df6e0 | 1.6810 | — | 1,765 | — | 50 B | class B/D composition — left alone (§3.7) |

All four fixes hold their standings exactly (gate
figures in §3 per record) and are installed in
`decomp/src/rust/`. Payload: `adjudication-mo.json`
(4 PROMOTE restatements). Snapshot 3's max (3.0) is
not a defect: it is the class-C leaf tax on two
already-empty function bodies (§3.1), and it stands.

## §2 Selection over the >1.25 band (82 records)

Examined at disassembly level: the two mandated
records holding the snapshot max, plus six further
records — the four highest-ratio band records not
already classed by IU/ME/LO (0x082131d4, 0x082ee9f8,
0x081f2e9c, 0x0833e464), the band's largest absolute
instruction excess (0x0824b828: RS − C = 7,004 insns
over 103 cases, the band maximum by that measure),
and the band's highest-ratio IR8 record (0x081df6e0).
Of the eight: four carried an individually defective
form and were fixed (§3.2–§3.5); four are
class-inherent and were left alone with the evidence
stated (§3.1, §3.6, §3.7).

Not chased, by the brief's rule or by prior naming:
the class-C pair 0x0828ca60 / 0x08294d14 (2.5, IU §6
F1 class, rejected by ME §3); IU's four class-D
members 0x081f4838 / 0x0820f2dc / 0x08210a60 /
0x082e28c4 (fixed-address rematerialisation, no
recipe-level F2 adoption — RESULTS-MJ §6);
0x0821480c (ME's fix landed; its residual gap is
named recipe-level in RESULTS-ME §2.2); 0x08266534
(LO-convicted at placement, and its snapshot-3 ratio
movement is the corpus-drift class — RESULTS-MJ §6 —
so the figure is not a port observation). The
remaining 66 band records (ratios 1.25–1.72) were not
individually examined: no per-record defect evidence
exists for them in the snapshot data, and their range
is where IU's class B (rustc branch/epilogue style,
24 of snapshot 1's 31 outliers) dominates; chasing
them without a defect hypothesis would be the
class-chasing this task excludes.

## §3 Per record

### §3.1 0x081d1738 and 0x081d7d6e — the snapshot max is class C, inherent

Baselines reproduced exactly (0x081d1738: C-semantic,
38 comparable, 0 failures, 12/12 blocks, C 38 / RS 114;
0x081d7d6e: C-semantic, 103 comparable, 0 failures,
1/1 blocks, C 103 / RS 309).

Cause, from the disassembly of both legs: the C
candidates compile to a single instruction, `bx lr`
(2 B .text, 1 executed instruction per case). The
ports' sources are already the bare return — the body
is `a0`, no unsafe, no callees, nothing left to
remove — and their objects are the three-instruction
frame-pointer sequence `push {r7, lr}` / `mov r7, sp`
/ `pop {r7, pc}` (6 B, 3 executed instructions per
case). The entire 3.0 ratio is that prologue: the
thumbv7em-none-eabi target specification's
`frame-pointer="all"` attribute, IU's class-C
trivial-leaf tax. ME §3 proved the proposed remedy
inert on this toolchain (`-C force-frame-pointers=no`
cannot override the target attribute; the class-C
pair's objects were byte-identical with and without
the flag), and the only remaining lever — a custom
target JSON — is a recipe change for the whole port
population, out of this task's scope; F1 stays
rejected. There is no source-level defect in either
record: the body is already empty. Both are left
alone, with this disassembly as the evidence.

### §3.2 0x082131d4 (table_find_word_entry) — 2.3094 → 1.1320

Cause (disassembly of the standing port vs the C
leg): the C source's fixed-trip scan loop is unrolled
by GCC into four sequential load/compare probes
(~3 insns per probe). The port kept the loop in Rust
source, and rustc kept it as a loop: per probe it
executes the load and compare plus index increment,
bound compare, pointer bump and a predicated exit
(~7 insns), on top of a wider prologue. Per case:
C ≈ 15 insns, RS ≈ 34.7.

Fix: the four probes unrolled in the source to the
C's sequential-probe shape — the same volatile reads
in the same order, stopping at the same match, the
notify call's index now a per-arm literal. Gate:
C-semantic, 113 comparable (= baseline), 0 failures,
6/6 blocks; RS 3,919 → 1,921 (−51.0%), ratio
**1.1320**; .text 62 → 84 B (unrolling buys
instructions with bytes, as in ME §2.2; the series'
metric is instructions). The fixed object shows the
four probes at entry offsets +16/+40/+64/+88, the C's
own chain.

### §3.3 0x082ee9f8 (init_buffer_descriptor) — 2.0147 → 1.4523

Cause: the descriptor's three zeroed words at
+16/+20/+24 are stored by the C as three single word
stores; the port stored them through a 3-iteration
loop (five instructions per word: store, index add,
bound compare, branch, plus setup). The store path is
taken by most of the 30 cases; per case C ≈ 13.6,
RS ≈ 27.5, and the loop accounts for ~12 of the ~14
difference (the rest is the by-now-familiar prologue
and guard-form residue, not chased).

Fix: the three stores written explicitly. Gate:
C-semantic, 30 comparable (= baseline), 0 failures,
9/9 blocks; RS 824 → 594 (−27.9%), ratio **1.4523**;
.text 62 → 58 B. The volatile store sequence is
unchanged; the fixed object shows the three single
`str` stores at +16/+20/+24.

### §3.4 0x081f2e9c — 1.8931 → 1.1042

Cause: on the success path the C writes the object's
seven zero header bytes at +4..+10 as seven single
byte stores; the port wrote them through a loop
(four instructions per byte: store, index add, bound
compare, branch). Per case C ≈ 28.9, RS ≈ 54.7; the
loop costs ~21 insns on every write-path case (the
remaining gap is the class-D movw/movt constant
materialisation in the call setup, not chased).

Fix: the seven stores written explicitly, in the
standing order. Gate: C-semantic, 104 comparable
(= baseline), 0 failures, 3/3 blocks; RS 5,685 →
3,316 (−41.7%), ratio **1.1042**; .text 82 → 84 B.
The volatile store sequence is unchanged; the fixed
object shows the seven single `strb` stores.

### §3.5 0x0824b828 (nvkey_f082_write_0x55) — 1.5574 → 0.2459

Cause: the port built its 16-byte stack buffer with a
16-iteration volatile zero loop (~5 insns/byte) and
then laid the three argument words in through three
4-iteration `to_le_bytes` byte-copy loops
(~6 insns/byte) — ~150 instructions of frame
construction per call, against the C's wide stores
(`strd` + `str` over the filled frame). Per case:
C ≈ 122, RS ≈ 190; this record also held the band's
largest absolute excess (7,004 insns).

Fix: the buffer is a `MaybeUninit<[u32; 4]>` laid
down with four volatile word stores (the three
argument words, a zero word at +12) plus the
volatile 0x55 byte store at +7 — the C's own
wide-store shape over a function-owned frame (the
ME §2.4 shape). Every byte of the 16 is still
written before the address escapes, and the byte
contents are the standing port's, byte for byte
(the standing port already differed from the C in
the never-observed bytes +12..+15 — 0 against the
C's 1-fill — and held its standing; the fix keeps
the port's contents). Gate: C-semantic, 103
comparable (= baseline), 0 failures, 1/1 blocks;
RS 19,570 → 3,090 (−84.2%), ratio **0.2459**;
.text 144 → 80 B. The fixed object lowers to four
plain `str` stores and one `strb` — no loops, no
helpers. The sub-1.0 ratio is not a divergence: the
C leg's own dominant cost is its 17-iteration fill
loop (~102 of its ~122 insns/case) filling bytes
that its wide stores then overwrite and the callee
never reads beyond byte 7; the port's
write-every-byte invariant is simply discharged
more cheaply.

### §3.6 0x0833e464 — examined, class-inherent, left alone

Baseline reproduced exactly (C-semantic, 36
comparable, 0 failures, 5/5 blocks; C 260 / RS 476,
ratio 1.8308). The source is a direct minimal
transcription — two FFI calls and a dead volatile
load, no loops, no per-call construction. The
per-case delta (~6 insns: RS ≈ 13.2 vs C ≈ 7.2) is
fully accounted at disassembly level by recipe
classes: a five-register push with r7 setup and an
extra callee-saved (fp) spill/restore against the
C's `push {r3, r4, r5, lr}` (+3), movw/movt constant
pairs against the C's literal-pool loads on the null
path (class D, +2 there), and a cbz-plus-branch
layout against the C's cbnz fallthrough (+1 on the
common path). No source-level waste exists to
remove; left alone.

### §3.7 0x081df6e0 (range_check_or_report) — examined, class-inherent, left alone

Baseline reproduced exactly (C-semantic, 104
comparable, 0 failures, 4/4 blocks; C 1,050 /
RS 1,765, ratio 1.6810). The source is minimal — a
two-term range test, one FFI call on the report
path. The in-range return path measures within ~1
instruction of the C's; the delta concentrates on
the report path, where it is the frame setup, the
movw/movt materialisation of the two report
constants against the C's pool loads (class D), and
the ldmia epilogue — the class B/D composition.
No source-level defect; left alone.

## §gates (Ship-It)

(a) Baselines reproduced before fixing: all eight
    examined records reproduce MJ's stored rows to
    the digit (driver verdict aggregate and recount
    totals over MJ's stored C-leg captures; 0
    cross-leg original-count mismatches, 0 per-case
    status mismatches on every recount). Every kept
    fix was re-gated on its final delivered bytes
    (the installed sources, byte-identical to the
    gated variants — cmp-verified): the §1/§3
    figures are from those runs and match the
    variant runs exactly.
(b) Counts re-derived from the raw captures with
    LB's own intersection arithmetic (mo_run.py
    replicates lb_run.analyse / me_ratio.by_key
    against MJ's C-leg captures).
(c) Sources: `make rust` over the whole tree with
    the four fixes installed — "rust: all ports
    compile". Per-object symbol audit on the four
    fixed ports (mo_audit.py): exactly one defined T
    entry symbol each; undefined symbols are only the
    records' own ext_ callee bindings (identical
    surface to the standing ports); zero references
    to __aeabi_memcpy/memset/memclr*, panic_bounds_
    check, unwrap_failed, copy_from_slice or sort
    machinery. The three new tools (mo_run.py,
    mo_objdump.py, mo_audit.py) compile clean
    (py_compile).
(d) Name scrub: 0 hits across the four installed
    sources, adjudication-mo.json, this report and
    the MO tooling (pattern read from the scrub
    file, never printed).
(e) Confinement: `build_segment.py --model 865
    --baseline custom` — "confinement_pass": true,
    built sha
    3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148,
    the standing segment sha, unmoved (the fixes
    touch no placed C; the ports' own placement is
    the package path's).

Artefacts: decomp/cwork/mo/ — mo_run.py (one-record
counting-route runner against MJ's C-leg captures),
mo_objdump.py (chain-recipe disassembly helper),
mo_audit.py (per-object symbol audit), cap/ (per-leg
captures for every run: base/fix/final per examined
record), obj/ (C/RS/fixed disassembly listings),
variants/ (the four kept fix sources; the installed
files in src/rust/ are byte-identical copies). The
ledger was not touched; integration of
adjudication-mo.json is the parent's.
