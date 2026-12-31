# SPEC — Apple bud connection / pairing state machines (PA Phase 1, worker A)

Date: 2026-12-31. Corpus: `apple-firmware/ftab_Pro3_9B47/rkof.bin`
(2,546,848 B, AirPods Pro 3, 9B47) primary; Pro 2 `ftab_Pro2_9B47/rkof.bin`
cross-checked (every headline string below present in both, verified by
count). All addresses are **rkof file offsets**; see "Load model" — file
offset is the address space used throughout.

Independent specification only: behaviour and state machines inferred from
the Apple image. No Apple code or bytes reproduced beyond short string
literals that name states/functions.

## Load model — what was actually loaded, and which leg ran

- `rkof.bin` has **no valid Mach-O header**: a full scan of every FTAB
  segment in `ftab_Pro3_9B47/` for MH_MAGIC/MH_MAGIC_64 with a sane
  header (cputype ARM, plausible ncmds/sizeofcmds) found **zero** hits.
  The single MH32-magic byte pattern inside rkof at `0x26480` is a code
  coincidence: the surrounding bytes disassemble as Thumb-2
  (`push {…}` at `0x2648c`, `ldr.w`/`str` sequence following).
- The image is **Thumb-2 (ARMv7-class, 32-bit)** code, not AArch64:
  zero AArch64 `ret`/`stp x29,x30` patterns in 636,712 words; abundant
  Thumb `push {…,lr}` / `bx lr`. First 0x80 bytes are a small-value
  offset table (0x1f9, 0x2e1, 0x291, 0x375, 0x23b39 …), not code.
- String pointers stored in the image **equal file offsets** (proven:
  the ULLA event-name references and literal pools resolve with base 0;
  e.g. pool word at `0xb8280` = `0x24fed7` = offset of
  `findMyNetworkNvmFlushCommittedPairingInfo`). So no base assumption is
  needed: VA ≡ file offset in this dump.
- Leg that ran (task-sanctioned fallback): strings extraction with
  offsets (28,619 strings, Pro 3 rkof), literal-pool xref scan
  (LE32 word == string offset), and Capstone Thumb-2 disassembly of
  targeted regions. **Ghidra leg did not run**: with no Mach-O header,
  Ghidra would be a raw-binary Thumb import duplicating the Capstone leg;
  the pilot project on this box (`ghidra-pilot/`) targets the TB CM4
  image, not Apple. Literal pools desync linear disassembly locally;
  claims below rest only on stretches that decoded cleanly or on
  string/table evidence, and are hedged where they do.

## 1. ULLA / bud-link state machines

There are **two distinct state machines**, at two layers. Conflating them
was the main trap in the first-pass survey.

### 1a. BTS link state (host-facing ACL/link layer)

Name table, contiguous strings at `rkof 0x24d93f`+, in enum order as
stored (index inferred from storage order, starting at CONNECTED;
earlier indices, if any, are not in this table run):

| # (rel.) | State | String offset |
|---|---|---|
| 0 | `CONNECTED` | 0x24d93f |
| 1 | `CREATING_CONNECTION` | 0x24d94d |
| 2 | `ACCEPTING_CONNECT` | 0x24d964 |
| 3 | `POST_CONNECT_BUSY` | 0x24d978 |
| 4 | `ENFORCING_POLICY` | 0x24d98c |
| 5 | `SETTING_ROLE` | 0x24d9a0 |
| 6 | `DISCONNECT_IN_PROGRESS` | 0x24d9b1 |
| 7 | `DISCONNECTED` | 0x24d9c8 |

Behavioural reading (specification):

- `POST_CONNECT_BUSY` sits **between connect-accept and policy/role
  work**: the sequence implied by the ordering is
  CREATING_CONNECTION / ACCEPTING_CONNECT → POST_CONNECT_BUSY →
  ENFORCING_POLICY → SETTING_ROLE → CONNECTED, with
  DISCONNECT_IN_PROGRESS → DISCONNECTED as the teardown arc from any
  state. Role setting (`SETTING_ROLE`) is a **late, separate** state,
  reached only after the post-connect busy window and policy
  enforcement. This is the structural fact behind survey §6's design
  rule; the table order is the evidence, the transition arcs are the
  natural reading of a linear state-name table and are labelled
  inferred.
- A second, coarser activity enum at `0x250505`+ includes `DOCKED`,
  `CASE_LID_OPEN`, `IN_EAR`, `ON_HEAD`, `TABLE_TOP`, `COUPLED`,
  `BUD_SWAP_IN_PROGRESS` (0x2505cb), `CONNECTION_IN_PROGRESS`
  (0x2505e0), `FWUP`, `NEW_FW_BOOT` — physical/activity states tracked
  separately from link state, i.e. topology-relevant events (bud swap,
  coupling) are first-class inputs, not side effects of the link layer.

### 1b. ULLA Manager state machine (bud↔bud session/stream layer)

State-name strings at `rkof 0x24bf4a`+, storage order:

```
INIT, IDLE, HOST_SETUP, WAIT_START_SESSION_RESP, WAIT_LOCAL_FLOW_OFF_DONE,
CONTROLLER_SETUP, DSP_SETUP, SESSION_OPEN, STREAM_HOST_SETUP, STREAM_OPEN,
WAIT_AUDIO_STOPPED, STREAM_HOST_TEARDOWN, WAIT_STOP_SESSION_RESP,
CONTROLLER_TEARDOWN, HOST_TEARDOWN, WAIT_ABORT_RESP, NOCHANGE
```
(`ULLA_MGR_STATE_*`, 0x24bf4a–0x24c137.)

Event-name strings at `0x24b61a`+ (`ULLA_MGR_EVT_*` / `ULLA_MGR_EVENT_*`,
~45 events), the load-bearing ones:

- Session: `EVT_INIT`, `EVT_SM_RESET`, `EVT_SESSION_START_REQ`,
  `EVT_UHI_SESSION_STOP_REQ`, `EVT_SESSION_STOP_REQ_FROM_PEER`,
  `EVT_SESSION_START_RESP_FROM_PEER`, `EVT_SESSION_STOP_RESP_FROM_PEER`,
  `EVT_SESSION_READY_FROM_DSP`, `EVT_PEER_SESSION_STOPPED`.
- Stream: `EVT_UHI_STREAM_START_REQ/STOP_REQ`,
  `EVT_STREAM_START_REQ_FROM_PEER`, `…_STOP_REQ_FROM_PEER`,
  `…_START_RSP_FROM_PEER`, `…_STOP_RESP_FROM_PEER`,
  `EVT_STREAM_READY_FROM_BTC`, `EVT_STREAM_STOP_RESP_FROM_BTC`,
  `EVT_STREAM_START_RESP_FROM_DSP`, `…_STOP_RESP_FROM_DSP`,
  `EVT_STREAM_READY_FROM_DSP`, `EVT_STREAM_HOST_SETUP_CMPLT`.
- Link/config: `EVT_UTP_LINK_AUDIO_CONFIGURED/DECONFIGURED`,
  `EVT_PEER_DSP_CFG_CMPLT`, `EVT_APP_SETUP_COMPLETE`,
  `EVT_DSP_SETUP_CMPLT`, `EVT_LSTO_UPDATED_COMPLETED`,
  `EVT_UNSNIFF_COMPLETED`, `EVT_ULLA_LINK_UP`, `EVT_ULLA_LINK_DOWN`,
  `EVT_GOT_DATA_PATH_CFGS`, `EVENT_SNOOP_MODE_UPDATE/ENABLED/DISABLED`,
  `EVENT_LOCAL_FLOW_OFF_DONE`, `EVENT_ABORT_REQ_FROM_PEER`,
  `EVENT_ABORT_RESP_FROM_PEER`, `EVT_DISCONNECT`, `EVT_ABORT`.
- Peer protocol messages (`ULLA_MGR_UTP_MSG_ID_*`, 0x24c896+):
  START/STOP SESSION REQ/RSP, START/STOP STREAM REQ/RSP, DSP_CFG_CMPLT,
  SOURCE_DISCONNECTED (0x24ca04).

Specification points:

1. **Every peer interaction is request/response with an explicit WAIT
   state** (WAIT_START_SESSION_RESP, WAIT_STOP_SESSION_RESP,
   WAIT_ABORT_RESP). The manager never assumes a peer action completed;
   it parks in a named wait state until the peer's response event
   arrives.
2. **Response-wait timeout exists and dumps the full state vector.**
   Format string at `0x24be9c`:
   `[BTS] wait_resp_timeout | ULLA Mgr State=%d, ULLA Mgr Evt=%d (status=%d), substate=%d, Flow Ctrl State=%d, isPrimary=%d`,
   referenced from literal pool `0x32704`; the call site at `0x326ec`
   calls the common log function `0x2456c` with state/event/status
   loaded from the manager context (fields at ctx+0x04, ctx+0x18, and a
   byte at ctx+0x4c). So a stuck peer response is a **diagnosed,
   logged** condition carrying (state, event, status, substate,
   flow-control state, isPrimary) — not a silent hang. (What the
   manager does after logging — abort vs retry — could not be read
   cleanly: the literal pool at 0x32704 desyncs the following bytes.
   Named as an open leg, §5.)
3. **Setup is staged across three authorities** — host, controller
   (BTC), DSP — each with its own setup state and completion event
   (HOST_SETUP → CONTROLLER_SETUP → DSP_SETUP → SESSION_OPEN;
   stream adds STREAM_HOST_SETUP before STREAM_OPEN). A stage cannot
   be skipped: SESSION_OPEN requires DSP_SETUP_CMPLT and
   PEER_DSP_CFG_CMPLT events.
4. **Teardown is symmetric and staged** (WAIT_AUDIO_STOPPED →
   STREAM_HOST_TEARDOWN → WAIT_STOP_SESSION_RESP →
   CONTROLLER_TEARDOWN → HOST_TEARDOWN), and there is a dedicated
   abort path (EVT_ABORT / WAIT_ABORT_RESP) distinct from orderly
   stop.
5. **What is deferred while POST_CONNECT_BUSY** (answering the task
   directly, at the evidence level available): the BTS-layer ordering
   (§1a) defers **policy enforcement and role setting** until after
   the busy window; the ULLA-layer evidence adds that session/stream
   establishment is itself fully sequenced *after* link-up
   (`EVT_ULLA_LINK_UP` is an input event to a manager that starts in
   INIT/IDLE). Nothing in either machine performs a topology change
   inside the connect transition itself.

### 1c. Disconnect reason codes

Name table at `rkof 0x24bc25`+, storage order (enum order as stored):

```
REASON_NO_SPECIFIC, REASON_SECONDARY_ROLE_NOT_INITIATED,
REASON_SECONDARY_DISALLOWED_ACTIVITY,
REASON_SECONDARY_UTP_NOT_IN_ACTIVE_MODE,
REASON_SECONDARY_ILLEGAL_NUM_CONNECTIONS,
REASON_SECONDARY_INVALID_SOURCE_CONNECTION,
REASON_PRIMARY_ROLE_NOT_INITIATED,
REASON_PRIMARY_ULLA_ALREADY_CONNECTED,
REASON_PRIMARY_DISALLOWED_ACTIVITY,
REASON_PRIMARY_UTP_NOT_IN_ACTIVE_MODE,
REASON_PRIMARY_ILLEGAL_NUM_CONNECTIONS,
REASON_PRIMARY_INVALID_SOURCE_CONNECTION,
REASON_PRIMARY_SNOOP_DISCONNECTED, REASON_ULLA_LITE_UTP_DISCONNECTED,
REASON_NOT_APPLICABLE
```
(0x24bc25–0x24be22.) Plus mode-change result codes at 0x24bb83+:
`ULLA_MODE_CHANGE_SUCCESS / _ERROR / _FAIL_TO_BE_ESTABLISHED /
_SETUP_REJECTED_BY_PEER_ERROR / _LSTO_ERROR`.

Reading: reasons are **role-qualified** (separate PRIMARY and
SECONDARY families) and **precondition-coded** — most codes name a
violated precondition (role not initiated, disallowed activity, UTP
not in active mode, illegal number of connections, invalid source
connection) rather than a transport error. Where they are recorded:
they are the return/status vocabulary of the ULLA mode-change and
teardown path in the BTS adapter layer — the callbacks
`ulla_set_role_cb, status = %d` (0x24bb5f, pool xref 0x33b5c) and
`ulla_teardown_cb, status = %d` (0x24be47, pool xref 0x33cdc) log the
status at the adapter boundary (~0x33bxx–0x33dxx), i.e. every
role/teardown outcome is logged with its reason at the point it is
delivered to the host stack. No persistent (NVM) recording of
disconnect reasons was found in the strings surveyed — recording
appears to be log-only. Hedged: absence-of-string evidence.

### 1d. Buddy watchdog

- `watchdog_rtk.cpp` (0x24e0d1) — a dedicated RTKit watchdog module
  shared with the kernel (same strings in rkos, §SPEC-power).
- `RTBUDDY(%s): Watchdog error. Expected=%u, received=%u` at
  `0x258e8e`, pool xref `0x1bb4c0`. Call site at `0x1bb49a` calls log
  function `0x2456c` in a loop (0x1bb490↔0x1bb4a2) with
  expected = a dereferenced counter from a shared struct ([r4+4]→[0])
  and received = two saved registers — i.e. the buddy mechanism is a
  **counter/heartbeat exchange between cores** (rtbuddy = the RTKit
  buddy-core link; a buddy comm channel name string sits at
  0x251d5c, bytes `72 74 70 64 5f 63 6f 6d 6d 5f 62 75 64 64 79`).
  On mismatch it logs expected vs received.
- `Watchdog is about to expire (p=%lld e=%lld)` at `0x24a4fa`, pool
  xref `0x1a282c`: the watchdog carries a period (p) and an expiry
  (e) as 64-bit tick values and warns **before** expiry.
- **Period value: not determinable** from this leg. No constant near
  either call site decoded cleanly enough to name a number, and no
  period string exists. Claiming one would be invention. Consequence
  on expiry is, by the RTKit pattern and the "about to expire"
  warning, a core reset/panic path — the rkos side logs the same
  expiry string (rkos 0x16975) next to its panic machinery — but the
  exact consequence (reset vs panic-record-only) is **not proven**
  here and is listed as an open leg (§5).

## 2. Role / handover handling vs the TB NR fix

TB reference (from `pa-scratch/p0/RESULTS-NR-nrfix.md`, branch nr-fix):
the convicted TB defect is in `0x081FA540` (refresh) and
`0x081FAB14` (rhos_event_handler, id-9 case): a role value of 0x40
read from a **local mirror** was finalised into role state
([ctx+7] := 1, [ctx+0x2C] := 10, fan-out) **with no AWS partner link
present**. The NR fix adds one test per unit: adopted 0x40 ∧ AWS link
byte != 0x40 (link byte at 0x1424193C+8; 0x40 is provably stored only
after a partner frame is received) → skip finalisation, take the
existing non-finalising exit. Link-present behaviour is stock-identical.

Apple's design, from the evidence above:

1. **Role is a negotiated outcome, not a mirrored value.** In the BTS
   layer, role setting is its own link state (`SETTING_ROLE`,
   0x24d9a0), entered only after POST_CONNECT_BUSY and
   ENFORCING_POLICY. In the ULLA layer, role change is a peer
   protocol: `ulla_set_role_cb` delivers a **status** (0x24bb5f), mode
   change can be **rejected by the peer**
   (`ULLA_MODE_CHANGE_SETUP_REJECTED_BY_PEER_ERROR`, 0x24bbdb), and
   the manager tracks `isPrimary` as one field of its state vector
   (wait_resp_timeout format, 0x24be9c). There is no path in the
   enumerated machines where a locally stored role value finalises
   without a live peer exchange — the WAIT_*_RESP states are exactly
   the "partner must answer before we proceed" gate.
2. **Role-not-initiated is an explicit failure, not a default.**
   `REASON_PRIMARY_ROLE_NOT_INITIATED` (0x24bcfd) and
   `REASON_SECONDARY_ROLE_NOT_INITIATED` (0x24bc38) exist as
   disconnect/teardown reasons: attempting activity before role
   initiation completes is a coded, logged refusal.
3. **Verdict on NR: Apple's design validates the NR fix's core
   predicate and extends it in two ways NR did not adopt.**
   - Validates: NR's condition "no partner link ⇒ do not finalise
     role" is Apple's structural invariant, enforced by construction
     (role finalisation sits behind a peer-response wait state).
     Apple's version is stronger than NR's in one respect: NR's link
     byte is *sticky* (proves a partner frame was once received, per
     RESULTS-NR §2 caveat), whereas Apple's wait states gate on the
     **current** exchange, not a historical latch.
   - Extension 1 — **peer rejection is a first-class outcome.** NR
     (and TB stock) treat role adoption as local and unilateral once
     the link exists. Apple additionally handles the peer *refusing*
     a mode/role change (SETUP_REJECTED_BY_PEER) and codes it
     separately from local precondition failures. A TB-side adoption:
     when a handover is refused by the partner bud, log and remain in
     the pre-handover role rather than finalising locally.
   - Extension 2 — **role state is part of the diagnosable state
     vector.** Apple's timeout log always carries isPrimary with
     state/event/substate. TB-side adoption is cheap: include role in
     the existing RACE/UART teardown reason log proposed in survey
     candidate C1.
   - Residual Apple behaviour NR did not adopt, recorded for
     completeness: the **abort path** (EVT_ABORT / WAIT_ABORT_RESP)
     as a distinct alternative to orderly teardown, and
     `EVT_SM_RESET` — a full manager reset event, separate from
     disconnect. Neither maps onto NR's two patched units; both are
     candidates if TB handover work continues past the NR fix.

## 3. Pairing-record persistence (Find My network NVM)

Function-name strings (all rkof, Pro 3; same set in Pro 2):

| Function | String offset | Literal-pool xref(s) |
|---|---|---|
| findMyNetworkNvmSaveTempSessionNonces | 0x24fdff | 0xb74c0 |
| findMyNetworkNvmSaveTempPairingEpochs | 0x24fe5c | 0xb4fd8 |
| findMyNetworkNvmLoadPairingInfo | 0x24fe82 | 0x174588, 0x1748cc |
| findMyNetworkNvmFlushCommittedPairingInfo | 0x24fed7 | 0xb8280 |
| findMyNetworkNvmDeletePairingInfo | 0x24ff01 | 0xb832c |
| findMyNetworkNvmClearAll | 0x24ff23 | — |
| findMyNetworkNvmClearTempPairingInfo | 0x24ff3c | 0xb75c0 |
| findMyNetworkServiceUnenroll | 0x24ff6c | — |
| findMyNetworkServiceGetSavedSessionNonce | 0x24ffa7 | — |

Neighbour strings in the fmns block (0x24fd4a+): service name `fmns`,
keys/status words `advkey`, `unenroll`, `enrolled`, `next_keyroll`,
`nearby_timeout`, `sernum`, `info`, `enroll`, `commit`,
`keyroll_period`, `latch`; result words `success` (0x24fe25),
`failure` (0x24fea2), `Temp` (0x24fe2d), `Temp other bud` (0x24fe32),
`Temp case` (0x24fe41), `should be zeroes` (0x24fe4b),
`session nonce` (0x24feaa), `other bud session` (0x24feb8),
`case session` (0x24feca); unenroll reason
`UNENROLL_REASON_FACTORY_RESET` (0x24ff89).

Code-level evidence:

- The Flush function (prologue at `0xb806c`, pool at 0xb8280 naming
  it) opens by gating on a record-type/state field: it loads
  [ctx+0x24] and accepts only **0x1004 or 3** (`cmp r1, #0x1004` /
  `cmp r1, #3` at 0xb807c–0xb8084), then requires [ctx+0xc] (record
  pointer) non-null (0xb8088–0xb808c), else branches to its failure
  exits (0xb8230/0xb8238). It then copies/validates a **0xe7-byte**
  record body (call at 0xb8098 with r2=0xe7), initialises a work
  struct with -1 sentinels ([+0x48], [+0x4c] = -1; [+0]=1, [+4]=0 at
  0xb80b0–0xb80b8), calls the SaveTemp-side helper at `0xb4d70`, and
  computes a **byte-sum checksum over 0x20 bytes** (loop at
  0xb8106–0xb8116, per-byte call `0x1ce384`, count compared against
  0x20) before writing.
- LoadPairingInfo's code (pools 0x174588/0x1748cc) contains the same
  pattern twice: byte-sum loops over **0x20 bytes** (0x174518 loop)
  and over the range 0x60..0x80 = 0x20 bytes (0x174546 loop) —
  i.e. load verifies checksums over (at least) two distinct 32-byte
  fields of the record before trusting it.
- `success`/`session nonce` strings are pooled inside both the Flush
  function (0xb8288/0xb828c) and the Load function (0x174590/0x174594):
  both log/branch on the session-nonce field by name.

### State machine (specification)

States of a pairing record, from the function set + temp/commit
vocabulary (`Temp`, `Temp other bud`, `Temp case` are distinct temp
slots — the record is kept per-entity: self bud, other bud, case):

```
                 SaveTempSessionNonces / SaveTempPairingEpochs
   (no record) ───────────────────────────────────► TEMP
                                                        │  ▲
                              ClearTempPairingInfo ─────┘  │ (temp discarded,
                                                        ▼  │  committed untouched)
                                                     (gone)
   TEMP ── FlushCommittedPairingInfo ──► COMMITTED
   COMMITTED ── LoadPairingInfo ──► (in-RAM active record)
   COMMITTED ── DeletePairingInfo ──► (gone)
   any ── ClearAll ──► (gone)     any ── Unenroll ──► (gone; reason-coded,
                                                     e.g. FACTORY_RESET)
```

Semantics, per transition:

- **When temp is written:** during an enrolment/pairing session, as
  session nonces and pairing epochs are produced — two separate save
  entry points (nonces, epochs) write only the temp area. Temp writes
  never touch the committed record.
- **What triggers flush/commit:** an explicit
  FlushCommittedPairingInfo call after the session completes
  (the `commit` key in the fmns block, 0x24fdde, is the named trigger
  surface). Flush is **gated**: record type must be 0x1004 or 3 and
  the record pointer non-null, and the record is checksum-computed
  as part of the write. A record that fails the gate is not
  committed (failure exits at 0xb8230/0xb8238).
- **Load precedence:** LoadPairingInfo reads the **committed** record
  and verifies per-field 32-byte checksums before use; the temp area
  is not a load source (no load-temp function exists in the set).
  A checksum-failing committed record is therefore rejected at load
  rather than partially applied — the two checksum loops cover
  separate fields, so corruption is localised to a field.
  (Precedence of temp over committed at load: **none found** — temp
  is write-only staging until flush. This is the key semantic
  difference from an in-place store.)
- **Delete conditions:** DeletePairingInfo removes the committed
  record; ClearTempPairingInfo removes only temp (abort of an
  in-progress enrolment leaves the previous committed record valid);
  ClearAll removes both; Unenroll removes the enrolment with a
  recorded reason (FACTORY_RESET named; the reason vocabulary is an
  enum like §1c).
- **Key-roll:** `keyroll_period` / `next_keyroll` keys show epochs
  roll on a schedule; SaveTempPairingEpochs is the roll path — new
  epochs stage in temp and are flushed, so a power loss mid-roll
  leaves the previous committed epochs loadable. (Scheduling value
  not in strings; not claimed.)

TB mapping (survey candidate C4): this is a two-phase commit with
per-field checksums and an abort path. TB's NVDM in-place writes
have none of the three properties (staging, gate, abort).

## 4. Secure Pairing sequencing (brief)

- `Secure Pairing init` (0x252745, pool xref 0x266150 — a data-table
  reference in the tail region, i.e. registered in a service table),
  `Persist Pairing Record` (0x250ac8, pool xref 0x86850) — pairing
  completion is persisted through a named step, consistent with §3's
  transactional pattern.
- `seqManConfigSecurePairing` (0x252ce3, pool xref 0x13f85c) lives in
  `AudioSeqManagerAPI.cpp` (0x252ccc): Secure Pairing is configured
  as **sequencer steps**, not a monolithic call. Its function
  (~0x13f7xx) registers two items with consecutive IDs **0x3c1 and
  0x3c2** through the same register call (`0x1cc83e` at 0x13f808 and
  0x13f824), each followed by the same enable pair
  (`0x1c9138`/`0x1c9042`), and logs `Secure Pairing initiated...`
  (0x253053, pool 0x13f850) / `Secure Pairing terminating...`
  (0x25306f) at its boundaries; config keys `kSetSecurePairing`
  (0x254db7), `kSecurePairingMicIdx` (0x254dc9).
  Specification reading: pairing is a **two-step sequenced
  procedure** with named start/stop, driven by the audio sequencer —
  pairing work is scheduled like other sequenced audio work, in
  order, not interleaved ad hoc. (Step contents not read; hedged to
  the registration pattern actually decoded.)

## 5. Open legs (named, not papered over)

1. ULLA wait-resp-timeout **consequence** (abort vs retry vs reset):
   call site identified (0x326ec), post-log flow desynced by the
   literal pool. Needs a function-boundary-aware disassembly pass
   (Ghidra raw Thumb import with pool marking) to close.
2. Buddy watchdog **period value** and expiry consequence: not
   determinable from strings/call sites alone.
3. Ghidra leg proper: raw Thumb import of rkof at base 0 with the
   pool-xref map from this shard as seeds — would upgrade §1b/§2
   from string+spot-disasm to full decompilation. Not run (see Load
   model).
4. Whether disconnect reasons persist anywhere (NVM/log storage):
   strings say log-only; not proven negative.

Artefacts: `work/rkof-pro3.strings.txt`, `work/rkof-pro2.strings.txt`,
`work/xref32.py`, `work/xref_scan.py`, `work/tdis.py` in this shard's
scratch dir.
