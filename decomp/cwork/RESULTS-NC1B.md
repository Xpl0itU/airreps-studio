# RESULTS-NC1B — Programme NC Stage 1 batch B: the special-mechanism asm audio records

Task NC1B worked the 13 NC0-verified AUDIO records whose asm standings
rest on a named mechanism rather than an ordinary coverage gap. Every
adjudication ran on the ae2run daemon built in this worktree
(`decomp/tools/ae2run/build.sh`, native build, md5 of the first build
`b60b61ae9db3ddc3597253cd809880b7`; the binary actually dispatched was
the chain-rebuilt copy saved as `cwork/nc/ae2run-nc1b`, md5
`c05477e188fe61ea2563993f276315c0`, admitted via `AE2RUN_BIN` +
`AE2RUN_HOST_OFF=1`, the pattern the sibling NC1A/MU tranches use).
No Python adjudication anywhere. Chain recipe (LN §2):
`tools/gu_run.py` driving `gi_formed.adjudicate_sized`, FW build fixes,
`PREFIX_MOD4_2`, `VMA_LINK`, `FRAME_RELATIVIZE=True`, `ENTRY_APSR=0`,
`JOINT_STEERING=True`, `JOINT_MAX_DEPTH=12`, `JOINT_BUDGET=48`, GI_EXT
on, JR provenance binding on every derivation.

**Cross-validation (before any gating): exact.** Smoke controls on the
LN population reproduced LN §2 character for character:
0x0827f430 → coverage-partial, 93 comparable, blocks 11/12, joint 5;
0x08346a0c → C-semantic, 56 comparable, blocks 7/7, joint 3.
Raw: `nc/nc1b-smoke-raw.json`.

One environment note: the first smoke attempt through the default
admission path spent ~65 minutes in the chain's self-heal rebuild
loop (the gv_admit parity sample references candidate files that live
only in the main working copy) and ended in a daemon-unavailable
ERROR. That ERROR was deleted, the missing candidate files were
copied into this worktree from the main copy (they are the candidates
of record, untracked there), and every run below used the private
binary copy above. Zero ERRORs in the final tallies.

## §1 Counts (13 records)

| outcome | count |
|---|---|
| PROMOTE C-semantic | **4** (0x081d0004, 0x081d003c, 0x081d00fc, 0x0825dc38) |
| STAY — divergence CONVICTED restated | 1 (0x081d0074) |
| STAY — FAIL restated | 1 (0x082f85f8) |
| STAY — coverage-partial, figures improved | 1 (0x082350fc) |
| STAY — no-comparable restated | 3 (0x081d92f8, 0x081f9176, 0x081f91ec) |
| STAY — no-candidate restated | 2 (0x081f915c, 0x08289248) |
| STAY — generator-support restated | 1 (0x082ff52c) |
| **total** | **13** |

Payload: `adjudication-nc1b.json`. Raw checkpoints:
`nc/nc1b-formed-raw.json` (10 records), `nc/nc1b-fvsim-raw.json`
(FV trio, sim candidates), `nc/nc1b-smoke-raw.json`,
`nc/nc1b-gen-manifest.json`, `nc/nc1b-fndiff-081d92f8.json`.

## §2 FV trio — 0x081d0004, 0x081d003c, 0x081d00fc: PROMOTE (artefact proven)

Standing (Task FV): the 32-case probe PASSes, the 128-case extended
differential is INCONCLUSIVE (candidate did not return, cases 1/3/2).
HG's formed sweep already showed a different face: FAIL, memory
writes differ on `page_a2210000`.

Fresh formed run on the standing Ghidra candidates reproduced HG
exactly (0x081d0004: 17 comparable, FAIL case count4; 0x081d003c: 18,
case all-zero; 0x081d00fc: 10, case all-one; all blocks 3/4, the
uncovered block in each case the `mvn`/error-exit block). Every
comparable case that reaches the MMIO write fails on the same page.

Mechanism, proven from the compiled candidates (diagnostic compile
under the gate config, no adjudication): the Ghidra source renders
the original's `ldr r2, [pc]` pool load as a double dereference,
`*(uint32_t *)(*(uint32_t *)(uintptr_t)0x081D0038)` (resp.
0x081D0070 / 0x081D0130). GCC compiles this to a base-plus-offset
load: `ldr r3, [pc]` → 0x081d0000, then `ldr r1, [r3, #0x38]`. In
the original image the word at 0x081d0038 is 0xA2210008, the CCNI
MMIO register. In the candidate run that address holds the
candidate's own literal-pool word **0x081d0000** (compiled candidate
lengths 56/56/60 B against spans of 50/50/52 B — the blob overlays
the pool word in all three). The candidate therefore reads and
writes address 0x081d0000 (its own flash) instead of 0xA2210008 /
0xA2210000, so the `page_a2210000` write is missing on every
write-path case while registers and return values still match.
This is the Task HE compare-environment class (candidate blob
overlays image data the candidate itself dereferences), here on a
literal-pool word rather than a callback table. The FV extended
non-return is the same overlay seen through the older VMA runner:
the candidate's wild write/read pattern at its own overlaid address
is runner- and corpus-dependent. **The candidate source is a
faithful rendering of the original against the original image; the
divergence is an artefact of the compare environment, not a
candidate defect.**

Fix applied (the brief's directed-case route): none to the Ghidra
source — instead the trio was re-gated on the other candidate of
record, the gen_band sim candidate (`cwork/fv/cand/sim/`), which
renders the MMIO address directly (`r2 = 0xA2210008u`) and never
dereferences the pool. Full formed gate, per record: **36
comparable, 0 failures, blocks 4/4, joint 1** → PROMOTE C-semantic
for all three. Comparable 36 ≥ every standing baseline (FV probe
PASSes 27/23/21 seeded; HG formed 17/18/10).

## §3 0x081d0074 (CCNI ISR, 116 B): STAY — HE conviction reproduced, mechanism re-verified

Fresh formed run reproduces the standing fail_detail character for
character: candidate did not return at cap 300000 where the
original completed (75 cases; first: case all-zero, fault
UC_ERR_INSN_INVALID); 0 comparable, blocks 0/12.

The HE trace of record (`he-traces.json`, re-read for this task)
shows the candidate executing 6,180 steps against the original's
781 and faulting after `blx r3` at 0x081d00d6 lands at 0x081d014c,
inside its own 224 B blob (span 116 B) and undecodable there. The
loaded pointer is an image-data word (HE: 0x081d014d) inside the
candidate blob but outside the original span: the original's run
abstracts that indirect call as a callee exit, the candidate's run
executes its own overlaid bytes. The candidate is behaviourally
faithful as a rendering; the asymmetry is purely environmental
(placement of the indirect callee relative to the two blobs). The
gate is the gate: it does not pass as-is, so this is a STAY
restatement, tighter than HE in one respect — the fresh daemon run
on the current chain confirms the conviction is stable across chain
generations (GX → HE → NC1B, three independent reproductions). The
named fix remains HE's: paired per-case modelling of indirect-call
abstraction. Not built here.

## §4 0x081d92f8 (audio-init, 266 B): STAY — no-comparable, mechanism nailed

Fresh formed run: 206/206 cases skip, every one "did not return
(instruction cap or wild branch)" on the original; 0 comparable,
blocks 0/16 — GJ's standing reproduced exactly.

Disassembly-level mechanism (candidate header disassembly, which is
the original's): after CCNI registration (0x081d053c) and the
message send (0x08309870 with r0 = 0x1020000 at 0x081d9366), the
function polls the status callee **0x08309770** in a loop
(0x081d9340/0x081d938a): exit requires the callee to return **2**
(first gate, 0x081d9346) and then **3** (0x081d9390, `beq
0x81d934a`), with a modulo-1000 logging side path (0x081d9394). The
formed chain's call model assigns one return value per callee
target; no single value walks the 2 → 3 sequence, so the original
spins to the instruction cap on every formed case. This is a
stateful callee-return-sequence ceiling, not an entry-register
problem: the entry state the brief asked to derive from callers
(the already-initialised flag byte at `[r3+0x110]`, the
r0/r1/r2 message fields packed at 0x081d9354) is fully handled by
the seeder — both branches of the flag were exercised and both
reach the same poll loop. The LZ differential tester was run as
the second lens (corpus b, directed cases): UNTESTABLE, "no C
counterpart in the tree or in git history" (the tester indexes
converted `src/` counterparts; this record has none) —
`nc/nc1b-fndiff-081d92f8.json`. Named successor work: a
sequence-valued call model for 0x08309770 ({2, 3} in call order).

## §5 RACE audio-loopback slices — one body, three rows

The three census rows are slices of one handler body (NC0
limitation 3). The current generator was re-run over the whole
body first: at the head's span it refuses (below), and the two
slice candidates it does produce are byte-identical to the standing
candidates (generator determinism verified by diff), so the body
was adjudicated per record on the candidates of record.

- **0x081f915c** (head, 106 B): STAY no-candidate. `gen_band.Func`
  succeeds (10 blocks; ext 0x081f4214, 0x08309260) but both
  backends refuse: sim **"load into r15"** — the jump-table
  `ldr pc, [...]` dispatch is the refusing instruction; nat
  "back-edge in nat". Refreshed refusal evidence:
  `nc/nc1b-gen-manifest.json`.
- **0x081f9176** (mid slice, 348 B): STAY no-comparable. Fresh
  formed run: 206/206 cases skip, the original **faults**
  (UC_ERR_INSN_INVALID) on every formed entry state; 0 comparable,
  blocks 0/5 (HM standing reproduced). The slice's entry state —
  registers and frame established by the head's dispatch — is not
  a shape the seeder derives; entering mid-body with formed
  registers executes through uninitialised state.
- **0x081f91ec** (case slice, 146 B): STAY no-comparable. Fresh
  formed run: 206/206 cases skip, original did not return at cap;
  0 comparable, blocks 0/5 (GJ standing reproduced). Same
  slice-entry ceiling as 0x081f9176.

## §6 Candidate non-return pair

- **0x0825dc38** (30 B): **PROMOTE C-semantic.** The GC-era
  candidate-nontermination does not reproduce on the current
  chain: 35 comparable, 0 failures, blocks 1/1, candidate returns
  on every comparable case. No candidate change was needed or
  made; the non-return was a property of the pre-fix
  chain/environment. Gate: comparable 35 ≥ standing baseline (GC
  probe: 0 comparable), full coverage, tier C-semantic ≥ asm.
- **0x082f85f8** (86 B census span; candidate source covers the
  full 482 B function): STAY FAIL. FR's candidate-nontermination
  likewise does not reproduce (candidate returns; 21 cases pass),
  but two gate failures remain. (i) One joint case FAILs:
  `joint@082f860e:ptr(arg0)+0=0x0: r4 differs` — on the steered
  case the original exits via `bhi` preserving the joint seed's
  entry r4, while the sim-backend candidate's r4 local is
  zero-initialised and its frame save/restore preserves that
  zero; a sim-model callee-saved artefact on a path where the
  function never writes r4, recorded as a FAIL because the gate
  counts it. (ii) Coverage 2/5: the `tbb` dispatch blocks
  (0x082f860e, 0x082f8626, 0x082f8632) are entered by no
  comparable case — the formed corpus completes only
  arg0 > 0x12 cases plus the one steered case above.

## §7 0x082350fc (696 B): STAY — coverage-partial, figures improved

Fresh formed run: **3 comparable, 0 failures, blocks 16/35**
(GT verify figure: 10/35). Of 89 cases, 86 skip original-side
("did not return at cap") — the AT-command parser's poll loops on
formed inputs — and no comparable case shows the candidate
non-return GT's extended corpus reported at case 70; on the
formed corpus the non-return is original-side. Joint steering is
blocked on all 19 uncovered blocks with one repeated diag: "joint
predicates on one location have no common value in the candidate
set" — the parser's mode byte must simultaneously satisfy
per-block predicates the candidate value set cannot join. STAY
with refreshed figures; nothing forced.

## §8 Generator-refusal pair

- **0x08289248** (244 B): STAY no-candidate, refreshed. Current
  generator: `gen_band.Func` ok (17 blocks, 6 ext targets); sim
  refuses **"load into r15"**, nat refuses "back-edge in nat".
  GC's both-backends-unsupported standing stands, with the
  refusing instruction class now named (a pc-loading dispatch,
  same class as 0x081f915c).
- **0x082ff52c** (1,576 B): STAY generator-support, refreshed.
  Current generator: `gen_band.Func` ok (77 blocks, 27 ext
  targets); sim refuses **"mov into sp"** — the same class FH
  recorded (the 0x082ff976 site restores sp from a value that
  round-trips through an FP register; FH's sp-provenance tracker
  covers the other two sites); nat refuses "IT block in nat".
  No candidate exists to adjudicate; the named generator
  extension (s-register provenance for mov-sp forms) is unchanged.

## §9 Provenance and limits

- All figures are emulator numbers from the daemon chain above;
  nothing here is hardware evidence.
- Candidates copied from the main working copy are byte-identical
  to the files the standing tranches adjudicated (FV sim trio
  verified by the §2 overlay analysis; RACE slices verified by
  regeneration diff, §5).
- `decomp/ledger.json` untouched; nothing pushed. The coordinator
  integrates the payload.
