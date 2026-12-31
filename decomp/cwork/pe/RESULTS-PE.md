# RESULTS-PE — RTKit reference study (Linux kernel implementations)

Task PE, branch `pe-rtkit`. Sources fetched in full 2026-12-31 into
`~/workspace/airreps/pe-scratch/src/`: mainline `drivers/soc/apple/rtkit.c`
(981 lines), `rtkit.h` (182), `rtkit-internal.h` (59),
`rtkit-crashlog.c` (344), `mailbox.h` (48); Asahi
`rust/kernel/soc/apple/rtkit.rs` (307). Worker shards:
`~/workspace/airreps/pe-scratch/worker-c.md`, `worker-rust.md`.

**Licence boundary.** Both references are GPL-2.0 Linux kernel code
(rtkit.rs: GPL-2.0-only OR MIT). Reference reading only: no code,
structure definitions, or text copied into the fork or any programme
artefact. Anything adopted is independently reimplemented from the
protocol facts, the same rule the programme applies to Apple and
ULTRA material. This note paraphrases facts and cites file:line;
only single field names / constants are quoted.

**Headline.** The useful yield is narrow and real: one strong decoding
aid family (crashlog/syslog/endpoint formats), two design patterns
worth stealing for our own Rust, and a long honest tail of
not-applicable. RTKit knowledge touches 8 of Task PA's 32 open legs;
the other 24 are bud-internal feature/DSP/sensor questions no IPC
reference can answer. Nobody is porting RTKit; the TigerBuilder
firmware does not run it and does not speak it.

## 1. Protocol reference note (facts, cited to the C implementation)

The Rust file contains no protocol (see §4); everything below is from
the C files.

**Mailbox framing.** One hardware message is 96 bits: a 64-bit word
`msg0` (protocol payload) plus a 32-bit word `msg1` carrying the
endpoint number (mailbox.h:14-17; send rtkit.c:606-612, receive
rtkit.c:576). Inside `msg0` the layout is per-endpoint-type; the one
common field is a message-type in bits 59-52, shared by management,
crashlog, syslog and ioreport (rtkit.c:28, :62, :365, :406). OSLog is
the exception: type in bits 63-56 (rtkit.c:70). Endpoints are 0-255
(rtkit-internal.h:23); system endpoints are 0-0xa, application
endpoints start at 0x20 (rtkit-internal.h:22). Queue/FIFO depth is
**not stated** in these files — the mailbox layer exposes only
send-empty / receive-not-empty interrupt lines and a `tx_empty`
completion (mailbox.h:26-32). Send is completion-on-FIFO-submit with
an `atomic` flag; the RTKit layer adds no blocking wait (rtkit.h:
165-177).

**Management endpoint 0** (rtkit.c:19, type field rtkit.c:28):

| Name | Id | Direction | Payload |
|---|---|---|---|
| HELLO | 1 | coprocessor → host | firmware protocol range: min bits 15-0, max bits 31-16 (rtkit.c:31, :118-124) |
| HELLO_REPLY | 2 | host → coprocessor | chosen version written into both min and max fields (rtkit.c:32, :144-146) |
| STARTEP | 5 | host → coprocessor | endpoint number bits 39-32, flag bit 1 (rtkit.c:33, :644-659) |
| SET_IOP_PWR_STATE | 6 | host → coprocessor | requested IOP power state bits 15-0 (rtkit.c:34, :790-811) |
| SET_IOP_PWR_STATE_ACK | 7 | coprocessor → host | new IOP state bits 15-0 (rtkit.c:35, :212-222) |
| EPMAP | 8 | coprocessor → host | 32-endpoint bitmap chunk: bitmap bits 31-0, chunk base bits 34-32, LAST bit 51 (rtkit.c:36, :155-160) |
| EPMAP_REPLY | 8 | host → coprocessor | same id; echoes chunk base, bit 51 if LAST else bit 0 = more coming (rtkit.c:37, :172-176) |
| SET_AP_PWR_STATE | 0xb | host → coprocessor | requested AP power state bits 15-0 (rtkit.c:38, :767-788) |
| SET_AP_PWR_STATE_ACK | 0xb | coprocessor → host | same id; new AP state bits 15-0 (rtkit.c:39, :224-234) |

No dedicated shutdown/restart/syslog/crashlog management messages
exist; shutdown is expressed through power states, syslog/crashlog
set up on their own endpoints. Unknown management types are logged
and dropped (rtkit.c:236-259).

**System endpoints** (rtkit.c:19-25): MGMT 0, CRASHLOG 1, SYSLOG 2,
DEBUG 3 (named only, no handler in these files), IOREPORT 4,
OSLOG 8, TRACEKIT 0xa (named only, no handler).

**Version negotiation.** Firmware speaks first (HELLO with its
min/max); host supports versions 11-12 (rtkit.c:75-76); chosen =
min(host max, firmware max), echoed in HELLO_REPLY with both fields
set to it (rtkit.c:124, :141-146). Out-of-range aborts boot with
`-EINVAL`, and the abort still completes the boot waiter so nothing
hangs (rtkit.c:128-152). After negotiation the version is never
tested again: v11 and v12 take identical code paths in these files.

**Power states** (rtkit.c:10-15), carried in bits 15-0: OFF 0x00,
SLEEP 0x01, QUIESCED 0x10, ON 0x20, IDLE 0x201, INIT 0x220. IOP and
AP states are tracked independently (rtkit-internal.h:38-39);
"running" requires both low bytes == ON and no crash flag
(rtkit.c:85-95). Only the host requests; the coprocessor ACKs with
its new state; after each ACK the host verifies acked == requested,
else `-EINVAL` (rtkit.c:781-788, :804-811). Sequences: shutdown =
AP→QUIESCED, IOP→SLEEP, reinit (OFF here would make the coprocessor
un-wakeable, per source comment, rtkit.c:838-853); poweroff =
AP→OFF, IOP→OFF, reinit; idle = AP→IDLE, IOP→IDLE, no reinit;
quiesce = both→QUIESCED, reinit; wake refuses if already running,
sends IOP→INIT, then runs the normal boot path (rtkit.c:856-937).
**Boot handshake, ordered:** host inits (management endpoint only)
and starts the mailbox → coprocessor HELLO → host validates and
sends HELLO_REPLY → coprocessor sends EPMAP chunks, host replies per
chunk → on LAST, host STARTEPs every discovered system endpoint
except management (a source comment states RTKit refuses to boot
without this, rtkit.c:183-206) → host completes the endpoint-map
waiter → `apple_rtkit_boot` waits for the IOP power-state ACK →
host sends SET_AP_PWR_STATE=ON and waits for its ACK
(rtkit.c:662-834).

**Crashlog.** Endpoint 1; the only type is CRASH = 1 (rtkit.c:56).
Transfer is one shared-memory buffer, not message chunks; the same
CRASH message is a buffer request when no buffer exists yet (size
bits 51-44 <<12, IOVA bits 43-0; host allocates and replies in the
same fields, rtkit.c:58-60, :261-322) and a real crash when the
buffer exists: host shadow-copies the buffer (so the coprocessor
cannot mutate it mid-dump), parses the copy, sets the crashed flag,
and passes the raw bytes to the client's `crashed` callback
(rtkit.c:380-401). After a crash all sends fail `-EINVAL`
(rtkit.c:615-620). Container format (rtkit-crashlog.c): header
record + sections + a second header-FourCC record as footer;
top header is 0x20 bytes — FourCC (must be `CLHE`), version, total
size, flags, 16 unknown bytes (rtkit-crashlog.c:11, :44-51,
:286-297). Each section has a 16-byte header: FourCC at offset 0,
size at offset 12, payload at offset 16; the walker advances by
section size (rtkit-crashlog.c:300-343). Section types: `CLHE`,
`Cstr` (4-byte message id + newline-separated strings), `Cver`
(version string at payload+16), `Cmbx` (mailbox history: type word
at payload+16, index at +24, entries at +28, each 0x18 bytes =
`msg0`, `msg1`, 32-bit timestamp, 4 unknown; count =
(size − 28) / 0x18), `Ctim` (8-byte little-endian crash time),
`CrgA` (AArch32 dump, 0x160 bytes), `Crg8` (AArch64 dump, 0x350
bytes) (rtkit-crashlog.c:11-17, :53-91, :95-158). Register sections
smaller than their fixed size are rejected, not read
(rtkit-crashlog.c:172-176, :224-228). The host only prints the
parsed log to the kernel log; raw bytes go solely to the callback.

**Syslog.** Endpoint 2; types: 1 = buffer request (shared path with
crashlog), 8 = INIT, 5 = LOG (rtkit.c:58, :64-68). INIT carries the
ring geometry: entry count bits 7-0, per-message size bits 31-24
(rtkit.c:66-68). LOG carries only the ring index in its low byte;
the entry lives in the shared ring: entry size = 0x20 + message
size, bytes 0-7 skipped, a 24-byte context string, then the text
(rtkit.c:442-478). Every LOG is ACKed by echoing the identical
message back — including every guard-failure path (missing buffer,
index out of range), which warns, skips, and still ACKs
(rtkit.c:448-492).

**Endpoint lifecycle.** Registration is discovery-driven: only
management exists at init; every other endpoint becomes known when
an EPMAP chunk sets its bit (rtkit.c:164-170, :662-700).
`apple_rtkit_start_ep` fails `-EINVAL` for an undiscovered endpoint
and, for application endpoints (≥ 0x20), unless RTKit is running; it
sends STARTEP (endpoint bits 39-32 + bit-1 flag) and must be called
after boot, before any traffic on that endpoint (rtkit.c:644-659;
rtkit.h:155-158). There is **no stop-endpoint message**; teardown
is whole-device reinit, which clears the bitmap back to
management-only (rtkit.c:735-764). Routing: a message to an
undiscovered endpoint is warned about but still routed
(rtkit.c:585-588); application endpoints get an atomic-context early
callback first, otherwise the message is queued on a dedicated
ordered workqueue (rtkit.c:530-604).

**Robustness facts.** Every completion wait shares one helper:
1000 ms timeout, `-ETIME`, interruption propagates (rtkit.c:
721-733). Zero retries anywhere: a timed-out or mismatched request
returns its error immediately. IOReport quirk: unknown types 0x8
and 0xc must be echoed back as ACKs or the coprocessor hangs, per
source comment (rtkit.c:413-419). Receive-path work-item allocation
is atomic; on failure the message is silently dropped
(rtkit.c:595-598). All internal handlers warn-and-drop unknown
message types rather than erroring the device.

## 2. Tests against the carved Pro 3 segments (A-item checks)

Run against `~/workspace/airreps/apple-firmware/carved_Pro3_9B47/`
(18 FTAB segments), 2026-12-31:

- **MATCH — RTKit core identity in `12_CTAB.bin`** (the rkos core
  image): strings `RTKit_release-3514.0.15`,
  `RTKitOSPlatform-3431.46.4~000031`, `afkem_rtkit.c`,
  `RTK_endpoint_init`. The bud-side RTKit build is identified; this
  is a *build* string, not a protocol version — the HELLO protocol
  version the buds speak is **not** determinable from strings.
- **MATCH — named endpoints in `12_CTAB.bin`**: `crashlog-ep`,
  `maag-ep`, `io-ep2`, `mment-ep` (strings-window truncations of
  longer names), `AFKBuiltinAPMailboxEndpointFW.cpp`, and a bare
  `syslog` string. The bud side names a dedicated crashlog endpoint
  and a management endpoint, consistent with the Linux-side system
  endpoint model. The numeric ids (0/1/2…) are host-side facts and
  are **not** confirmed bud-side by this test.
- **MATCH — crashlog vocabulary in `15_ROSE.bin`**: `Crashlog for
  %s`, `Non-fatal crashlog`, `RTKit Task List:`, `crashlog`,
  `forwarded-crashlog` — the bud firmware produces and forwards
  crashlogs in RTKit's terms.
- **NO-MATCH — crashlog section FourCCs**: none of `CLHE`, `Cstr`,
  `Cver`, `Cmbx`, `Ctim`, `CrgA`, `Crg8` appears anywhere in the 18
  carved segments (byte search, all offsets). The Linux parser's
  container format is therefore **not evidenced in the FTAB payloads
  held** — the producer may construct the FourCCs arithmetically,
  store them outside these payloads, or the bud crashlog container
  may differ. The format in §1 stands as the reference for any
  crashlog artefact ever captured; it is not confirmed as the buds'
  on-disk format.

## 3. Classified candidates

### A — decoding aids for the Apple bud firmware we hold

| # | Item | Bears on (concrete) | Bound |
|---|---|---|---|
| A1 | Crashlog container format + `Cmbx` mailbox-history layout (§1) | Reading any bud crashlog artefact the programme obtains; recognising the producer path PA met as `crashlog-ep` / `forwarded-crashlog` strings. PA link: SPEC-connection-pairing §5.4 (whether disconnect reasons persist — the crashlog/syslog path is where such records would travel) | FourCC test NO-MATCH (§2): format unconfirmed for the buds' payloads; reference value only until a real crashlog artefact exists |
| A2 | Endpoint model: system endpoint set, EPMAP discovery, STARTEP start-before-traffic (§1) | PA's framework-resolved call sites with no xref proof (SPEC-volume §2, SPEC-events §5: `k*` property consumers "framework-resolved") — the resolution layer is endpoint/framework dispatch, and CTAB's endpoint names (`crashlog-ep`, `maag-ep`, `io-ep2`) confirm the bud side organises work this way | Numeric endpoint ids are host-side; bud-side test matched names, not numbers |
| A3 | Power-state vocabulary + dual-state (IOP/AP) ack-verified handshake (§1) | SPEC-power §5 open items (APMU internal states, "Polling" posture, sleep/tick values) and §OL-2 watchdog items, as the reference vocabulary of the rkos core the buds demonstrably run (CTAB build strings, §2) | Does **not** decode APMU (a different core with an unidentified format, SPEC-power §1) and does **not** give the buddy watchdog period or expiry consequence — the 1000 ms in the reference is a host-side wait, not a bud watchdog |
| A4 | Syslog ring format: INIT geometry, index-only LOG, echo-ACK, entry layout (§1) | SPEC-connection-pairing §5.4 disconnect-reason persistence — if a bud syslog artefact is ever captured, its ring is now readable | Untested: no bud syslog artefact is held; format is host-side evidence only |

### B — design inspiration, independently reimplementable in our Airoha source

| # | Item | Programme artefact it would change, and how |
|---|---|---|
| B1 | Persistent structured crash/teardown record: self-describing FourCC-sectioned container, mailbox-history ring inside it, shadow-copy before parsing, crash state gates all further sends (§1) | PB's `teardown_log.rs` (PA-2) currently emits reason codes through the stock syslog — log-only, gone when the log is. A future tranche can add a persistent, sectioned last-teardown record (reason + recent-message history) beside it, in our own format designed from these facts. Directly serves the OV trial's on-device diagnosis |
| B2 | Ack-verified state adoption: request → ack → verify the acknowledged state equals the requested one before acting; bounded timeout; zero retries; error surfaces immediately (§1) | The handover/role-state code around the NR fix and any future Rust power/role code. PA already found Apple's ULLA design validates NR's predicate; RTKit supplies the stricter general form — never adopt a state you have not seen acknowledged — as the pattern for the next hardening pass |
| B3 | Producer-never-stalls log acknowledgement: every LOG echoed back even when the entry fails validation, so the producer never blocks on the consumer (§1) | Any future firmware→host log channel in our Rust modules (the host path of `teardown_log.rs` first): validate-then-ACK-regardless, warn on the consumer side, never stall the bud-side producer |
| B4 | Endpoint lifecycle discipline: discover → start → only then traffic; warn-and-route for undiscovered endpoints; no per-endpoint stop, teardown is whole-unit (§1) | Registration hygiene in the converted S865 DSP-IPC / CCNI handler tables: handlers registered and started before traffic, unknown-endpoint messages warned and routed rather than dropped silently. Low value, hygiene only |
| B5 | Rust API patterns from rtkit.rs: generic `extern "C"` trampolines delegating to a trait, default-method optional callbacks returning a defined error, compile-time capability advertisement (a callback exists in the table only if implemented), ScopeGuard/Drop acquire-release pairing, one narrow unsafe boundary with documented invariants (rtkit.rs:55-112, :125-221, :224-307) | PA-15's wake registry in `teardown_log.rs`, which today has no registrants: the trait + default-method + conditional-advertisement shape is the concrete form its registrant API should take, and the standing shape for future Rust module APIs generally. Patterns only — see C5 |

### C — not applicable

| # | Item | Why, one line |
|---|---|---|
| C1 | Version negotiation mechanics (HELLO min/max, min() rule) | No PA leg is blocked on it, and the TB firmware has no RTKit peer to negotiate with |
| C2 | Mailbox hardware layer (ASC MMIO `cpu_run` register, FIFO interrupt lines) | AP-SoC-specific hardware; no analogue on AB1571AM |
| C3 | IOREPORT / OSLog / DEBUG / TRACEKIT endpoints | Telemetry channels to an Apple AP host the TB buds do not have; DEBUG/TRACEKIT formats are absent from the sources anyway |
| C4 | Shared-memory IOVA buffer negotiation (crashlog/syslog buffer setup) | An AP↔coprocessor DMA model; no analogue in the TB buds' internal architecture |
| C5 | `rtkit.rs` as a protocol or code reference | It contains no protocol — a 307-line FFI wrapper over the C implementation (see §4); only its API patterns transfer (B5), and its kernel-Rust dependencies (bindgen `bindings`, `KBox`, `ForeignOwnable`, device model) are not core-only firmware Rust |
| C6 | Linux host plumbing (ordered-workqueue demux, completions, devm lifecycle) | Host-OS concurrency machinery; no firmware analogue |
| C7 | The other 24 of PA's 32 open legs (ANC/DSP tuning data, conversation-awareness thresholds, sbd1 Kessel ISA, BTS transition arcs, sensor classification, Find My key-roll, and the rest) | Bud-internal feature/DSP/sensor layer; AP↔coprocessor IPC knowledge does not bear on them (per the PA open-leg map, worker-rust.md part 2) |

## 4. Rust vs C as a reference — one paragraph

For our purposes the C implementation is the reference and the Rust
file is a lesson in API shape only: `rtkit.rs` (307 lines) is not a
reimplementation but an abstraction layer whose every method
forwards to the C core (rtkit.rs:238-300), holding nothing but an
opaque `*mut apple_rtkit`, a context pointer and `PhantomData<T>`
(:118-123) — it contains no management messages, no version
negotiation, no power handshake, no framing, and it even hard-codes
away the C send API's completion and atomic parameters
(:281), so anyone reconstructing the protocol from the Rust file
alone would not learn that a handshake exists. What it expresses
better is everything about the *client boundary*: associated-type
traits instead of a `void *` cookie plus nullable function pointers,
capability advertised to C only when actually implemented
(:210-219), C error codes converted to a typed `Result` at the
boundary, and ownership invariants — ScopeGuard rollback on init
failure (:231-255), buffer lifetime owned and released in exactly
the matching destroy callback (:186-204), `Drop` pairing teardown
with context reclamation (:297-307) — that in C are convention and
in Rust are structure; one honest bound is that there is **no
type-state**: `wake`, `boot`, `start_endpoint` and `send_message`
all sit on the one type (:261-288), so the boot-before-traffic
ordering is caller discipline, not a compile-time guarantee. Since
the programme now writes new custom code in Rust, the transferable
yield is those boundary patterns (taken up in B5), re-expressed in
core-only no-alloc idiom — the file itself is Linux kernel Rust and
none of it is drop-in firmware code.

## 5. Bounds of this study

- All protocol facts are host-side (what the AP's driver expects).
  Bud-side confirmation is limited to the §2 string/byte tests.
- Mailbox FIFO depth and send blocking live in the mailbox
  controller implementation, which the two given files do not
  include; named as a gap, not filled.
- Nothing here changes any standing, package, or branch. B items
  are proposals for future tranches, each still subject to the
  programme's gates and flag lists.

Token-savers: rtk 13 calls, ctx 0 calls (coordinator 5 + workers 8; bulk sources were read in full directly because they are the verdict-deciding evidence; one plain `grep` fallback inside Worker 1 after an rtk truncation, declared in its shard)
