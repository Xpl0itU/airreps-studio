# PA Phase 1B — Conversation awareness + in-ear events: specification notes

Shard: PA-P1B (events half). Same corpus, addressing and legs as
SPEC-volume.md §0 (flat Thumb-2 rkof, base 0, file offsets as evidence).
Specifications only — trigger conditions and state-machine shapes, no
coefficients, no copied code.

## 1. Conversation awareness (CA)

### 1.1 Surfaces

- AACP side (from the LibrePods reference, cross-checked here): control
  command **0x28 conversation detect config** (bool 1=on / 2=off),
  speaking-level notifications on opcode **0x004B** (values 1/2 =
  speaking, 3 = stopped, 8/9 = normal), feature-flag gating via the
  host's 0x004D flags packet.
- Firmware side in rkof: CLI group `conv_detect` / `conversation detect
  commands` (strings 0x24f54b / 0x24f557; registration record at
  0x21d98, handler 0xa5d30). Its subcommand table (name-pointer array
  at 0x22f870) is the best structural map of the CA engine:

  `mode` · `conv_signal` · `dl_signal` · `triggers` · `ongoing` ·
  `source_pause` · `source_reset` · `tvad` · `addrs` · `take_capture`
  (strings 0x24f574–0x24f5d8)

- Persisted state/metrics (config-key table, 0x2304xx): `cdmode`
  0x2304c7 (CA mode), `cdAt` 0x2304ce, `cdDaily` 0x2304d3 (daily
  trigger counter), `conStMet` 0x2304e9 (conversation-state metrics).
  CA keeps **per-day trigger counts** — it is a metered, logged feature,
  not a fire-and-forget duck.

### 1.2 Trigger conditions (structure)

From the subcommand vocabulary + the VAD property surface, the CA
pipeline is:

1. **Voice-activity front end**: `tvad` = a dedicated VAD instance for
   this feature. Properties: `kVADSampleRate` 0x2534a8,
   `kVADSFrameSize` 0x2534b7, `kVADScore` 0x2534c6, `kStartVAD`
   0x2534d0; AOP-offloaded variant: `kAOPVADEnable` 0x2547ee,
   `kAOPVADScore` 0x2547fc; CC-tuned variant: `kCCVAD` 0x254809,
   `kCCVADMode` 0x254821, `kCCVADTestOffset` 0x254810. DSP side:
   `_setTVADEnable` in sbd1 at 0x114ad8. So VAD runs on the always-on /
   DSP side and produces a **score**, not a binary.
2. **Two signals are compared**: `conv_signal` (the wearer's-voice /
   conversation signal) vs `dl_signal` (the downlink — what is playing).
   This is the own-voice discrimination step: CA fires on the wearer
   speaking, not on the media containing speech. `triggers` exposes the
   trigger source/cause; `ongoing` is the latched in-conversation state.
3. **State result — ducking, not muting**: on trigger, the engine issues
   a duck against the downlink stream through the same property group
   as stream gain: `kDuckStreamRequest` 0x253b30 with depth
   `kDuckLeveldB` 0x253b43 (a dB value — the duck amount is a parameter,
   expressed in dB, applied on top of the current stream gain), and
   `kDuckStream` 0x2541c5 selects the stream. `source_pause` shows the
   engine can alternatively/additionally pause the source. On release
   (VAD score falls, speaking stops — host-visible as 0x004B value 3,
   then 8/9 normal), the duck is withdrawn through the same ramped gain
   path as any volume change (SPEC-volume §2: ramps are part of the
   gain primitive, so duck in/out is ramped by construction).
4. **Host visibility**: the bud reports speaking level to the host
   (0x004B); per the LibrePods record, non-Apple hosts apply their own
   ducking host-side from those levels — the bud-side duck above is the
   Apple-host behaviour. ANC mode is **not** changed by CA in any
   surface found here: no CA→ANC-mode linkage strings or xrefs; the
   result is downlink duck (+ optional source pause) only. (Adaptive
   transparency changes people associate with CA are the AutoANC /
   adaptive-ANC path, a separate group: `auto anc commands` 0x24f282
   with `strength`, `pre-ramp`, `post-ramp` parameters at
   0x24f297–0x24f2b3.)

### 1.3 Debounce / hysteresis shape

What is evidenced: a **score** (continuous VAD score property), a
two-signal comparison (conv vs downlink), a latched `ongoing` state
distinct from the instantaneous trigger, and daily trigger metering.
What is **not** in the analysable surface: the numeric thresholds,
hangover timers and minimum-dwell values — they are tuning data in the
DSP graph / AUxx-class blobs, not strings or code constants reachable
by this shard's legs. Specification-level shape that the evidence
supports: score-threshold crossing starts a trigger; the `ongoing`
latch + `source_pause`/`source_reset` pair implies asymmetric
enter/exit (enter on sustained own-voice score, exit on score fall +
reset of the source state), i.e. hysteresis is structural (separate
enter condition, latched state, explicit reset), with the actual
time constants in DSP tuning. Do not quote numbers for CA timing from
this shard — none were found.

## 2. Adaptive Volume (cross-ref SPEC-volume §6)

- CLI group `Adaptive Volume commands` (help string 0x24f2de;
  registration record at 0x21c70, handler 0x8b004 in
  `audiomgr_api_volume_settings.cpp`). Subcommands: `mode set|get`,
  `setDrumSPL`, `setSmoothSPL`, `getState`.
- Inputs: **eardrum SPL estimates** — a raw drum-SPL value and a
  smoothed drum-SPL value are separate inputs to the AV state object
  (RAM 0x20002a48; mode byte at +0xC, read by `getState`). The
  smoothing is a distinct stage with its own setter (`setSmoothSPL` →
  apply function 0x8aef4), i.e. AV consumes a time-smoothed SPL, not
  instantaneous samples — that smoothing is its rate limiter.
- Mode set function 0x894a0: accepts only values 1/2 (AACP boolean
  encoding), persists via the function at 0x8957c which references the
  `avmode` config key (0x2304db); on enable it fans out to the stream
  processors (calls into the on-body/volume-settings unit at 0xdf924
  and a ramp helper invoked with stream ids 5,7,4,6,8 on disable —
  transitions are executed as per-stream ramps, cf. the `pre-ramp` /
  `post-ramp` parameter names in the sibling auto-anc group).
- Adjusts: downlink playback level as a function of estimated SPL at
  the eardrum (personalised-volume behaviour), bounded by the same
  stream-gain authority as everything else (SPEC-volume §4). Tuning
  parameter sets are exposed as CLI names `avaa avab avac avad avae`
  and `avla avlt avls` (0x24f2b3–0x24f2d6; two handler sites 0x89b90 /
  0x89eec) and persisted config keys `aav2` 0x23051b and `aaStren`
  0x230520 (adaptive strength). Semantics of the individual ava*/avl*
  parameters are not labelled in the firmware; not guessed here.
- Pro 3 only: Pro 2 rkof (9B47) contains **no** Adaptive Volume surface
  at all (zero `adaptive` strings; no setDrumSPL/setSmoothSPL/avmode).
  Volume manager, ducking and loudness EQ exist in both.

## 3. In-ear / on-body events

### 3.1 Naming and generations

- Pro 3: a **wear state tracker** (`wearstate` / `wear state tracker
  commands`, strings 0x256948 / 0x256952; registration in code at
  0x180462) and an **ON_BODY / OFF_BODY** state pair (0x250adf /
  0x250ae7). Pro 2: the same event is named **IN_EAR** (string in Pro 2
  rkof) with an `inear commands` CLI and a `cr_inear` crash-report key
  (also present in Pro 3 at 0x250358, referenced from code at 0xc8a00,
  0x16ee0c, 0x17ca5a — in-ear state is recorded in crash logs, i.e. it
  is treated as a first-class system state).
- Sensor inputs: optical samples are first-class (`Timestamp latest
  optical sample`, string 0x24f425, in the sensor CLI group alongside
  accel samples and case/lid state). The on-body object carries
  **five channel bytes** (offsets +0x44…+0x47 and +0x4c, below).

### 3.2 The on-body decision function (Pro 3, fully decoded)

Function 0xdf3d0 (`audiomgr_api_volume_settings.cpp` unit — on-body
state lives in the volume-settings compilation unit, i.e. it directly
gates audio behaviour). Disassembly: `dis_onbody.txt`.

1. It queries a sensor service through a vtable object
   (`[obj+0x28]`, call 0x1ccc58). If that call returns non-zero
   (service busy / override path), the candidate state is taken from
   **channel byte +0x44 alone** (fast path at 0xdf420).
2. Normal path: the five channel bytes (+0x44, +0x45, +0x46, +0x47,
   +0x4c) are passed to a sensor-service method (0xdf82c → vtable
   +0x24 of the object at RAM 0x20114b44+0x70) and then combined
   locally by an explicit rule (0xdf3fc–0xdf41a): if ch44==1 and
   ch45==1 and ch46==0 the candidate is ch47, otherwise the candidate
   is ch4c. I.e. **a channel-agreement gate**: three channels must be
   in a specific pattern before the fourth is trusted; otherwise a
   fifth (fallback) channel decides. This is a plausibility vote, not
   a single-sensor threshold.
3. **Edge-triggered commit**: candidate bit is compared with the
   stored state byte at +0x4a; if equal, the function returns with no
   side effects (0xdf428–0xdf42c). Only on a **change** does it store
   the new state, log `ON_BODY`/`OFF_BODY`, notify a listener
   (0xdf18c, with the object's sub-object at +0x18 and the inverted
   state bit) and tail-call the downstream handler at 0xdf470.
   Consumers therefore see exactly one event per transition — no
   event stream to debounce downstream.
4. The state feeds volume behaviour in the same unit: a neighbouring
   function in this unit (0xdf948) calls the Adaptive Volume mode
   getter (0x88e7c) — on-body state and AV/volume state are consulted
   together when audio settings change.

Debounce structure, honestly bounded: the debounce is (a) the
multi-channel agreement gate, (b) the sensor service's own
classification (behind the vtable call — its internal thresholds and
any persistence timing are in the sensor/AOP firmware, not in this
function), and (c) edge-triggered single-shot event delivery. No
timer constants are visible in this function; any dwell/hangover
timing lives inside the sensor service. The shape to copy is
(a)+(c): **require channel agreement before trusting a transition,
and emit exactly one edge event per committed transition**.

### 3.3 Resulting state changes

On-body transition → listener notification in the audio-settings unit
(the +0x18 sub-object) + downstream handler 0xdf470. Downstream
effects evidenced in this shard: volume/AV behaviour consults the
state (§3.2.4); the AACP-visible effect is the ear-detection
notification (opcode 0x0006: per-bud 0=in ear, 1=out, 2=in case, per
the LibrePods record) and the standard consequences (pause/resume,
single-bud ANC config 0x1B, ear-detection config 0x0A). ANC-mode
switching on removal is a host/profile behaviour layered on the same
edge event, not a separate sensor path.

## 4. TB comparison point — the double-connection drop

Programme context (from the maintainer's programme record): TB's
double-connection bug is a single-bud drop ~1 s after **in-ear
insertion**, bud-initiated teardown, with the insertion→teardown
trigger hop unproven; the convicted decision point is unconditional
role-state adoption from a local mirror with no partner present.

What the Apple side contributes:

- Apple's insertion event is **not** a raw sensor edge: it is the
  output of a channel-agreement gate plus a sensor-service
  classification, committed once, edge-triggered (§3.2). A transient
  or partial insertion (one channel flickering) produces **no event
  at all** — nothing downstream can act on a half-insertion.
- The event is delivered to consumers as a single state change with
  the state stored in exactly one place (+0x4a in Apple's object);
  consumers read the committed state, they do not re-derive it from
  sensors or from a partner mirror.
- Transfer note for the TB investigation (hypothesis, not a finding):
  if TB's insertion path re-derives "in ear" from a mirrored/partner
  state rather than from a locally committed, gated edge event, then
  a role-handover that runs inside the same ~1 s window can consume a
  stale or partner-less mirror value — which matches the convicted
  decision point's shape. The Apple-side fix pattern is: gate the
  insertion transition locally (multi-signal agreement), commit it
  once, and let topology work (role handover) read only the committed
  state — plus the standing C1 rule (no topology change in the first
  seconds after connect; the insertion event and the post-connect
  window overlap in real use).

## 5. Limits

- CA timing/threshold constants and the sensor service's internal
  classification were not reachable from rkof strings/code in this
  shard (DSP/AOP-resident tuning); §1.3 and §3.2 state exactly where
  the evidence stops.
- `k*` audio-graph properties are name-table entries with no direct
  code xrefs in rkof (framework-resolved); consumers are identified
  by unit adjacency, not by xref proof.
- Ghidra headless auto-analysis of rkof completed; its decompile
  post-script had not produced output at report time (see
  SPEC-volume.md §7). No claim above depends on it.
