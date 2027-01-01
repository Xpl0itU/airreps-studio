# RESULTS-PU-P0B — Online research: tooling / emulator improvement programme

Answer-first: no step-change tool exists for any of the 6 walls. Best gains are
incremental and mostly already-known techniques applied harder: (a) Fuzzware-style
per-access MMIO modelling to get past the boot BusFault, (b) Unicorn 2.1.x
snapshot + `uc_ctl` cache controls already in the engine for throughput and
boot-checkpointing, (c) coverage fuzzing (AFL++ unicorn mode / LibAFL) as the
input generator for function gates, with angr used narrowly — per-access-site,
bounded — not whole-function symbolic execution, (d) a synthetic HCI peer built
from Bumble / BTstack mock patterns feeding the image's own transport seam,
(e) for DSP/audio: no literature-grade solution for a proprietary BT-audio DSP;
the only proven pattern is a function-level frame-feed harness with golden-render
hashing, borrowed from synth-DSP emulation projects. Details per item below.

Walls referenced: W1 boot BusFault on unmapped peripheral window (~24M insns),
W2 no BT/HCI/UART transport model, W3 no audio source/sink (DSP payload never
runs dynamically), W4 "formed state" reachability unproven, W5 harness seams
(tail callees, register seeding, ~600 functions blocked on symbolic pointers /
partial coverage), W6 differential-gate throughput.

Cost classes are rough engineering estimates for integration into an existing
Unicorn harness, not vendor quotes. Licences are as stated in the cited repo /
paper; where a licence was not re-verified on the primary page this run, it is
marked "(verify)".

---

## 1. Peripheral modelling for Cortex-M firmware emulation

State of practice, convergent across the literature: nobody hand-models a whole
unknown SoC. Working systems use one of four strategies, in rising fidelity /
rising cost order: (1) serve MMIO reads from fuzzer input, (2) classify /
condense each access site automatically, (3) replace at HAL-function level,
(4) write a real device model (QEMU C device, Renode C#/Python peripheral).
Survey grounding: Wright et al., "Challenges in Firmware Re-Hosting, Emulation,
and Analysis", ACM Comput. Surv. 2020 — classifies peripheral interaction as
hardware-in-the-loop, learning, fuzzing, or abstraction replacement, and fidelity
from black-box to cycle; no technique wins on all axes.
https://dl.acm.org/doi/fullHtml/10.1145/3423167

### 1a. Fuzzware — per-access MMIO modelling on Unicorn (moves W1, W4, W5)
- Technique: Unicorn + AFL++; every MMIO read served from fuzzing input;
  angr-based modelling component exports the state at each new access site,
  symbolically analyses how the value is used, and emits a condensed model
  (passthrough / constant set / etc.); most accesses "can either be eliminated
  or condensed automatically". Pipeline iterates emulate → model → re-emulate,
  and auto-detects successfully-booted states for use as fuzzing start states.
  Config also supports interrupt scheduling, boot checkpoints / snapshots,
  custom input regions (DMA buffers), and code hooks (function replacement).
- Maturity: USENIX Security '22 paper + public code, Docker install; the
  modelling component is pinned to old angr (8.19.10.30, Python <3.10) — bit-rot
  is real. A maintained commercial descendant (Fuzzwario) exists, same model
  concept (Set {values} per read site).
- Licence: Apache-2.0 (repo page, fetched this run).
- Cost: weeks to adopt wholesale; days to steal the one idea that matters here —
  per-site access classification at the faulting window.
- Fidelity traps (from the project itself + §1f review): models are per
  read-site, not per peripheral; a value set that satisfies boot checks is not
  evidence the peripheral behaves that way later; genconfig output "take with a
  grain of salt and verify manually".
- Sources: https://github.com/Ollrogge/fuzzware ;
  https://fuzzware.io/blog/walkthrough-lora

### 1b. ES-Fuzz — adaptive MMIO data-chunk modelling (moves W1, W5)
- Technique: runs alongside a fuzzer; when coverage stagnates, analyses a
  high-coverage testcase trace and infers models for multi-read MMIO data
  chunks (not single registers), unlocking paths single-value models miss.
  Built on Fuzzware + angr 9.2.61; ~5k lines. Reported: coverage +up to 68% on
  11/24 firmware samples, no gain on 8 (no models generated).
- Maturity: research prototype (arXiv 2024). Licence: (verify).
- Cost: weeks; only relevant if single-register models stall coverage.
- Source: https://arxiv.org/pdf/2403.06281

### 1c. P2IM / µEmu / Laelaps / SEmu — classification and concolic peripheral inference (moves W1)
- P2IM: classifies registers by observed access patterns (control / status /
  data) and answers generically. Known failure, documented by successors:
  pattern-based misclassification of stateful registers stalls or corrupts
  execution; a 2026 review puts it bluntly — "P2IM assumes MMIO registers fall
  into generalisable behavioural categories, which stateful protocol
  peripherals violate", and Fuzzware "assumes the MMIO bits that matter are
  those constraining control flow, which becomes expensive at checksum and
  cryptographic comparisons".
  https://www.mdpi.com/2079-9292/15/17/3830
- Laelaps (ACSAC 2020): device-agnostic Cortex-M execution; concolic execution
  infers what peripheral input the firmware expects and feeds it on the fly —
  i.e. solve for the value that gets past the check instead of guessing.
  https://dl.acm.org/doi/fullHtml/10.1145/3427228.3427280
- SEmu (CCS 2022): builds models from the chip manual (NLP → condition-action
  rules) + symbolic execution to patch rule gaps; explicitly argues
  firmware-guided inference is incomplete and sometimes misleading (buggy
  firmware, values not derivable from code). Only usable where a manual exists
  and is obtainable. https://ar5iv.labs.arxiv.org/html/2208.07833
- Maturity: all research prototypes, none maintained as products. Licence:
  varies / (verify). Cost: days to borrow the classification idea; weeks+ to
  run any of them as-is. Verdict: read, don't adopt.

### 1d. HALucinator — abstraction replacement (moves W1, W2 partially)
- Technique: locate HAL / library functions in the stripped blob (LibMatch),
  intercept at function entry in QEMU via avatar2, substitute host-side
  handlers. Handles complex peripherals (Ethernet/WiFi class) without any
  register model. USENIX Security 2020, 16 Cortex-M samples re-hosted.
- Trap (2026 review): "degrades on statically linked, aggressively optimised,
  or vendor-custom HALs" — exactly the profile of a heavily optimised BT-audio
  blob, so hit-rate of LibMatch is the whole question.
- Maturity: research code, ageing. Licence: (verify). Cost: weeks, gated on
  library-matching success.
- Source: https://sites.cs.ucsb.edu/~vigna/publications/2020_USENIXSecurity_HALucinator.pdf

### 1e. Real device models: QEMU custom machine, Renode, avatar2, PANDA (moves W1, W2)
- QEMU: custom Cortex-M machine = C code in-tree + rebuild; SysBus MMIO device
  = QOM type + MemoryRegion read/write ops + IRQ line. Stock Cortex-M board
  list is short; the value is determinism and speed, the cost is C development
  per peripheral. A worked tutorial (custom M4 machine + from-scratch SysBus
  peripheral, QEMU 10.x): https://ugurkebir.com/blog/5_qemu_device
  CMSIS-SVD-driven peripheral generation exists in the GNU ARM Eclipse QEMU
  fork — only helps if an SVD for the chip family is publicly obtainable.
  https://lists.gnu.org/archive/html/qemu-devel/2016-12/msg03544.html
  Licence: GPLv2. Cost: weeks per non-trivial peripheral.
- Renode (Antmicro): platform = text `.repl` file, no rebuild; custom
  peripherals in C# or Python (a Python peripheral is a callback per bus access
  with offset/direction/value — enough for most status/control registers);
  800+ peripheral models upstream; multi-node (several boards + virtual
  medium) is its founding use case, which maps to a two-bud + peer topology.
  Honest limits, from its own ecosystem: functional, not cycle-accurate;
  byte-level UART-class models — no baud/clock-gating/pin-mux fidelity; no
  analogue behaviour. Licence: MIT. Cost: days for a stub peripheral + .repl;
  weeks for a faithful one. Caveat: adopting Renode means a second emulator
  alongside Unicorn, not an upgrade of it.
  Sources: https://veecle.ai/blog/renode-vs-qemu-what-each-models ;
  https://occasio005.gitlab.io/posts/testing/simulating-embedded-firmware-with-qemu-and-renode-testing-before-hardware-arrives/
- avatar2: orchestration layer only — moves execution/state between QEMU,
  Unicorn, PANDA, angr, GDB/OpenOCD targets and forwards MMIO between them.
  It models nothing itself. Useful pattern (state transfer emulator↔symbolic
  engine), not a product to adopt here. BAR 2018.
  https://www.eurecom.eu/publication/5437/download/sec-publi-5437.pdf
- PANDA: QEMU fork + deterministic record/replay (logs non-deterministic
  inputs — interrupts, DMA, I/O — indexed by instruction count; replay is
  bit-identical) + plugin architecture incl. LLVM-IR taint. Public runtime is
  an old QEMU base and slow. Relevant as the reference design for deterministic
  replay (see §2), not as a Cortex-M BT target platform.
  https://deepwiki.com/moyix/panda/3-record-and-replay-subsystem
- FirmAE / Firmadyne: Linux-router firmware only (79% boot success is on that
  class). Not applicable to bare-metal Cortex-M audio firmware; listed to close
  the question.

**Bottom line W1:** cheapest credible path past a single faulting window is
Fuzzware's method, not a device model: instrument the window, classify each
access site by how the value is consumed (status-poll → small value set;
data → input stream; ignored → constant), serve accordingly, and record which
sites were guessed. Every source warns the same trap: a model that unblocks
boot silently falsifies everything downstream that touches the same window —
keep guessed sites in a named list and treat post-boot divergences at those
sites as model suspects first.

## 2. Unicorn capabilities possibly under-used (moves W1, W4, W6)

Primary source: upstream ChangeLog / releases, fetched this run.
https://raw.githubusercontent.com/unicorn-engine/unicorn/master/ChangeLog ;
https://github.com/unicorn-engine/unicorn/releases/tag/2.1.0

- **Memory snapshots (2.1.0+):** "We support snapshot memory now, with a very
  low overhead copy-on-write fashion"; 2.1.2 further "optimize memory handling
  and notdirty writes for faster memory access and snapshots, especially useful
  for fuzzing". This is the mechanism for: snapshot at boot checkpoints, run
  each gate case from the nearest checkpoint instead of from reset — directly
  attacks both W4 (checkpoint = a state actually reached by boot, so gate
  states stop being assumed) and W6 (no re-running 24M insns per case).
- **CPU context save/restore:** `uc_context_alloc/save/restore/free` — register
  + internal CPU state only, NOT memory; pair with memory snapshot for a full
  checkpoint. Standard fuzzing pattern: save baseline after init, restore per
  case. https://deepwiki.com/kabeor/Unicorn-Engine-Documentation/4.5-cpu-context-saverestore
  Qiling layers full-state save/restore (memory + registers + CPU context,
  optionally to disk) on top — usable as a reference implementation even if
  Qiling itself is not adopted. https://deepwiki.com/qilingframework/rtfd.io/4.4-snapshots
- **`uc_ctl` surface:** TB-cache management — `uc_ctl_flush_tb`,
  `uc_ctl_request_cache` (pre-translate an address), `uc_ctl_remove_cache`
  (evict a range); multi-exit stops (`uc_ctl_set_exits`); per-instance memory
  commit limit (2.1.0 removed the fixed 2GB-per-instance allocation).
  https://deepwiki.com/unicorn-engine/unicorn/2.4-emulation-control
- **Known traps, current (2.1.2–2.1.4), both from live upstream issues:**
  1. Host-side `uc_mem_write` does NOT invalidate TBs — code written by the
     host (or DMA-style writes) into a previously translated range executes
     stale until `uc_ctl_remove_cache` is called. Any harness that patches
     memory between runs must do this or results are silently wrong.
     https://github.com/saitamanistan/pc98-clean-bios/issues/341
  2. Store slowdown regression: since 2.1.2, guest stores to pages marked
     executable take the softmmu slow path (~15× on the reporter's x86 loop;
     PR #2337, unreleased at crawl time, restores speed for non-EXEC pages).
     Mitigation available now: map pure-data regions WITHOUT `UC_PROT_EXEC`.
     Directly relevant to a 24M-instruction boot run and to gate throughput —
     check the harness's memory map first, this is a one-line-class fix.
     https://github.com/mandiant/speakeasy/issues/806
  3. A 2.1.4 `ram_addr` aliasing bug makes invalidation / stores on one region
     drop another region's translations when regions are mapped out of size
     order — symptom is unexplained retranslation churn; workaround is
     map/unmap ordering. https://github.com/unicorn-engine/unicorn/issues/2523
- **Hooks:** block hooks (`UC_HOOK_BLOCK`) over code hooks for coverage —
  per-instruction `UC_HOOK_CODE` is the standard throughput killer; mem hooks
  on a narrow address range only (the peripheral window), never global;
  `UC_HOOK_INTR` for exception/interrupt injection points. No new hook types
  in 2.1.x change this calculus.
- **Deterministic replay:** Unicorn has none built in. Determinism must be
  constructed: fixed instruction-count budgets (`uc_emu_start` count), all
  non-determinism (timers, RNG, MMIO answers) supplied from a logged script
  indexed by instruction count — i.e. PANDA's RR design (§1e) re-implemented
  at harness level, days of work, or snapshots at checkpoints (§above) which
  give most of the value for differential gating.
- **Version note:** 2.1.4 (Sep 2025) is the latest release in the ChangeLog;
  its headline is a consistent-PC guarantee. If the harness pins ≤2.0.x, the
  upgrade alone buys COW snapshots + the write-performance work ("up to 40x"
  write performance, 2.1.0 notes) — verify the pin before anything else in
  this section is planned.

**Verdict:** incremental, but the highest value-per-day item in this report:
snapshot-checkpointed boot + non-EXEC data pages + TB invalidation discipline.

## 3. Symbolic / concolic execution for Thumb-2 (moves W5, partially W1/W4)

Realistic reach, honestly: per-function, bounded, with a concrete seed — yes.
Whole-image or open-ended — no; every engine below path-explodes or hits
solver-hostile code (checksums, crypto, table lookups) and the literature's
own mitigations are bounding, merging, and handing back to a fuzzer.

- **angr** (BSD-2): the default. VEX lifting of ARM/Thumb, SimStates,
  exploration techniques, Veritesting (state merging). Already the engine
  inside Fuzzware's modelling — that is the proven shape of use: symbolise
  ONE value (an MMIO read, a pointer argument), run from a concrete exported
  state, ask "what values take which branch / what does this value reach".
  Known limits: Python-speed symbolic execution (a formal-ISA comparison
  paper attributes angr's lower execution rate to exactly this, and reports
  finding 5 bugs in angr's VEX ISA semantics — i.e. lifter fidelity on
  less-common Thumb-2 instructions is a real, documented risk; cross-check
  solver-derived inputs by concrete re-execution before trusting them).
  https://www.ibr.cs.tu-bs.de/vss/Publications/2025/tempel_25_binsym.pdf?lang=en
  Cost: days (already in the ecosystem via Fuzzware patterns).
- **Triton** (Apache-2.0): dynamic symbolic execution as a library — concrete
  trace + symbolic tracking, ARM32/AArch64 support, Z3/Bitwuzla. Fits a
  trace-driven design: run the function concretely in Unicorn, replay the
  trace in Triton with the pointer/input symbolised, solve for the branch or
  the pointee constraints. No OS/environment model supplied — you build the
  harness, which here is an advantage (the harness exists). Part-time
  maintained per its own repo notes; check Thumb-2 coverage per instruction
  before relying on it. Cost: weeks.
  Survey grounding: https://arxiv.org/html/2508.06643v1
- **SymCC / SymQEMU** (GPL family, verify per repo): compile-time concolic —
  orders of magnitude faster than interpreted symbolic execution, BUT SymCC
  needs source / LLVM bitcode (usable only on the re-implemented C/Rust side,
  not the stock blob), and SymQEMU is x86-64 user-mode with experimental
  AArch64 — no Thumb firmware target. Verdict: not applicable to the blob;
  possibly useful for generating inputs for source-side twins.
  https://topicsec.github.io/posts/symcc/
- **KLEE** (UIUC/NCSA): LLVM-bitcode only. Same conclusion as SymCC: source
  side only.
- **CO3 / Laelaps pattern** (research): concolic execution where the concrete
  side runs elsewhere (real MCU for CO3; Unicorn for Laelaps) and only
  constraints travel. CO3 reports 3 orders of magnitude over prior firmware
  concolic executors — by using real hardware, which is out of scope here;
  the transferable lesson is the split itself: concrete in the fast emulator,
  symbolic only along the executed path.
  https://lawliar.github.io/papers/co3.pdf
- **Bounding practice that recurs across all sources:** symbolise the smallest
  thing that blocks the gate (one pointer, one length, one MMIO value);
  concretise everything else from a real run; cap state count / instruction
  count and treat timeout as "unresolved", not failure; merge states at
  function exit (ask only for the return value / memory-effect constraint);
  feed solver outputs back as concrete gate cases and verify concretely.
  For symbolic-pointer functions specifically: solve for pointee *properties*
  the function actually branches on (null-ness, alignment, length fields,
  first-N-bytes) rather than a fully symbolic buffer — full-buffer symbolism
  is the classic blow-up.

**Verdict:** incremental. angr-per-access-site is proven (Fuzzware); a Triton
trace-replay leg for the ~600 blocked functions is plausible in weeks and is
the only new capability here; expect it to clear the shallow half (pointer
validity / length / dispatch-table cases) and stall on the rest. Thin spot:
almost no published work evaluates symbolic execution as a *differential-gate
input generator* — the Fuzzware modelling loop is the closest precedent.

## 4. Coverage-guided input generation for function harnesses (moves W5, W6)

- **AFL++ unicorn mode / unicornafl** (GPLv3 family, verify): binary-only
  coverage fuzzing of anything Unicorn can run; harness loads code, sets
  memory/registers, calls `uc_afl_fuzz` / forkserver; supports CompareCoverage
  and cmplog (solves magic-byte / checksum compares — the exact class that
  stalls naive mutation), NeverZero counters. unicornafl v3 is rewritten on
  LibAFL's `libafl_targets` (Rust), Python and C bindings kept. Documented
  cost: "significant performance penalty compared to native AFL" — irrelevant
  here, the alternative is hand-written cases. Fit for a differential gate:
  fuzz each side's function with the same corpus, keep inputs by *combined*
  coverage, then run the differential comparison on the kept corpus offline.
  Sources: https://android.googlesource.com/platform/external/AFLplusplus/+/d5e3223f0340181e74d352db3def2c98cf14d628/unicorn_mode/ ;
  http://github.com:443/AFLplusplus/unicornafl
- **LibAFL** (MIT/Apache-2.0 dual): framework, not a fuzzer — composable
  observers / feedbacks / mutators / schedulers / executors; backends include
  `libafl_unicorn` and `libafl_qemu` (user + system mode, with emulation
  hooks). The differentiator for this programme: custom *feedback* — e.g.
  "interesting = C and Rust sides diverge OR cover new edges" — is a
  first-class LibAFL concept and not expressible in stock afl-fuzz. Cost:
  weeks (Rust). This is the right chassis if differential fuzzing becomes a
  standing campaign rather than a one-off.
  https://github.com/AFLplusplus/LibAFL (via docs.rs / docsearch mirrors this run)
- **Fuzzware pipeline** (§1a) doubles as the whole-image version of this:
  coverage feedback over MMIO answers, boot-state snapshots as start states.
- **Practice notes:** seed corpus quality dominates outcomes (both AFL docs
  say so explicitly); per-function harnesses must reset via context restore +
  memory snapshot (§2) or fuzzing throughput collapses; persistent-mode /
  forkserver setup is days, not hours, the first time.

**Verdict:** incremental but proven; cmplog/CompareCoverage is the single
feature most likely to raise comparable-case coverage on parser/dispatch-class
functions. Step-change: no.

## 5. HCI / BT transport for an emulated image (moves W2)

Key structural fact: the open ecosystem tests BT at the HCI boundary from the
*host* side or the *controller* side, never by modelling a proprietary
controller inside a CPU emulator. What plugs into a Unicorn image run is
therefore a **synthetic HCI peer at whatever seam the image exposes** (UART
H4/H5 byte stream, or a vendor transport), built from these parts:

- **Google Bumble** (Apache-2.0): full Python BT stack (LE + Classic),
  designed "for applications, emulation, testing, and experimentation".
  Components that matter: a virtual Controller exposing an HCI interface, a
  Host, and `LocalLink` — an in-memory link bus connecting multiple
  controllers in one process; HCI transports over TCP / UDP / PTY / serial;
  an HCI bridge that snoops/filters between two transports. Two virtual
  controllers + LocalLink = a complete synthetic peer (central or peripheral)
  with scriptable GATT/ATT/L2CAP behaviour, no radio model. The
  `run_controller.py` example wires a Bumble virtual controller to an
  external host over UDP/PTY HCI — the same wiring pattern as
  emulator↔Bumble over a socket/PTY pair.
  Sources: https://github.com/google/bumble (via project docs this run);
  https://android.googlesource.com/platform/external/python/bumble/+/refs/heads/aml_ads_341826060/examples/README.md
- **BTstack (BlueKitchen)**: C stack for embedded targets; its test framework
  is the pattern worth copying — CppUTest + mock HCI layer that generates
  events (connection complete, command complete, disconnection) and captures
  outgoing commands, with predefined command/expected-response sequences for
  GATT / HFP / Security Manager. Licence: free for non-commercial use,
  commercial licence otherwise — pattern yes, code with care.
  https://deepwiki.com/bluekitchen/btstack/7.2-testing-framework
- **Zephyr + BabbleSim**: Zephyr's own BT testing runs host and controller as
  separate processes over H4 HCI (native_sim / QEMU host ↔ virtual or split
  controller), and BabbleSim adds a simulated 2.4 GHz PHY shared by multiple
  native executables (nrf52_bsim board: radio, timers, AES-CCM models).
  Lesson: even the reference open stack does not emulate a controller inside
  the CPU emulator — it splits at HCI and simulates the *link*, deterministically
  (simulated clock). Zephyr licence Apache-2.0; BabbleSim separate (verify).
  https://docs.zephyrproject.org/latest/develop/test/bsim.html ;
  https://docs.Zephyrproject.org/3.7.0/boards/native/nrf_bsim/doc/nrf52_bsim.html
- **BSWorld** (Apache-2.0, PyPI): deterministic pytest-driven simulation of
  whole BT topologies — Zephyr / NimBLE / Bumble / BlueZ hosts unmodified,
  each over standard H4 to a virtual controller (Zephyr controller or a
  Python controller), shared simulated radio + clock, HCI saved as btsnoop.
  Closest existing thing to "connection scenarios as tests"; its controller
  is a from-scratch Python/Zephyr controller, again not an emulated vendor
  controller. https://pypi.org/project/bsworld/1.1.3/

**What this means for W2, plainly:** if the image's BT stack is host+controller
in one blob with an internal (non-HCI) seam, none of the above plugs in
directly — the work is (days–weeks) cutting in at the transport the image
*does* expose: (a) if it speaks HCI over a UART-like peripheral, model that
peripheral as a byte pipe (§1) and put Bumble on the other end — highest
fidelity per day of work in this whole section; (b) if the seam is internal
function calls, the BTstack mock pattern applies: intercept at the seam,
inject scripted event sequences, capture outgoing calls; (c) a full link-layer
/ radio model (BabbleSim-class) is a research project, not a backlog item.
Classic-audio profiles (A2DP/AVRCP/HFP) are supported by Bumble and BTstack
as host-side code, which covers the peer side of connection scenarios.
**Thin-literature flag:** published work on injecting HCI into a *closed,
emulated, combined* BT-audio SoC image is essentially absent; all sources
assume a stack you can rebuild or split.

## 6. DSP / audio-path dynamic testing (moves W3)

Honest headline: literature is thin and mostly not about BT audio SoCs. No
published general method exists for "run a proprietary DSP payload from a
closed firmware image dynamically". What exists:

- **Function-level frame feeding with golden renders** — the pattern from
  open synth-DSP emulation: load the DSP payload's memory image, call the
  effect through its known ABI (audio block pointer, frame count, parameter
  block), feed deterministic frames, hash/compare output PCM. Worked example
  (DSP56300 emulation, `dsp_host` harness): per-module rendering to WAV,
  bypassing the assemble-flash-listen cycle; parameters passed as a block,
  audio processed in place. This is a harness design, not a tool to adopt —
  and it required knowing the payload ABI, which is reverse-engineering work
  on the target, not research work.
  https://deepwiki.com/sambanks/octabam/6.3-dsp-core-emulation-and-host
  A second project on the same DSP family runs the full sound engine inside
  the emulated DSP with a small harness replacing audio I/O ("every 16
  samples it sends a parameter block and reads out stereo frames") and
  matches hardware sample-for-sample — proof the pattern can reach
  bit-exactness when the DSP core emulation is exact.
  https://overdub.io/firmware/shnolk/monomodule
- **Renode-based audio workbench (SeedBench, experimental alpha):** Cortex-M
  firmware in Renode, a virtual codec feeding stereo WAV samples through the
  emulated DMA + interrupt path into the firmware's audio callback; offline
  render + waveform/spectrum/level comparison; cycle-cost estimates calibrated
  against hardware (3.68% median error claimed on its target). Directly
  relevant architecture — codec model → DMA → IRQ → callback — but: single
  hobby target, alpha, and the codec/DMA models are for a known open board.
  https://github.com/aycow/seedbench
- **Host-compiled render harnesses:** where source exists, compile the DSP
  code natively, stub IRQ/HAL, feed deterministic input, reduce output to a
  hash checked against golden files, plus amplitude/CPU-budget assertions.
  Cheap and effective — but only for code available in source form (here:
  the re-implemented side, where it can serve as the reference oracle for the
  blob side). https://deepwiki.com/isod89/sloop-fm1/5.1-native-firmware-tests
- **For a DSP that is a separate core / co-processor inside the SoC:** no
  source found for emulating a proprietary BT-audio DSP core off the shelf.
  Options remain: (i) treat DSP-facing code on the main core as the test
  surface — model the DSP interface registers/shared-memory mailbox with the
  §1 techniques and verify the main core's command stream, not the audio;
  (ii) function-gate the DSP algorithms from their re-implementations with
  frame corpora (fuzzing §4 applies: input = frame sequences, feedback =
  output divergence). Both are partial; neither makes "DSP payload code
  execute dynamically" true.

**Verdict:** W3 is the wall research moves least. Realistic backlog item is
(i)+(ii): mailbox-level modelling + frame-fed function gates with golden
hashes. Anyone promising full dynamic DSP execution on this class of target
is selling something the literature does not back.

---

## Backlog summary (priority order, by value per day)

| # | Item | Wall | Class | Step-change? |
|---|------|------|-------|--------------|
| 1 | Unicorn hygiene: non-EXEC data pages, `uc_ctl_remove_cache` after host writes, check version pin ≥2.1.x | W6, W1 | days | No — but fixes silent wrongness + a known ~15× store-path trap |
| 2 | Boot checkpoint snapshots (COW memory snapshot + context) at staged boot points; gates start from checkpoints | W4, W6, W1 | days | No |
| 3 | Fuzzware-method MMIO classification at the faulting window; guessed sites named and logged | W1 | days–weeks | No |
| 4 | AFL++ unicorn mode (cmplog) corpus generation per gated function; combined-coverage corpus, differential run offline | W5, W6 | days–weeks | No |
| 5 | angr per-site symbolic queries (MMIO values, pointer properties) with concrete re-verification of solver outputs | W5, W1 | days | No |
| 6 | HCI seam: byte-pipe peripheral model + Bumble synthetic peer (if HCI/UART seam exists); else BTstack-style mock injection at the internal seam | W2 | weeks | No — but unlocks a whole scenario class |
| 7 | LibAFL differential fuzzer (custom divergence feedback) if §4 becomes a standing campaign | W5, W6 | weeks | No |
| 8 | Triton trace-replay leg for symbolic-pointer functions angr cannot clear | W5 | weeks | No |
| 9 | DSP mailbox modelling + frame-fed gates with golden hashes | W3 | weeks | No — partial by construction |
| 10 | Renode second-emulator evaluation (multi-node topology) — only if two-node scenarios outrank W2 seam work | W2 | weeks | No |

Explicitly not recommended: adopting FirmAE (wrong firmware class), PANDA as
a platform (old QEMU base; steal the RR design only), SymCC/SymQEMU/KLEE on
the blob (need source or the wrong ISA), HALucinator wholesale (LibMatch
hit-rate on an optimised vendor blob is unproven and is the whole bet),
full QEMU device models before the §1 classification route is exhausted
(weeks per peripheral vs days per access site).

Literature-thin flags: §5 (HCI into a closed combined BT image — no direct
precedent found), §6 (proprietary BT-audio DSP dynamic execution — no general
method published), §3 last paragraph (symbolic execution as differential-gate
input generation — Fuzzware modelling is the only close precedent).

Sources: all URLs inline above; all public; no non-public material was used
in any query.

Token-savers: rtk 0 calls, ctx 0 calls — shell use was two `ls`/`mkdir`
one-liners (below the rtk threshold in the brief: small outputs stay direct);
research traffic went through browser search/fetch, which neither rtk nor
Context Mode wraps.
