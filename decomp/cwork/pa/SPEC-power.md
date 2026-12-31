# SPEC — Apple bud power management + scheduling (PA Phase 1, worker A)

Date: 2026-12-31. One level deep, per brief. Corpus:
`apple-firmware/ftab_Pro3_9B47/` — `rkos.bin` (134,176 B, RTKit kernel),
`rkof.bin` (2,546,848 B, feature layer), `apmu.bin` (5,372 B, PMU
firmware). Addresses are file offsets in the named segment.
Specification only; no Apple code reproduced beyond short naming
strings.

## 1. What each piece is (evidence)

- `rkos.bin` identifies itself: `RTKit_release-3514.0.15.release`
  (rkos 0x16090), `RTKitOSPlatform-3431.46.4~000031` (rkos 0x20818).
  Same head pattern as rkof (offset table then Thumb-2 code); the
  kernel and feature layer share the RTKit runtime.
- `apmu.bin` identifies itself only by
  `AccessoryPMUFirmware-38~4816.RELEASE` (apmu 0x14b4). The rest of
  the segment is high-entropy table data with no readable strings —
  **no power-state names are extractable from apmu by this leg**;
  anything about APMU internal states would be invention. The PMU is
  a separate, mostly opaque core; the observable power behaviour
  lives in rkos/rkof.

## 2. Kernel scheduling / power states (rkos)

- Task-state vocabulary in the kernel's task-list dump
  (`RTKit Task List:`, rkos 0x16e85): `RUNNABLE`, `SUSPENDED`,
  `WAITING`, `SEMWAIT`, `BLOCKED`, `IDLE` (rkos 0x16fe8–0x1701f) —
  a Mach-style task/thread state set, with semaphore waits as a
  distinct state (SEMWAIT). Scheduling is preemptive RTOS with
  blocking on semaphores/waits, not cooperative polling.
- The kernel's own status line: `Awake: %d Busy: %d Polling: %d
  Panic mode: %d` (rkos 0x1723e; identical string in rkof at
  0x2588e5). Four global booleans summarise the whole power posture:
  **Awake** (system not sleeping), **Busy** (work pending — sleep
  inhibited), **Polling** (a polling loop is active, i.e. something
  chose polling over interrupt/wait), **Panic mode**. This is the
  kernel's sleep-decision surface: sleep is what happens when Awake
  is asserted false and nothing is Busy.
- Sleep transition is a logged, named event on the feature layer:
  `!xition: %x to SLEEP` (rkof 0x258e3a, in the rtbuddy/rtkit region
  beside `rtbuddy`, 0x258e32) — transitions carry the from-state (%x)
  and are logged at transition time.
- Sleep/wake is a **registration** model on the feature layer:
  `regSleepWake` / `register for sleep wake notice` (rkof
  0x2522e7/0x2522f4) — subsystems register for sleep/wake
  notification rather than polling a global flag; `will_power_cycle`
  / `did_power_cycle` (rkof 0x24b0cf/0x24b0e0, AOP CLI block) bracket
  power cycles as paired before/after events. A `schedule-wake`
  command (rkof 0x24b036) exists in the AOP CLI — wake can be
  scheduled ahead, not only event-driven.
- Sensor/power coupling: the AOP sensor tester block exposes
  `-powerMode` (rkof 0x24b11d) and prints `PowerMode:` (0x24b23a)
  alongside report/decimation intervals — sensor pipelines have
  explicit power modes traded against sampling rate, configured per
  stream, not globally.
- Reset cause is surfaced, not hidden: `Device was reset (BT_WAKE at
  0)` (rkof 0x24cbd2) — wake/reset source is recorded and printable.
- Watchdog (shared with SPEC-connection-pairing §1d):
  `watchdog_rtk.cpp` (rkof 0x24e0d1), expiry warning
  `Watchdog is about to expire (p=%lld e=%lld)` present in **both**
  rkof (0x24a4fa) and rkos (0x16975) — the watchdog is a kernel-level
  facility with period/expiry in 64-bit ticks and a pre-expiry
  warning, i.e. deadlines are expressed in ticks and checked by the
  kernel, not by each task.

## 3. Timer / deadline structures in rkof relevant to scheduling

- ULLA response-wait timeout (SPEC-connection-pairing §1b): a
  named wait state + a timer whose expiry logs the full state
  vector. Pattern: **every blocking wait gets a deadline and a
  diagnostic dump on expiry**, no unbounded waits in the link layer.
- Find My: `nearby_timeout` and `keyroll_period` / `next_keyroll`
  keys (rkof 0x24fdb9/0x24fde5/0x24fdac) — periodic work (key roll,
  nearby advertising windows) is parameterised as named periods in
  the service's config, i.e. periods are data, settable per service,
  not hard-coded delays.
- `TIMEOUT` as a named state/result in the fmns block (rkof
  0x24fcc1): timeout is a first-class outcome value, like the
  disconnect reasons — callers branch on it, not on elapsed-time
  checks.

## 4. Mapping to a FreeRTOS / CM4 target (the TB side) — ideas only

Each item names the Apple evidence and the TB analogue; these are
design inputs, not findings about TB code.

1. **Busy-inhibited sleep with a 4-flag posture.** Apple: Awake /
   Busy / Polling / Panic summary (rkos 0x1723e). TB analogue: a
   single "sleep inhibited" refcount/flag set owned by the RTOS
   idle path — subsystems assert Busy instead of each open-coding
   delay loops; the Polling flag makes accidental polling visible
   in one status read (useful on the Studio/UART log).
2. **Sleep/wake registration, not flag polling.** Apple:
   regSleepWake (rkof 0x2522e7). TB analogue: a register-for-notice
   list called in order on sleep entry/wake — the natural home for
   ANC/DSP quiesce and restore sequencing, replacing scattered
   state checks.
3. **Deadline + state-dump on every protocol wait.** Apple: ULLA
   wait_resp_timeout (rkof 0x24be9c). TB analogue: RHO/MCSync waits
   get a tick deadline; on expiry, log (state, event, role) before
   acting. Directly extends survey candidate C1 and the NR fix's
   logging gap.
4. **Periods as config data.** Apple: keyroll_period /
   nearby_timeout keys. TB analogue: handover/sniff/advertising
   periods in NVKEY records (Studio-editable) instead of compiled
   constants — tuning without a reflash, under the existing
   emulator-first gate.
5. **Per-pipeline power modes.** Apple: sensor `-powerMode` traded
   against report interval (rkof 0x24b11d). TB analogue: ANC/audio
   pipeline power mode tied to stream state (STREAM_OPEN vs idle),
   driven by the same state machine that owns the stream — no
   separate power heuristic.
6. **Wake-source recording.** Apple: BT_WAKE reset-cause string
   (rkof 0x24cbd2). TB analogue: record last wake/reset cause in a
   retained register/NVKEY and expose it over RACE — cheap, and it
   closes the "why did it reset" half of field diagnosis.

## 5. Not determinable from this leg (named)

- APMU internal state machine: segment is opaque tables to strings
  analysis; needs disassembly of the PMU core's code (different,
  unidentified core format — its head pattern differs from
  rkof/rkos).
- Numeric values: watchdog period, sleep latencies, timer tick rate.
  No constants decoded cleanly enough to quote; none invented.
- Whether rkos "Polling" is set by any bud workload in practice:
  the status field exists; its users were not traced.

Artefacts: `work/rkos-pro3.strings.txt`, `work/apmu-pro3.strings.txt`,
`work/rkof-pro3.strings.txt` in this shard's scratch dir.
