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

## §results

(To be filled from the raw record after the runs.)
