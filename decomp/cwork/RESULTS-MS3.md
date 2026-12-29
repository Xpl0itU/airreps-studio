# RESULTS-MS3 — Programme MS Phase 3: the 5 non-ports of the 485 IJ–IJ4 keeps

Task MS-C (2026-12-29). Worktree `msc-wt` on origin/main
1593f8904; the shared fork-rewrite tree (mid-rebase, another
tranche's) was only read, never touched. Ledger and census
files untouched; restatements are the payload
`decomp/cwork/adjudication-ms3.json` for the coordinator.

**Result: 2 of 5 resolved (both were already ported — census
error), 3 named non-ports stand, each with its exact blocker
re-verified fresh on the current tree/chain. No new port was
gated, no C source was removed, no port file was added.**

## 1. 0x0835be7c and 0x08364062 — RESOLVED: already IR2 ports

Blocker as found: IR7's pool builder classified both
`source-not-c` (`ir7/pool-dropped.json`) because at pool-build
time their ledger source of record was not a `.c` file, and
IR9's closing census carried them as non-ports.

Mechanism: both are landed Task IR2 Rust ports. RESULTS-IR2
tables them as keeps — 0x0835be7c `init_fixed_struct__0835be7c`,
35 comparable, 0 failures, blocks 1/1, C 64 B → Rust 46 B;
0x08364062 `first_set_bit__08364062`, 35 comparable,
0 failures, blocks 9/9, C 56 B → Rust 62 B — with PROMOTE rows
in `adjudication-ir2.json`. Task IT's clean-name migration
then renamed the entry symbols (`init_fixed_struct`,
`first_set_bit`) and repointed the ledger sources at
`src/rust/init_fixed_struct.rs` / `src/rust/first_set_bit.rs`,
which is why the pool builder saw a non-C source: the records
were already ported, not unportable.

Route taken: none needed. Verified on the current tree: both
files present, both compile in `make rust` (§gates), and a
full census cross-check (§3) finds both inside the 480 landed
ports. The drop reason no longer holds because it never held:
it was a pool-construction artefact. Payload rows in
`adjudication-ms3.json` restate the census classification
only; form, proof and source stand as IR2/IT left them.

## 2. 0x08209d9c — STANDS: callee name still unregistered

Blocker as found (re-verified fresh, MS-C): the shipped C
`src/app/0820/mode_set_state_byte.c` declares and calls
`build_and_send_record_3`. The current registry
(`decomp/cleanup/name-registry.json`) contains no such name:
absent from `by_clean_name`, from every entry's `symbol`, and
from `ambiguous_clean_names` (string search over the whole
registry file: 0 hits). The baseline leg re-run on the
in-worktree daemon fails exactly as IR6/IR7 recorded, in
`ft_formed._link_extract`:

```
RuntimeError: undefined symbol build_and_send_record_3 is not
an ext_<addr> binding, a registered clean name, or the
record's own func_ self-call
```

What the naming line has and has not done since IR9: IT's
registry census (`it/registry-census.json`, collision_detail)
derived `build_and_send_record_3` as a *candidate* clean name
for 0x08271cdc — the record's sole ledger call target — under
numeric disambiguation of the `build_and_send_record`
collision group. That candidate never landed: the registry as
built names 0x08271cdc `build_and_send_record` (basis: symbol)
and 0x0827b290 `build_and_send_record_2`. ML/MN's registry
state (B1 closed, 352 migrations) does not add a `_3` entry.

Exactly what is missing: a landed registry binding for
`build_and_send_record_3` — an entry (address, clean name,
evidence basis) in `name-registry.json`. The only evidence on
disk for the `_3` name is (a) the shipped C's own declaration,
which is the artefact under question, and (b) the superseded
IT census candidate, which the registry build itself did not
adopt. Coining the binding from (a) alone is the guess IR6
declined and MS-C declines again. The alternative route is
equally the naming line's, not the porter's: restate the
shipped C's callee declaration to the landed name
`build_and_send_record` (0x08271cdc) and re-certify the
baseline exact-hold through the naming route (the IT/MK
driver pair), after which the port gates normally — its body
is a three-arm mode dispatch with one 4-argument callee, no
other obstacle known. No port was written: without a baseline
leg there is nothing to gate against.

## 3. 0x082f7ec0 — STANDS: baseline still coverage-partial

Re-certification route tried (MM's route: fresh baseline on
the current standard chain, daemon built in-worktree, §gates).
Result, `ms3/table-082f7ec0.json`: baseline **coverage-partial,
22 comparable, 0 failures, blocks 8/12, candidate .text 160 B**
— byte-for-byte the IR7 figures (22/0, 8/12, 160 B), a third
deterministic reproduction. The standing (IJ3) is C-semantic,
23 comparable, blocks 12/12, so no port can be gated: the
harness still cannot cover the shipped C's own blocks. A port
was drafted to the v2 standard during the attempt and removed
when the baseline excluded, per IR discipline; the shipped C
is untouched.

The 4 unexercised blocks: the driver emits counts, not a
per-block list, so they are named here by their C-level
identity, from the source structure (the mechanism, not a
measurement): every uncovered arm sits downstream of the
callee-written frame readbacks — the record fields at
frame +996/+1000/+1004 are written by the callees through the
record pointer (`_frame + 984`), and the steering corpus
controls callee return values, not callee memory writes, so
arms keyed on readback values the zeroed frame cannot produce
(the `hi == lo` skip arm, the `u != 0` early-return arm in
combination, the a0/a1 null arms in combination, and the
no-clamp halfword arm) are the unreachable set. Corpus growth
that steers callee memory writes — the same capability gap as
§4's stack seeding, in miniature — is the named unblocker;
it does not exist in `fn_diff_test.py`'s current corpora.
This record was not in MM's 207-record re-certification
population; MS-C's fresh run is its re-certification, and it
does not certify.

## 4. 0x08223954 — STANDS: real-stack seeding not built; cost named

Not re-attempted: the brief forbids re-attempting under the
IR7 harness geometry, and MS-C did not. The changed-geometry
route is RESULTS-LX §5 item 2, real-stack seeding in LZ's
per-function differential tester (`cwork/tools/fn_diff_test.py`):
replay harvested entry states without frame relativisation —
harvested absolute SP, harvested leftover stack words in
place, compare extended to the outgoing stack area and the
callee-input descriptor region, harvest watching RAM-copy
entries as well as flash entries.

Honest cost assessment, against this one record:

- Build cost: one harvest boot per package (~2–6 min emulator
  time, LX's estimate) plus a new non-relativising runner mode
  in the tester (a flag, the widened compare window, and the
  RAM-copy watch — LX's `lx_break.ts` shows the capture shape
  exists, but it is a boot-trace tool, not a tester mode). This
  is a tranche-scale change to a second instrument (the LZ
  tester), not a change to the fw-opt formed chain that gates
  IR ports; the port would additionally need the IR gate to
  accept the new tester's verdicts, a chain decision no tranche
  has taken.
- Yield risk, named in LX §5 itself: per-record real-stack
  cases exist only for records the boot actually enters. No
  artefact on disk shows 0x08223954 entered by the boot
  trajectory (no hit in `cwork/lz/` harvest material), so
  after building the whole change the record may still get
  zero cases — the singleton boot leg would remain its only
  placement-level evidence, and the IR7 discard (gate bytes
  read from the harness-poked stack-argument area above the C
  frame; variant FAIL 36/1, blocks 4/5 vs baseline 37/0, 5/5)
  would stand untested rather than overturned.

Verdict: disproportionate for one record, and quite possibly
zero-yield for it. Left standing, C untouched, discard stands.
What the change would take, if a future tranche wants it for
the class (not this record alone): the three items above,
plus a boot-entry census proving which stack-geometry
records the trajectory enters before any per-record work.

## 5. Denominator restated

Census cross-check run fresh for MS-C: every file in
`decomp/src/rust/*.rs` mapped to its stock address (header),
and every `adjudication-*.json` payload row with a Rust
source mapped likewise. Both sets: **480 distinct addresses,
identical both ways, no duplicates, no orphans** — and the
set includes 0x0835be7c and 0x08364062 and excludes the other
three of the five.

So IR9's closing arithmetic (480 landed + 5 non-ports = 485)
double-counted the two IR2 records: they sit inside the 480
and were listed again among the 5. Restated pool accounting:

- **480 of 483 distinct IJ–IJ4 keep records ported (99.4%)**;
- 3 named non-ports stand: 0x08209d9c (§2), 0x082f7ec0 (§3),
  0x08223954 (§4);
- the headline "485" overstates the distinct pool by exactly
  the 2 double-counted records, unless 2 further unported
  records exist outside the five — none appear in the
  file/payload census above. The coordinator owns the ledger
  side of this restatement; MS-C delivers the payload and
  this note, and does not edit the ledger.

Widened-remit review: no record was ported in this task, so
no divergence list arises. **Deliberate divergences: none.**

## §gates

- Daemon: built in-worktree via `decomp/tools/ae2run/build.sh`
  (native), binary md5 `f62b722dba3ab5d5d9d03ad54ac30843`,
  host stamp written by the build; never the iv4-wt binary.
  Cross-validation: the chain admitted the binary and the
  0x082f7ec0 baseline leg ran end-to-end on it (541 s wall
  including admission, under sibling-tranche host contention;
  build log kept locally at `ms3/daemon-build.log`,
  gitignored). The untracked admission corpus
  `decomp/cwork/fp-band1/` was copied into the worktree per
  the IR9 precedent (untracked artefact, not committed).
- Baseline reproductions: 0x082f7ec0 coverage-partial 22/0,
  blocks 8/12, 160 B (third deterministic reproduction of the
  IR7 figures); 0x08209d9c baseline leg fails in
  `_link_extract` with the verbatim error in §2.
- `make rust` (RUSTC=$HOME/.cargo/bin/rustc) in the delivered
  tree: "rust: all ports compile" — all 480 port files,
  including `init_fixed_struct.rs` and `first_set_bit.rs`.
- Census cross-check: port files vs adjudication payloads,
  480 = 480 distinct addresses, exact set equality (§5).
- Name scrub over RESULTS-MS3.md, adjudication-ms3.json and
  `decomp/cwork/ms3/`: 0 hits (pattern read from the scrub
  file, never printed).
- Confinement: this task changes no file under `decomp/src/`
  (the one drafted port was removed before delivery); the
  standing segment is therefore unmoved by construction —
  no segment build was re-run, and none is claimed.
- Ledger/census: untouched. Push: worktree branch pushed to
  origin/main and verified by content (see delivery note in
  the task report).
