# RESULTS-JL — Fast Pair Phase 0 (evidence phase)

Task JL, 2026-12-28. Scope: answer the Fast Pair plan's evidence
items E1–E6 plus the NVDM collision check, from held evidence
only (decompiled tree, census/ledger, the stock raw images, the
emulator docs). **No module code was written in this phase, no
firmware source changed, no package was built, nothing was
flashed.** The only repo changes are `docs/fast-pair-plan.md`
(E-items marked, §6 Phase 0 closed, §7 risks updated) and this
file. The maintainer's model-ID decision (Route B, debug model
IDs only) was recorded in the plan §8 as its own commit
(`ce1e57f8`) before the evidence work.

All S865 addresses are CM4 flash VMAs in the stock
`V310.1.865.10` image (raw mapping: VMA = raw + `0x08122000`,
`decomp/tools/pipeline.py` `FLASH_OF_RAW0`). Probe scripts:
`~/workspace/airreps/work/jl-probe.py`, `jl-probe2.py`,
`jl-caves.py` (scratch, outside the repo).

## Verdict summary

| Item | State | One-line result |
|---|---|---|
| E1 advertising | RESOLVED (sub-risk carried) | Second concurrent adv set exists (`bt_gap_le_allocate_adv_set`); capacity proof is a P1 gate |
| E2 GATT registration | RESOLVED (sub-risk carried) | Dynamic register/unregister exists in the GATTS manager; plan-stopper does not trigger |
| E3 DIS 0x2A26 | RESOLVED | Stock DIS exposes 0x2A26 (full 9-characteristic set decoded) |
| E4 SSP passkey path | OPEN (named unknown) | No passkey surface in static evidence; settling observation named (§E4) |
| E5a SHA-256 | RESOLVED | Complete stock SHA-256, called from outside its cluster; module carries none |
| E5b P-256/ECDH | RESOLVED | Complete stock uECC P-256; module carries none — biggest size variable lands favourable |
| E6 placement + size | RESOLVED (survey) | Second carve from the ATCI field; revised budget ≈ 10 KB (was 12–20 KB) |
| NVDM key | RESOLVED | AFP1 record takes 0xFC22; collision-free on all held evidence |

**P1 go/no-go: GO** — assessed gate by gate in §9 below.

## E1 — advertising concurrency: RESOLVED, design = second set

CM4 adv-buffer writers identified: the converted cluster
`fn_0825f67c` / `fn_0825f724` / `fn_0825f750` works on
`BLE_ADV_PAYLOAD_BUF_ADDR` (S865 `0x14208183`).
`fn_0825f750` writes the same three status bytes at `+16..+18`
into three buffers — `0x14208183`, `0x142081A2` (`+0x1F`),
`0x142081B7` (`+0x34`) — consistent with adv-data /
scan-response / staging copies. `fn_0825f67c` builds a record
from the buffer plus a 16-byte template at `0x08317FCA`. The
`mp_ble_adv_encrypt` branch-hook site (S865 `0x0825F74C`,
`decomp/src/magicpairing/targets.json`) is at the tail of
`fn_0825f724`, the cadence function.

A real multi-set facility exists in the GAP layer. Name strings
at `0x0832C477`–`0x0832C5A9`: `bt_gap_le_set_advertising_single`
/ `_proc` (the legacy single-set path the Apple payload uses),
`bt_gap_le_allocate_adv_set`, `bt_gap_le_free_adv_set`,
`bt_gap_le_clear_adv_set`,
`bt_gap_le_config_extended_advertising_internal` / `_proc`,
`bt_gap_le_extended_advtersing_event_proc`. The allocator is
stock record `fn_08274788` (598 B, asm stay; its name-string
literal sits in its pool at `0x08274A08`): disassembly shows it
works on the GAP context (list head `+0x124`, `+0x136` u16,
`+0x138`, handle bitmap `+0x13C`, bit index = handle>>3 /
handle&7), validates the requested interval against
`[ctx+0x136]`, and allocates a 624-byte (0x270) per-set context
from a heap pool (alloc call, size 624, class 17). It is
callable from app-layer code: converted `fn_08274A30` (392 B)
calls `ext_08274788` with a config struct whose mode byte is
swept 0..5. Converted neighbour `gap_le_adv_schedule__082743c4.c`
exists in the tree.

**Sub-risk carried into P1 as a gate:** the LC's true
concurrent-set capacity on this build is unmeasured (the bound
is the bitmap extent in the GAP context struct), and whether
the stock app ever exercises a second set is unproven. P1
proves a second set on the emulator before the design relies
on it. Fallbacks if capacity is 1: FP service data in the scan
response (the three-buffer finding gives it a concrete staging
buffer), then payload alternation.

## E2 — GATT registration: RESOLVED, dynamic route is real

Two-layer answer; both halves were established from the tree.

**(a) Service definitions are static flash tables.**
Per-service descriptor + characteristic records in rodata, with
attribute handles pre-assigned in the tables. The DIS table is
decoded in full under E3 below (tables at
`0x08310240`–`0x08310370`, S865). GAP service `0x1800`
(characteristics `2A00`/`2A01`/`2A02`/`2A03`/`2A04`) and the
GATT service (`2B29`/`2B2A`/`2B3A`) sit in the same region at
`0x08310190`; module name strings `BT_GAP_LE_SRV`, `BT_UTILS`,
`BLE_BAS` (Battery Service) at `0x083101E0`–`0x083101F7`.
Per-service descriptor records carry a callback function
pointer (e.g. `0x0820C2A1`, `0x0820C2ED`), a type-descriptor
pointer, and a RAM state pointer.

**(b) The GATTS manager is a runtime system, not a burned-in
table the ATT layer reads directly.** Cluster
`0x08206240`–`0x08206FC4`. The walker
`bt_gatts_service_get_attribute_value` @`0x082065C0` — name
proven from its own literal pool referencing the name string at
`0x0830FF4E`; the `[GATTS][SRV] attribute UUID128:` log string
at `0x0830FEA5` is referenced from its span (literal pool
`0x082068F0`) — is a message dispatch:

- msg `0x24000001` / `0x24000002`: allocate / release 0x80-byte
  cells from a pool (head pointer at RAM `0x142325C8`);
- msg `0x20130000`: table scan — the attribute-value walk over a
  runtime-built array of service nodes (node+0 = start handle
  u16, node+2 = count u16, node+8 = pointer to an array of
  attribute-record pointers; each record's type is matched
  against a 10-entry descriptor ladder at `0x083100F4` pointing
  to 16-byte descriptors at `0x0832C190 + 16k`, permuted order
  [201, 211, 1f1, 191, 1b1, 1d1, 1e1, 221, 1c1, 1a1]);
- msg `0x1000000A`: **register** — scan the RAM slot table at
  `0x14232566` (9 slots × 12 B) for a free slot whose handle
  field is 0, copy the caller's descriptor in;
- msg `0x1000000D`: **unregister** — match handle, clear the
  12-byte slot.

Siblings `fn_08206240` (iterates the same slot table) and
`fn_08206420` are also converted records. The walker has no
direct callers in the census (message-dispatched), which is
consistent with the register path being message-driven too.

**What a new 0xFE2C service requires under this model:**
(i) a service definition table in the FP module's own source
form (stock-format descriptor + characteristic records);
(ii) its own block of attribute handles — stock handles are
pre-assigned (DIS occupies `0x62`–`0x72`), so the full stock
handle map must be censused in P1/P2 to allocate a
collision-free range; (iii) enrollment via the stack's own
register operation at module init; (iv) characteristic value
handling via the type-descriptor mechanism.

**Toggle truth:** because enrollment is a runtime operation
with a matching unregister, the plan §5.4 statement "service
not registered when disabled" can be literally true.
**Named sub-risk carried into P1:** whether any stock service
ever unregisters at runtime (vs init-only) is unproven, and
whether the FP module can post the GATTS register message from
its hook context is a Phase 1 integration proof, not a Phase 0
fact. The plan-stopper condition does not trigger — a workable
route exists, and no stock records need converting for a
static-table route because that route is not being taken.

Dead ends checked and excluded (so they are not re-walked):
the RACE-over-GATT UUID region `0x0830ED80`–`0x0830EE50` is
RACE/BLE channel descriptors (callback pointers from the same
`0x0832C1xx` family, channel IDs `0x1258`/`0x1353`/`0x1355`,
names `CHAR0/CHAR1AirohaBLE`, `PRIM-AirohaBLE`, plus an SDP
record at `0x0830EE58+`) — not the GATT attribute DB. The array
at `0x08338940` and the pointer array at
`0x083416F4`–`0x08341710` are other registries (CCNI/module
descriptors), not the GATT registry.

## E3 — DIS Firmware Revision: RESOLVED, 0x2A26 is exposed

The DIS definition tables sit at `0x08310240`–`0x08310370`
(S865), right after the type table at `0x083100F4`. Two parallel
static tables decoded: 16-byte characteristic descriptor
records {0x1000, uuid16, Bluetooth-base-UUID tail} for `2A26`,
`2A27`, `2A2A`, `2A29`, `2A24`, `2A50`, `2A25`, `2A28` and a
final differing record for `2A23` (type-descriptor pointer
`0x0832C191`); and a second table at ~`0x083102F0` of 16-byte
records {u8 props = 0x02 (read), u16 handle, u16 uuid, pad,
u32 type-desc ptr `0x0832C191`, u32 0x580} giving the DIS value
handles:

| UUID | Meaning | Value handle |
|---|---|---|
| 2A23 | System ID | 0x62 |
| 2A24 | Model Number | 0x64 |
| 2A25 | Serial Number | 0x66 |
| 2A26 | Firmware Revision | 0x68 |
| 2A27 | Hardware Revision | 0x6A |
| 2A28 | Software Revision | 0x6C |
| 2A29 | Manufacturer Name | 0x6E |
| 2A2A | IEEE cert data | 0x70 |
| 2A50 | PnP ID | 0x72 |

Full DIS set = 9 characteristics, even value handles
`0x62`–`0x72` (declarations at the odd handles). Our app code
reads only `0x2A24`/`0x2A50` (`src/lib/bluetrum.ts`) — an
app-side subset, not a firmware limit. Phase 2 does not need
to add `0x2A26`.

## E4 — SSP passkey event path: OPEN (named unknown)

The BR/EDR GAP auth surface in the image's name tables is
exactly four functions: `bt_gap_auth_param` (name string
`0x0832C70F`; literal-pool site `0x08278958`),
`bt_gap_cancel_auth` (`0x0832C721`),
`bt_gap_send_auth_operation` (`0x0832C734`; pool site
`0x08277E74`), `bt_gap_write_stored_link_key` (`0x0832C64A`).
There is **no "passkey" string anywhere in the entire raw
image** (whole-image ASCII census: zero hits), and no
user-confirm / IO-capability / simple-pairing event-name
strings either.

Conclusion: no passkey-specific named entry exists. If a
passkey value ever surfaces, it must ride inside the generic
`bt_gap_auth_param` event struct — and whether it does, and
whether this build enables SSP passkey entry at all vs
Just-Works-only (the buds have no display/keyboard; IO
capability is plausibly NoInputNoOutput), is **not determinable
from held static evidence**.

**Settling observation:** an HCI-level capture of a real
stock-bud↔phone pairing showing whether a passkey-carrying auth
event occurs — via the Bumble host route (the vehicle evaluated
in the 2026-12-28 Bumble research report) or the refined parity
harvest when the maintainer's pair arrives; alternatively,
driving the GAP auth path in the emulator if the connection
lifecycle becomes drivable (currently blocked behind the
accepted idle unknown, audit items DL/D3).

E4 is a **Phase 2 integration input, not a Phase 1 blocker**:
P1's battery exercises the passkey flow at module level against
the TS reference model. If the stack proves Just-Works-only,
the FP Passkey characteristic flow follows the spec's
conditions for that case; P2 decides with the capture in hand.

## E5a — SHA-256: RESOLVED, callable stock implementation exists

A complete software SHA-256 exists in stock app code. The
SHA-256 K table sits at VMA `0x08315838` (the
`0x428a2f98 71374491 b5c0fbcf e9b5dba5…` sequence; raw scan of
the app segment finds exactly one instance; the H0 initial-value
sequence is not stored as a contiguous table in the app region).
The K table's only referencer is a literal at `0x0823C560`, in
the literal pool of **`fn_0823be6c`** (1,780 B, spans
`0x0823BE6C`–`0x0823C560`) — the compression core. It is wrapped
by the two records immediately after it (`0x0823C564`,
`0x0823C5DE`, both asm stays), inside a self-contained crypto
cluster at `0x0823B1F4`–`0x0823C564`. The cluster is called from
outside itself (e.g. `0x081FD25E` → `0x0823BAB0`/`0x0823BD44`;
`0x082630AC` → `0x0823BA54`; further call sites at
`0x081EDBE2`/`0x081EDDA8`/`0x081EDEDA` into the cluster's small
helpers), so it is a used library, not dead code. The plan's
earlier candidate `0x0823B1F4` (the record containing the
`0xFE2CE6E0` constant) is a sibling in this cluster, not the
compression core.

**Size consequence:** the module carries no SHA-256; the plan's
~1 KB carry fallback is not needed. **P1 verification item:**
pin the exact one-shot / init-update-final entry and its
calling convention (the cluster is mostly C-semantic already)
and verify the ABI in the harness before the module relies on
it — the same pattern MagicPairing uses for its stock entries.

## E5b — P-256/ECDH: RESOLVED, stock uECC; module carries none

A complete P-256 implementation exists in stock: a micro-ecc
(uECC) build. The curve descriptor sits at `0x0830F6FC`:
four function pointers (`0x081FB48B`, `0x081FB63B`, `0x081FB5DD`,
`0x081FB6B1` — the uECC curve-ops slots) followed by the
secp256r1 parameters in LE limb order — p at `0x0830F6FC`,
n at `0x0830F71C`, Gx at `0x0830F73C`, Gy at `0x0830F75C`,
b at `0x0830F77C` (all four parameter values verified byte-exact
against the standard curve constants). The only reference to
the descriptor is a literal at `0x081FB8F0`, inside the
implementation itself. The core cluster is
`0x081FB0D4`–`0x081FBF30` (point arithmetic, scalar
multiplication and their helpers). SMP-facing glue records at
`0x081FD16C`, `0x081FD190`, `0x081FD21C`, `0x081FD240` call
deep into the core — the natural candidates for the make-key /
shared-secret public entries. Something in the app region
(`0x082B475C`, `0x082B4780`) also calls uECC primitives
directly.

**Size consequence (the plan's biggest variable):** the module
carries **no** P-256. The plan's +2,000–4,000 lines / +5–15 KB
worst case is avoided. **P1 verification item:** pin which glue
record is the shared-secret entry and its ABI (parameter order,
curve argument) and verify against uECC test vectors in the
harness before the module relies on it.

**Route N vs V consequence:** with both E5a and E5b landing on
stock entries, the google/nearby SDK's crypto advantage (its
mbedtls `gen_secret` route) is moot. Route N (native module,
SDK as behavioural reference) is settled, as the plan
recommended.

## E6 — second placement slot + measured size

### Cave survey (per model)

Method: (1) run scan of each stock image for runs ≥ 1 KB of a
single byte or of the `bx lr` stub pattern; (2) full decode of
the ATCI engineering-handler table (the MP cave's own class).

(1) **No padding-style cave exists.** Inside the placed app
segment, the largest runs on any model are ≤ ~1.6 KB of data
slack (S865: 1,256 B of 0xFF at `0x081C9B18`; three ~1 KB 0x00
runs in the `0x0830Bxxx` rodata region; 1,248 B at `0x08323494`;
1,582 B at `0x08328402`; 1,187 B at `0x083377E8`; 705/605 show
the same shape at shifted addresses). The long 0xFF runs near
the image tail (incl. a 45,040 B run) are outside the placed
app segment — other package regions, not code space. The stock
MP cave itself is live-code-shaped (256 distinct byte values),
so padding scans cannot find its siblings; the cave class is
ATCI handler space.

(2) **The ATCI engineering field is now fully mapped per
model** (16-byte entries {name ptr, handler ptr, …}):

| Model | Table | Entries | Handler field | Span |
|---|---|---|---|---|
| S865 | `0x0831187C` | 37 | `0x0822BC44`–`0x08235100` | ~37.6 KB |
| S705 | `0x08309A00` | 38 | `0x0822BC24`–`0x082350DC` | 38,072 B |
| S605 | `0x0830D808` | 38 | `0x0822C75C`–`0x08235D08` | 38,316 B |

(605's raw mapping differs: VMA = raw + `0x0810C000`; its
AT+EAUDIO handler entry `0x0822FBF9` is exactly its MP cave
base.) The MP cave took the AT+EAUDIO tail + AT+EVIB +
AT+ENVDM stretch — confirmed by the module linker script's own
comment (`decomp/src/magicpairing/airoha_865.ld`: "8,064 bytes
over stock code: tail of AT+EAUDIO (0x0822F0E0), AT+EVIB,
AT+ENVDM and helpers").

**Measured occupancy:** the MagicPairing module's shipped
objects total 5,288 B of text (`magicpairing.c.o` 3,686 +
`siv_crypto.c.o` 1,514 + `trampoline.S.o` 88) in the 8,064 B
cave → **2,776 B free tail on S865** — not enough alone for the
FP budget below.

**Placement conclusion:** the FP slot is a second carve from
the ATCI field (the only proven cave class), or a split across
the cave tail + a second carve. The exact stretch is a Phase 1
placement decision: adjacent handlers for features this product
does not expose are the conservative candidates, carved under
the same unreachability basis that justified the EAUDIO carve.
Per-model placement data lands in `fastpair/targets.json`
mirroring MagicPairing's, as the plan states.

### Revised size budget

Measured density from our own shipped module: MagicPairing is
1,314 lines of C (`magicpairing.c` 1,038 + `siv_crypto.c` 276)
compiling to 5,288 B of Thumb-2 text at -Os → **≈ 4.0 B/line**.
The FP module is the plan's 1,500–2,500 lines of protocol +
GATT + advertising C, with **no carried crypto** (E5a/E5b):

- low: 1,500 lines × 4.0 B/line ≈ 6.0 KB
- high: 2,500 lines × 4.0 B/line ≈ 10.1 KB

**Revised budget: reserve ≈ 10 KB** (replaces the plan's
12–20 KB working budget, which had priced in carried SHA-256
and P-256). The plan's SDK gLinux build measurement was **not
run**: building google/nearby is third-party code execution,
and the approvals the maintainer has given for executing other
repos' code (Bumble, sdd-egm) do not cover it. The density
figure makes it unnecessary for the budget decision; the
measurement remains available if he wants it run.

## NVDM — collision check for the AFP1 record: RESOLVED, 0xFC22

Checks run: (i) attributed-key header
`decomp/src/include/nvkey.h` — the FC group attributes only
`0xFC06` (FW version) and our `0xFC20`; (ii) the stock package
NVDM defaults region (unpacked `0x245000`–`0x265000`, 320
records) — the only FC item name present is `FC06` (scan
validated: it does find `FC06`); (iii) stock code immediates
for `0xFC22`–`0xFC2F` as u32 constants — zero in code; the
single `0xFC24` u32 occurrence is at unaligned `0x083979D7`
inside a high-entropy trailing data region, a coincidental byte
pattern, not a key reference; (iv) the real-bud evidence dumps
(area-1 dump + full 8 MB redacted dump) — the only FC2x item
name attested anywhere is `FC20` itself; (v)
`decomp/src/data/nvdm-defaults.json` — no FC2x keys.

**The FP record takes NVKEY `0xFC22`** (magic `AFP1`, layout
per plan §4.4). `0xFC21` remains the analysis-only MagicPairing
diag record, never in release builds. Residual caveat, the same
one the `0xFC20` precedent carried ("Verified unused NVKEY ID
in both 865 & 705", `airoha_targets.h`): a vendor key written
only at factory time and absent from defaults cannot be
excluded from held evidence alone.

## 9. P1 go/no-go assessment (against the plan §6 Phase 0 gate)

Gate text: *every E-item answered in writing or explicitly
carried as a named risk; if E2 has no workable answer, the plan
stops.*

- E2: workable answer exists (dynamic registration, §E2). The
  stop condition does not trigger. ✔
- E1, E3, E5a, E5b, E6, NVDM: answered in writing above and in
  plan §4, each with evidence pointers. ✔
- E4: explicitly carried as a named risk with its settling
  observation named (§E4); it gates a Phase 2 wiring decision,
  not Phase 1 module work. ✔ (per the gate's "named risk"
  clause)
- Model-ID route: decided by the maintainer — Route B (plan
  §8). ✔
- Route N vs V: settled for Route N (§E5b). ✔
- Runtime default (Q2) and packaging posture (Q3): stand as the
  plan's recommendations, not yet maintainer-decided; neither
  blocks Phase 1 (module core, emulator-first). Carried. ✔

**Verdict: GO for Phase 1**, with two sub-risks promoted to P1
gates (not assumptions): (1) prove a second concurrent adv set
on the emulator before the adv design relies on it (E1);
(2) prove the module can post the GATTS register/unregister
messages from its hook context (E2). Plus two P1 verification
items: the SHA-256 entry ABI (E5a) and the uECC shared-secret
entry ABI against test vectors (E5b). And one P1 placement
decision: the exact ATCI carve stretch for the ≈ 10 KB slot
(E6).

## Gates (§gates)

(a) Every address, size and count in this file was read from
raw tool output in this run (raw-image scans, census call
graph, disassembly of `fn_08274788`, object sizes from the
shipped build) — no figure is carried from a summary.
(b) Name-scrub: this file and the plan edits were grepped
against the pattern in `~/workspace/.scrub-name` (pattern never
printed); zero hits.
(c) No firmware source, ledger or census file was touched by
this task; the segment confinement build is unaffected
(docs-only change) and was not re-run for that reason.
(d) Third-party code execution: none. The google/nearby SDK
was not cloned or built (§E6 gives the reason and the
substitute measurement).
