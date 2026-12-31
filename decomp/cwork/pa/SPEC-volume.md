# PA Phase 1B — Apple volume / loudness management: specification notes

Shard: PA-P1B (volume half). Analysis local-only; specifications only —
structure, host-interaction contract, trigger conditions. No Apple code,
bytes or coefficient values reproduced. Evidence = file offsets inside
`ftab_Pro3_9B47/rkof.bin` (SHA-256 in p0 inventory) unless stated; Pro 2
`ftab_Pro2_9B47/rkof.bin` used for cross-checks.

## 0. What was loaded, and which leg ran

- `rkof.bin` is **one flat Thumb-2 (ARM 32-bit) image, addressed from
  base 0**: string pointers stored in literal pools and tables are the
  raw file offsets (verified: pointer value == string file offset for
  ~7,287 literal-pool references, dumped in `literal_xrefs_rkof.txt`).
  A footer at file end (offset 0x26dc4c) carries two Mach-O-style
  segment records (`__TEXT` / `__DATA`); sub-images inside address their
  RAM data at 0x20000000+ and 0x20100000+ (literal values seen in code).
  So "Mach-O 32-bit images embedded in rkof" = several RTKit/AFK
  sub-images sharing one flat offset space; there is no single Mach-O
  header at offset 0 (first candidate magic at 0x26160 is a false
  positive inside data).
- Legs that ran: (a) full string extraction Pro 3 + Pro 2
  (`strings_rkof_*.txt`), (b) literal-pool xref scan (Capstone-verified
  Thumb-2 decode; code scores as Thumb-2 across the image, ARM/AArch64
  do not), (c) targeted Capstone disassembly of the functions named
  below (`dis_*.txt`), (d) Ghidra 11.4.2 headless raw import
  (BinaryLoader, base 0x0, ARM:LE:32:Cortex, JAVA_HOME = JDK 21 in
  decomp-tools) — auto-analysis ran; see §7 for its status.
- Sub-image map (from the source-file table at 0x250e43–0x25133f and
  banner strings): RTKit core + BT stack ≈ 0x0–0x80000; **WxAudio audio
  firmware** (`WxAudioV2-900.138`, `audiomgr_api_*`, `volume_manager.cpp`,
  `anc_manager.cpp`, stream_* units) ≈ 0x80000–0x125000; AFK audio-graph
  firmware (`RTKitAudioFirmware v600.499`, platform `T2016B0AP`,
  `B788APAudio`, Allen/LEAP graph nodes) ≈ 0x125000–0x230000; data,
  config-key and string regions ≈ 0x230000–0x26dca0.

## 1. volume_manager — internal structure

Evidence: `volume_manager.cpp` string at 0x25133f; its `__FILE__` literal
refs cluster at code 0x1094d8–0x1173d4 (10 sites) — i.e. the unit lives
at the end of the WxAudio image, after the stream units
(`stream_a2dp.cpp` 0x103c62, `stream_hfp.cpp` 0x104e58,
`stream_sound.cpp` 0x106e34, `stream_ulla.cpp` 0x107566,
`stream_uplink.cpp` 0x1077ae, `stream_wired.cpp` 0x107ac0 in the same
source table).

- It is a **stream-level** object, not a host-session object. Its
  constructor-class function at 0x1093b0 initialises it against fixed
  stream/graph objects (addresses in the 0x237140 / 0x2389b0 / 0x2389c0 /
  0x238990 static-object area) and calls stream constructors — i.e. one
  volume manager wired to the downlink stream set, created at audio
  firmware init. No per-host or per-pairing state was found in or near
  the unit: the persisted volume-adjacent state in the firmware is
  **per-device NVRAM config keys** (§5), and host identity never enters
  this layer.
- State it holds (inferred from the unit + the graph property surface,
  §2): current gain per downlink stream, a pending/ramping gain, and the
  loudness-EQ selection. Per-stream: the graph API is addressed by
  `<DownlinkDecoderId>` (see §2), so gain state is keyed by downlink
  decoder/stream, not by host. Per-host: **none at this layer** — host
  volume arrives as commands and is normalised into stream gain.

## 2. How a volume change flows to applied gain

The one fully-decoded application path is the audio-graph node's
`setVol` command (descriptor table at 0x2660ec; name `setVol` 0x25265d,
title `Set Stream Volume` 0x252664 — the string the first pass found):

```
setVol <DownlinkDecoderId> <vol> <useTs> <volTs> <rampTimeMs>   (usage string 0x252676)
```

Handler at 0x12dfe0 (W3BasicCommands.cpp unit):

1. argc must be 4 or 5 (checked `cmp r0,#5 / #3`); args parsed as
   integers (atoi-class helper 0x1d3cec ×3), the timestamp arg parsed by
   a 64-bit parser (0x1d3116) when `useTs` is set.
2. It calls the downlink node method at 0x13f87c with
   `(node=0x200c4408, decoderId, vol, useTs, volTs(64-bit), rampTimeMs)`.

Specification shape: **a stream-volume application is
(stream, target gain, optional absolute timestamp, ramp duration in
ms)**. The timestamp exists so both buds (and the DSP graph) apply the
same gain at the same instant; the ramp is part of the primitive, not
an afterthought. There is no "set gain instantly" path in this handler.

Corroborating graph properties (audio-graph property dictionary,
0x253aed–0x253b4e, contiguous — one node's property group):

| Property | Offset | Role |
|---|---|---|
| `kStreamGainRequest` | 0x253aed | group name for a gain-change request |
| `kStreamGain` | 0x253b00 | target gain value |
| `kStreamMap` | 0x253b0c | which channels/streams the gain applies to |
| `kRampTimeSecs` | 0x253b17 | ramp duration (seconds form) |
| `kRampShape` | 0x253b25 | ramp curve selector (shape is an enumerated choice, not just linear) |
| `kDuckStreamRequest` | 0x253b30 | ducking request, same group |
| `kDuckLeveldB` | 0x253b43 | duck depth, in dB |

Plus singletons elsewhere in the dictionary: `kGainDB` 0x2534e3,
`kDLGain` 0x253c37, `kDlinkVoldB` 0x25445b (downlink volume in dB — the
canonical downlink level), `kSignalLeveldB` 0x2549d4,
`kSignalMuteOutput` 0x254a34. Gains are carried **in dB** end to end.

Note on addressing: the `k*` names have **no direct pointer references**
anywhere in rkof — the dictionary is referenced by the graph framework
(name table + per-node descriptors held in the graph image's RAM data),
so individual property consumers cannot be xref'd from the name strings.
Stated as a limit, not filled in.

## 3. Loudness EQ layer

- Names only, in the same property dictionary: `kLoudnessEQGainStep`
  0x254ba2 and `kLoudnessEQCoefficients` 0x254bb6 (adjacent — one
  property group).
- DSP side: `sbd1.bin` (DSP graph image) contains `_updateLoudnessEQ`
  at 0x11539b in the `DSPGraphPkgInterfaceNode.cpp` method table
  (0x11535c), next to `_createDSPGraph` / `_enableToneDetect`. So the
  loudness EQ is a **DSP-graph node whose coefficient set is updated as
  a property**, not a host-side table.
- Shape (specification, no values): the coefficient set is **indexed by
  gain step** — `kLoudnessEQGainStep` is the index, `kLoudnessEQCoefficients`
  the per-step coefficient block. I.e. as the applied stream gain moves,
  the EQ compensates in discrete steps: one coefficient block per gain
  step, selected by the current step, pushed to the DSP node via
  `_updateLoudnessEQ`. This is the classic loudness-compensation shape
  (bass/treble lift at low listening levels, flattening as gain rises),
  implemented as a step-indexed table so updates are atomic property
  writes rather than continuous filter recomputation.
- What could not be determined locally: number of steps, step size in
  dB, coefficient count/format. Those live in the DSP graph data, not
  in any string/property surface; extracting them would be coefficient
  dumping, which is out of scope for this shard anyway.

## 4. Coherence with AVRCP absolute volume — who wins, ramping

- The BT stack implements **both** AVRCP roles as separate modules:
  `AVRCP Controller` 0x24deab and `AVRCP Target` 0x24debc (btstack area;
  CLI group `avrcp commands` registered at 0x21c1c, handler 0xae31d).
  No Apple-specific absolute-volume strings exist — AVRCP volume is
  stock profile behaviour in the stack, feeding the same stream-gain
  path as everything else.
- There is exactly **one gain authority**: the stream gain in the audio
  layer (§2). Every input — AVRCP absolute volume (Target role),
  AACP-side state, stem swipe, adaptive features — is normalised into
  a `kStreamGainRequest` against that authority; nothing writes the DSP
  gain directly. That is why the firmware needs no conflict rule
  between "AACP volume" and "AVRCP volume": by the time either reaches
  the audio layer it is the same request type, and **last request wins,
  applied as a ramp** (`kRampTimeSecs` + `kRampShape`; ms form in the
  setVol primitive). Timestamped application (`useTs`/`volTs`) is what
  keeps left/right buds coherent during the ramp.
- The AACP side of volume is, per the LibrePods rescope
  (librepods-aacp-reference.md §8), **not** a stream-volume opcode: the
  public host contract has no AACP set-stream-volume command, and this
  analysis agrees — `Set Stream Volume` exists only as the internal
  audio-graph command above (a debug/CLI surface of the graph node),
  with no AACP handler registration pointing at it. The volume family
  an external host actually sees is the control-command set
  (0x1F chime volume, 0x23/0x25 volume swipe, 0x26 adaptive volume,
  0x27 software mute) whose state the bud must accept, store and echo.

### Transfer hypothesis for AB1571AM (AACP + AVRCP)

1. Keep **one** gain authority in the CM4 audio path (the Airoha
   stream/DSP gain), and make AVRCP absolute volume, HFP volume sync
   and any AACP-visible volume state all write to it — never parallel
   state that can diverge (the macOS bug shape in the rescope is
   host-UI state vs bud state divergence).
2. Implement the **control-command state echo for the volume family**
   (0x1F / 0x23 / 0x25 / 0x26 / 0x27) after AACP notification
   registration (0x000F): accept writes, persist them (NVKEY-backed,
   like Apple's per-device config keys §5), echo current values on
   registration. This is the actionable C2, unchanged from the rescope.
3. Apply gain changes **ramped, not stepped**: a short fixed ramp
   (tens of ms class) on every host-driven change, with both buds
   applying at a shared time reference (MCSync clock) to mimic the
   timestamped primitive. Airoha's stack already ramps DSP gain for
   its own fades; the requirement is that host volume changes go
   through that path rather than an instant register write.
4. Loudness EQ is **optional garnish** (per the rescope): if added,
   the Apple shape is a small step-indexed coefficient table keyed by
   current gain step, updated atomically with the gain — a data table
   in NVKEY (candidate C3 pattern), not new DSP code.

## 5. Persisted volume-family state (per-device config keys)

The NVRAM/config key table (packed keys at 0x2303e4–0x230571, each
referenced from code) holds the volume family's persistent state —
per-device, surviving hosts, which is why a host change "sticks":

`chimeVol` 0x23046d · `caseVol` 0x23053f (case tone volume) ·
`avmode` 0x2304db (Adaptive Volume mode, §6 of SPEC-events companion /
§6 below) · `anc_var` 0x230407 · `sslmode` 0x23054f · plus the
feature-mode keys `ppemode`, `stdymode`, `ysmode`, `psmode`.
Host-visible control-command values and these keys are the same state
seen from two sides: AACP writes land here; registration-time state
push reads from here.

## 6. Adaptive Volume

Full treatment in the companion file's §3 (it shares its state object
with the volume-settings unit). Summary: Pro 3-only in 9B47 (absent
from Pro 2 rkof — zero `adaptive` strings); driven by eardrum SPL
estimates (`setDrumSPL` / `setSmoothSPL` — raw and smoothed SPL inputs
to the state object at RAM 0x20002a48, mode byte at +0xC); mode stored
as AACP-style boolean (1=on, 2=off) in config key `avmode`; tuning
parameter sets exposed as CLI groups `avaa..avae`, `avla/avlt/avls`
with pre-ramp / post-ramp parameters (auto-anc group at 0x24f279 shows
the same pre-ramp/post-ramp pattern for gain transitions).

## 7. Ghidra leg status

Ghidra 11.4.2 headless imported rkof.bin (BinaryLoader, base 0,
ARM:LE:32:Cortex) and completed auto-analysis; a post-script
(XrefDump.java, in this directory) decompiling the functions that
reference the strings above produced no output within ~25 minutes
under host contention and was terminated; its output never landed. All claims above rest on the string + literal
xref + targeted Capstone disassembly legs, which are complete and
saved in this directory; no claim waits on the Ghidra output.
