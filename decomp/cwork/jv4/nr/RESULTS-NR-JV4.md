# RESULTS-NR-JV4 — Task JV4 Phase 2: the NR role-adoption fix in cluster .S byte form

Date: 2026-12-31. Worker report to the JV4 coordinator.
The .S edit is commit 3a22d4470 on branch jv4 (single file:
`decomp/src/app/cluster_081f8000.S`). No package built,
nothing flashed, `decomp/ledger.json` untouched, the NR C
sources untouched (semantic record only).

Semantics realised, exactly NR's (RESULTS-NR §3,
INVESTIGATION-T1 §10.5): condition "no AWS link exists" :=
byte at 0x14241944 != 0x40.

- Refresh 0x081FA540 (span 136 B, size unchanged): at the
  [ctx+6] == 0x40 compare point, adopted == 0x40 ∧ link byte
  != 0x40 branches to the existing 0xF8300002 epilogue,
  skipping [ctx+7] := 1, [ctx+0x2C] := 10 and the
  0x081FA0C8 fan-out. The [ctx+6] write, the log call and
  the OS post stand, as in NR's C form.
- Handler 0x081FAB14 (span 756 B, size unchanged), id-9
  case: between the payload check and the [ctx+7] store,
  adopted == 0x40 ∧ link byte != 0x40 returns 0 (the case's
  usual early-exit value, via the shared return-0 block),
  skipping [ctx+7] := 1, the OS post, the fan-out and the
  message-field processing.

## 1. The .S diff argument, per unit

Method: each section was extracted, its stock form assembled
standalone (pipeline.py VMA recipe) and verified
byte-identical to the Phase-1 segment slice; the edited form
was assembled the same way, verified size-exact, and its
instruction stream diffed against stock (normalised
disassembly; pool words and the TBH table compared as
bytes). The build's segment slices equal the standalone
edited sections byte for byte (checked in Gate 1).

Both sections: every `[pc, #imm]` pool load was rewritten to
label form (`ldr rX, .Lpool_<off>_<unit>`); the assembler
computes the same PC-relative encodings — byte-identical on
the stock form (proven before any semantic edit). This is a
source-form change only; it emits no bytes by itself.

### Refresh 0x081FA540 — the fix (+8 B code, +4 B pool)

Inserted at the finalise entry (stock 0x081FA58E), after the
existing `cmp r3, #0x40 / bne` on [ctx+6]:

```
ldr  r3, .Lpool_link        ; 0x14241944
ldrb r3, [r3]
cmp  r3, #0x40
bne  .L81fa56a              ; the 0xF8300002 epilogue
```

r3 at the branch equals the link byte, exactly as in NR's C
form (`goto L081fa56a` with r3 = the byte just read); on the
fall-through, the finalise block's first instruction
overwrites r3. New pool word 0x14241944 appended.

Room (net 0 over the span), re-encodings only:

1. Epilogue (-2 B): `mov r0, r4 / add sp, #12 /
   pop {r4, r5, pc}` → `str r4, [sp] /
   pop {r0, r1, r2, r4, r5, pc}`. The return code is stored
   into the pushed r0 slot and popped straight into r0;
   r4/r5 and the final SP (+24) are unchanged. r1/r2 exit
   values differ from stock (they take frame-slot values
   instead of post-call residue) — caller-saved, never
   compared by the chain's semantics, and not relied on by
   any caller per AAPCS.
2. `mov r1, r0 / cmp r0, #0 / beq` → `movs r1, r0 / beq`
   (-2 B): the move itself sets the Z flag the branch
   consumes; r1 and the branch outcome are identical.
3. Exit stubs (+4 B code, -8 B pool): the 0xF8300001 and
   0xF8300000 stubs now load the kept 0xF8300002 pool word
   and `subs r4, #1` / `subs r4, #2`; their own pool words
   are dropped. Loaded values are identical; the subs flags
   are dead (the shared epilogue's first instruction is a
   `bl`, which does not consume flags).
4. One stack-slot store dropped (-2 B): `str r3, [sp, #4]`
   (the old [ctx+6] copy). The slot is part of the unit's
   own pushed frame, is never read by the unit, and is
   discarded at return; its producer `ldrb` stays (r3 is
   overwritten two instructions later). Named residual
   risk: if the log callee 0x08309260 reads caller stack
   slots as variadic arguments (it is a veneer to
   0x040039C4, not disassemblable from the segment), one
   printed log value would change. No functional state is
   affected; the Gate-2 differential, which sweeps every
   case through this store's position, shows zero
   out-of-class divergence.
5. The stock trailing `nop` is consumed (-2 B).

Pool after: 0x142318B0, 0x0602711B, 0x08338D4C,
0xF8300002, 0x14241944 (5 words, was 6).

### Handler 0x081FAB14 — the fix (+16 B code, +4 B pool)

Inserted in the id-9 case between the payload check
(`cmp r0, #0 / beq.w return-0`) and `movs r2, #6`:

```
ldrb r3, [r5, #6]
cmp  r3, #0x40
bne  .Lnr_id9               ; not a 0x40 adoption: continue
ldr  r3, .Lpool_link        ; 0x14241944
ldrb r3, [r3]
cmp  r3, #0x40
bne.w .L81fab86             ; return 0 (shared block)
.Lnr_id9:
```

r3 after the test equals NR's C form at the same point
([ctx+6] when != 0x40, else the link byte). The branch
target is the case's usual early-exit block
(`movs r4, #0` → epilogue returns 0).

Room (net 0 over the span), re-encodings only:

1. Dispatch head (-4 B): stock computes r4 :=
   r0 - 0x50000000 with a second `add.w` although r2
   already holds that value minus 1 (after `subs r2, #1`).
   Now `mov r4, r2` (r4 = base-1 throughout), the range
   check reads `subs r2, r4, #5` (same result: base-6),
   and the later `subs r4, #1` before the TBH is deleted
   (r4 already holds the TBH index base-1). `mov` does not
   touch flags, so the `bls` still sees the flags of
   `cmp r2, #1`, as stock.
2. TBH jump table (0 B, bytes changed): entries are
   halfword offsets from the TBH instruction, so the
   shifted case blocks require recomputed entries —
   idx5 0x3E→0x40, idx6 0x92→0x94, idx7 0xE3→0xE5,
   idx8 0xED→0xEF; idx0-4 unchanged. Targets measured
   from the assembled edited section. (First Gate-2 run
   convicted this: with stock entries, 112 out-of-class
   cases diverged; after recomputation, 0.)
3. `sub.w r0, r1, #0x36` and `sub.w r0, r2, #0x36` →
   `mov r0, r5` (-2 B each): both subtrahends are the
   pool constant 0x142318E6, and 0x142318E6 - 0x36 =
   0x142318B0 = ctx = r5 at both sites.
4. Six single-use pool constants folded (-2 B each:
   site +2, pool word -4): at each site the load now
   takes a kept base word plus an immediate adjust —
   0x060276E6 = 0x06027697 + 0x4F, 0x06027735 =
   0x06027697 + 0x9E, 0x06027777 = 0x06027697 + 0xE0
   (`adds r1, #imm` after the load), 0x03FFFFF5 =
   0x03FFFFFA - 5, 0x03FFFFF1 = 0x03FFFFFA - 9
   (`subs` after the load), 0x0830F632 = 0x0830F61A +
   0x18 (`adds r0, #0x18`). At every site the next
   flag-setting instruction (or a `bl`, which does not
   consume flags) precedes any flag use, so the
   adds/subs flags are dead. The 0x03FFFFF2 word was
   NOT folded: it has two load sites, fold net 0.
   Pool after: 16 words (was 21), ending with the new
   0x14241944 link word.

## 2. Gate 1 — flag-off rebuild

Command: `python3 decomp/tools/build_segment.py --model
865 --baseline custom` on the assembled tree + this .S
edit. New segment: sha256
f920b27bdd8e0cc145253fe722cff72fb917abe042ad99e55c62de328bcdf1af
(Phase-1 segment: 3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148; stock baseline:
cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20).

Byte-diff, new segment vs Phase-1 segment: **702 bytes,
41 ranges, 0 bytes outside the two spans** — every range
lies inside [0x081FA540, +136) ∪ [0x081FAB14, +756).
Diff vs stock (report.json): 8,714 bytes total =
8,012 inside the builder's declared change set + the
same 702 in the two units.

**Not passing, named plainly: the build exits 1 and
`stock_confinement.confinement_pass` is false.** The
builder's declared change set covers only promoted
entries in its source classes (native / rust / hook /
pointer / data / module / oa-thunk); a deliberately
divergent promoted .S section has no class, so the 702
bytes inside the two units are reported as "outside
change set" — the report's outside-range list is
byte-for-byte the span-confined diff above, nothing
else. Declaring the two spans needs a change-set entry
in `build_segment.py` (or a ledger standing change);
both are outside Phase 2's boundaries (only the .S plus
artefacts under `decomp/cwork/jv4/nr/` were mine to
touch, ledger explicitly untouched). The coordinator
must land that declaration before any later phase's
segment build can pass its confinement gate; the
segment bytes themselves are fully proven by Gates
2-3 below.

## 3. Gate 2 — scenario differential against the built segment

Harness: `jv4_scenario_diff.py` (this directory) — NR's
directed corpus, pokes, call_model steering and case ids
imported unmodified from NR's `nr_scenario_diff.py`
(copied here); execution engine `ft_formed.run_case`
(ae2run daemon pair jobs), same as NR. Legs are raw
segment slices, full spans including pools: control =
Phase-1 slice vs itself; test = Phase-1 slice vs JV4
slice. Structure derivation is NR's (census extents
110/672, stock image).

Daemon that served: `/home/hatch/workspace/airreps/
nr-wt/decomp/tools/ae2run/target-v2/release/ae2run`
(x86-64-v2 build, the build NR recorded) — sha256
39cea41c0322d72d8ad39e87ef3385e0c541c2f8d8a5b9d20750c8e4f30ac590, md5 51ad2e046334ba7131a94dbae42a9a86;
AE2RUN_HOST_OFF=1, AE2RUN_BIN pinned.

Results (`jv4-scenario-results.json`):

| unit | cases | control | in-class diverged | out-of-class identical |
|---|---|---|---|---|
| refresh 0x081FA540 | 192 | 192/192 comparable, 0 fail | **5/5** | **187/187** |
| handler 0x081FAB14 | 212 | 212/212 comparable, 0 fail | **20/20** | **192/192** |

Exactly NR's C-form tallies.

Full-diff inspection (ground-truth backend,
`scratch/probe_jv4.py`, inspection only, one in-class
case per unit): refresh diverges on r0 (0xF8300002 vs
stock 0), [ctx+7] (1 vs 0) and [ctx+0x2C] (10 vs 0) —
exactly the finalising writes; handler on [ctx+7]
alone (1 vs 0), r0 = 0 on both sides. Caller-saved
r1-r3 also differ on the ground-truth backend (the
abstracted callees' residue differs by path); the
adjudicating daemon compare does not observe them,
proven by the out-of-class rows: handler cases with
adopted == 0x40 ∧ link == 0x40 leave r3 = 0x40 by
construction yet compare identical, 192/192.

Sanity control: NR's own C-leg script re-run unmodified
(but for its new path) on this tree and daemon
(`nr-scenario-results-jv4.json`) reproduces NR's exact
numbers — control 192/192 and 212/212, in-class 5/5 and
20/20, out-of-class 187/187 and 192/192.

## 4. Gate 3 — boot leg

Method: JV3's `jv3_boot.py` pattern adapted to this
worktree (`jv4_boot.py` here): each segment is packaged
by the builder's packaging path (stock package with the
segment inserted, NVDM assembled, ROFS rebuilt, FOTA
repacked; unpack round-trip asserted), then booted with
the emulator CLI (`node_modules/.bin/vite-node
emulator/cli.ts --pkg --raw --json`).

| segment | sha256 | package sha256 |
|---|---|---|
| stock | cc95be57057c… | 57cb1e70cda053c7478c8464cf1f75d90d087ea06618c3857fc7bde310d20cc5 |
| Phase-1 flag-off | 3996c307f252… | 5298aa89ab8c3cf1fc9ad7839771166881d80c928f0a3fd66978bc085eff4505 |
| JV4 flag-off + fix | f920b27bdd8e… | 3a7cef5775090674656a5e97477c80165a763b2024487fcfd54dc58b3c4cc43f |

Boot result: **identical in full** — the three
`boot.json` outputs are equal on all 13 keys: reason
`budget`, instructions 24,002,595, cycles 50,000,001,
end PC 0x4000920, and the single standing fault event
(cycle 6,938,006, exc 5, read from unmapped 0x1C20B608
at PC 136206978) present identically in stock, Phase-1
and JV4. Delta: none. The boot trace does not reach
either unit in the traced window, so no fix-attributable
delta was expected; none was measured.

Artefacts: boot JSONs in `scratch/boot-{stock,phase1,
jv4}/boot.json` alongside this file's scratch directory
(package binaries not retained).

## 5. Boundaries held

Ledger untouched; no package built for delivery (Gate-3
packages are trace rigs in scratch); nothing flashed;
the NR C sources not edited; the only tree change
outside this directory is the one .S file. STATE.md
Phase log updated in the same commit as this file.
