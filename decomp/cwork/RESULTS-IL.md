# RESULTS-IL — Task IL: audio loop round 3 — corrected gate set

Everything in this file is **assumption-track data** (the
labelled A1–A6 set of `dsp-emu/docs/assumption-track.md`, plus
the A7 candidates of Task IK). Assumption-relative everywhere;
**no number here is audit evidence and none feeds a D-claim or
the verified track.** Execution core: xtensa-rs (Task IA),
resolved fail-closed through `xtensa_rs_host.py`. Raw record:
`dsp-emu/audio-loop/il-a7-gates.json`, produced by
`dsp-emu/audio-loop/run-il.ts` driving the `ik-process` mode of
xtensa-rs (candidate implementations unchanged from Task IK).

## §gates — the corrected gate set, stated before any IL run

Task IK convicted A7a–A7d at its gate (ii). That gate required
EVERY store of the whole process-entry run to land inside the
audio buffer regions named before running. IK's own raw record
shows the 4 deciding stores are post-loop framework bookkeeping
(PCs 0x0803F4A8, 0x0803F4AA, 0x0803F558, 0x0803F55C), identical
under all four candidates — a completing run legitimately
includes the framework's own bookkeeping writes, so the gate as
designed convicted the region set, not the candidates. The
correction below was declared by the parent before this round
ran. It changes no candidate and advantages none: the 4 stores
are candidate-independent. A7e is NOT re-run: its gate (i)
conviction in IK (fault at 235 instructions, input-dependent)
is clean and final.

The corrected set, applied exactly as written:

- **(i)** The process entry runs past 232 instructions and
  completes a full frame period (the drive returns) — as IK.
- **(ii′)** Every store of the run lands in:
  - **(a)** the audio buffer regions IK named before its runs —
    reused exactly: port0 [0x04570000, 0x04571000), port1
    [0x04571000, 0x04572000), port2 [0x04572000, 0x04573000),
    work buffer [0x04563020, 0x0456C6BC), ANC header struct
    [0x0456C6C0, 0x0456C9E0), ANC structs A/B/C [0x04561E7C,
    0x04562198) / [0x04562E20, 0x04563020) / [0x04562B30,
    0x04562CA8), constructed ctx [0x04562800, 0x04562900), PEQ
    control struct [0x045427D4, 0x04542804), ANC control struct
    [0x04561BD0, 0x04561C50), stack [0x045FE000, 0x04600000); OR
  - **(b)** the framework bookkeeping set: stores from PCs
    {0x0803F4A8, 0x0803F4AA, 0x0803F558, 0x0803F55C} to targets
    inside the module-table area IK measured. Stated before
    running, from `ik-a7-gates.json`: those PCs' measured
    targets are exactly 0x045479E4 and 0x04550D9C (4-byte
    stores), i.e. the area [0x045479E4, 0x04550DA0). A store
    from one of those PCs to a target outside that range does
    NOT qualify under (b); OR
  - **(c)** any further region justified from stream/framework
    documentation BEFORE the first candidate run. **None is
    declared.** (a) ∪ (b) is the whole allowed set.
  Any store outside (a) ∪ (b) convicts. Evaluated over all 8
  periods of the standard run.
- **(iii)** Repeated frames stable: the run is 8 periods;
  instruction counts, store counts and store target sets are
  identical in every period; no pointer drift.
- **(iv)** Output sanity at the drive's zero-gain state (the
  constructed ctx state, as in IK): every captured port sample,
  across all periods of the standard (white-noise) run and the
  silence run, is finite and satisfies **|x| ≤ 4.0** — the
  bound is the harness's own divergence bound
  (`plant.ts runClosedLoop`, +12 dB over full scale), the same
  bound IK pre-stated. Stated here before running.

No tuning, no partial credit: a candidate failing any gate is
convicted as written; ambiguous evidence is recorded and the
item stopped, never resolved in our favour.

## §results — per-candidate verdicts under the corrected set

All numbers re-derived from `il-a7-gates.json` before writing.
Every candidate: gate (i) passes identically — returned, 902
instructions, 128 FE executions, 148 stores per period.

| Candidate | Grade | (i) | (ii′) | (iii) | (iv) | Verdict |
|---|---|---|---|---|---|---|
| A7a TrackLoad | analogous | pass | pass | pass | pass | **SURVIVES** |
| A7b TrackLoadPlus4 | speculative | pass | pass | pass | pass | **SURVIVES** |
| A7c PortSweep | speculative | pass | pass | pass | pass | **SURVIVES** |
| A7d WorkWindow | speculative | pass | pass | pass | pass | **SURVIVES** |

Deciding numbers, identical for all four unless noted:

- **(ii′)** 1,184 stores over the 8 periods; 32 land under
  clause (b) (the 4 bookkeeping stores × 8 periods, targets
  exactly the measured pair 0x045479E4 / 0x04550D9C); **0 stores
  outside (a) ∪ (b)**. No (c) region was declared or needed.
- **(iii)** Instructions [902 ×8], store counts [148 ×8],
  store target sets identical in every period (set sizes: A7a
  113, A7b 113, A7c 145, A7d 82); the ordered
  (PC, target, size) store sequence is also identical across
  periods. No pointer drift.
- **(iv)** All captured port samples finite. Max |sample|:
  A7a/A7b/A7d 0.256286979 (the white-noise input itself, in
  port0), A7c 0.8828125 (the kernel constant in port2, present
  identically in the silence run); silence-run max 0 for
  A7a/A7b/A7d. All ≤ the pre-stated 4.0 bound.

The survivors differ from each other in exactly one measured
respect: where the kernel's 64 stores land — A7a the ANC
header struct 0x0456C6C0..0x0456C8B8 step 8; A7b the same
struct offset +4 (0x0456C6C4..0x0456C8BC); A7c port2
sequentially (0x04572000..0x045720FC step 4); A7d the single
work-buffer word 0x04563620. Survival is not adoption: A5
identity remains the track's default FE semantics, every A7
stays a default-off override, and the evidence grades (one
analogous, three speculative) are unchanged by these runs.

## §metrics — item 2, stopped on measured evidence

The brief directs per-mode metrics (ANC, transparency,
Adaptive, conversation awareness; ENC if reachable) for every
survivor. **No per-mode table is produced, because the
measurement basis does not exist in this drive — measured, not
assumed:**

1. **The kernel's arithmetic output is input-independent in
   the constructed state.** Under every survivor, the kernel's
   64 stores (PC 0x08067658) carry exactly ONE distinct value,
   0x8F000000, across all 8 periods, and the same value in the
   silence run. The only input-dependent stores in the whole
   run are the prologue copy helper staging the fed samples
   into the header struct (64 stores, RAM PCs
   0x0468F3B6..0x0468F3C3) plus one stack store — passthrough
   staging, not processing.
2. **No port carries a processed signal.** Port0 holds the fed
   input unchanged; port1 is all-zero in every period of every
   run; port2 is all-zero except under A7c, where it holds the
   kernel constant (decodes to −0.8828125) in every period,
   noise or silence. No captured block is a signal-bearing
   processed output, and no port is identified as DAC-bound
   (the stream mapping is UNPINNED,
   `dsp-control-parameters.md` §10.2).
3. **There is no mode state to vary.** The drive holds one
   fixed constructed ctx at its zero-gain state; the modes are
   CCNI-driven stream states the real firmware enters through
   stream-open, which the constructed drive does not perform
   (§10.4). There is no no-ANC reference run to difference
   against, no level step for Adaptive to track, no speech
   onset response to detect.

Running the metric functions over an arbitrary pairing of
these blocks would return numbers about the harness
construction, not about any mode's behaviour — the fabrication
the gate discipline exists to prevent. The item is therefore
stopped here, with the evidence above. **The single
observation that reopens it:** a drive state in which the
kernel's stored values are input-coupled — genuine stream-open
state supplying the real header/coefficient state the
constructed ctx zeroes, or the FE word's settling observation
(hardware differential or vendor TIE reference) replacing the
assumption with the true semantics. ENC remains doubly
walled (this, plus the uncharacterised uplink stream of
`harness.ts` ENC_WALL).

## §ship-it gates

(a) Every number above re-derived from the raw
`il-a7-gates.json` before writing — pass. (b) Counts from the
raw file: 4 candidates × (8-period standard run + 1-period
silence run); A7e not re-run, per the brief — pass. (c)
Default behaviour unchanged: `emulator/audioLoop.test.ts`
14/14, including the zero-delta self-check (a no-op candidate
run through the default drives produces an all-zero delta
table against the pinned `baseline-stock.json`) — pass.
(d) Name scrub over all new/modified files — pass (0
matches). (e) No changes to the shipped CM4 tree
(`decomp/src/` untouched); nothing flashed; all runs in the
emulator only — pass.

## §closing

Proven (assumption-track measurements, reproducible from the
raw record): under the corrected, pre-declared gate set, four
of the five A7 candidate semantics make the DSP process entry
complete full frame periods with perfectly periodic,
region-clean, bounded behaviour — the IK convictions of
A7a–A7d rested on the gate's region set, not on the
candidates, and are reversed. Not established: that any
survivor resembles the real FE word (the survivors are
indistinguishable except in where the kernel's constant
stores land, and their evidence grades are unchanged), and
any per-mode audio behaviour — the metrics remain blocked,
now behind a sharper, measured statement: the blocker is no
longer the gate set or period completion, but that the
constructed drive's kernel output is input-independent and
carries no mode state, so there is nothing signal-bearing to
measure until a genuine stream state exists.
