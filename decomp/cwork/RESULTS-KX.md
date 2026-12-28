# RESULTS-KX — Fast Pair Phase 2: integration surfaces

Task KX, per `docs/fast-pair-plan.md` (Route B, §8) and the P2
item list in RESULTS-JZ. P2 scope only: the integration work JZ
explicitly deferred. No package was built or published (P3 is a
separate, maintainer-flagged step); no census ledger file was
touched. E4 stays marked, not blocking.

**Verdict: P2 COMPLETE with two named open halves, both recorded
on evidence rather than forced** — the production formed-list
append (item 1) and the production state-home wiring (item 4),
plus item 5's two seams, which P2 sharpened to exact blockers.
Every other item is closed with a gate. New gates:
`scripts/fastpair/gate1b_adv_precondition.py`,
`gate2b_gatts_walker.py`, `gate3_models.py`, `gate4_nvdm.py`,
`gate5_handle_census.py`. The P1 battery grew 51 → 59 cases and
passes 59/59; all P1 gates re-run green; flag-OFF confinement
reproduces the standing segment hash byte-for-byte; flag-ON
confinement PASS on all three models.

## Item 1 — formed-list walker: PROVEN in gate; production append is the named open half

Walker mechanics pinned from the converted handler
(`decomp/src/app/0820/bt_gatts_service_get_attribute_value__082065c0.c`)
and disassembly:

- Messages: 0x24000001 allocates the 0x80 B walker cache cell P
  (stored at 0x142325C8 on S865); 0x24000002 frees it; 0x1000000A
  registers; 0x1000000D unregisters.
- On REGISTER, after the slot copy, if P is non-null the handler
  allocates a 1500 B buffer, fetches the formed-list base from
  the stock getter (fn_0826291c, which returns the constant
  0x14208218 on S865), walks the whole list accumulating the
  serialized length, calls the record function at 0x08282FD8
  with (stack struct, total length, buffer, out-16), and copies
  the resulting 16-byte record to P + slot_index × 16.
- The formed list is a 0-terminated array of node pointers.
  Node: +0 u16 start handle, +2 u16 end handle, +4 u32 count,
  +8 u32 pointer to an array of attribute-record pointers
  indexed by (handle − start). Record: +0 u32 type-descriptor
  pointer (thumb-bit form, as stock records store it), +5 u8
  value length (declaration types), +8 value bytes.
- The walker serializes a 4-byte header {handle u16 LE, UUID16
  from descriptor bytes [13..14]} plus a per-type value for the
  ten 16-bit declaration/descriptor types it matches by 16-byte
  memcmp against its ladder at 0x083100F4 (0x2800, 0x2801,
  0x2802, 0x2803, 0x2900–0x2905): service declarations copy 2 or
  16 B, includes 6 B, characteristic declarations 5 or 19 B,
  0x2900 descriptors 2 B, the rest header-only. **A record whose
  descriptor matches none of the ten is skipped** — every stock
  value attribute is skipped this way, and so is every FP value
  attribute.

Module work: `fp_gatt_form_node(storage, len)` in fastpair.c
builds the module's node in caller storage (300 B): header, the
9-pointer array, and nine 28-byte records in fp_attrs order.
Declaration records carry the stock 0x2800/0x2803 descriptor
addresses (per model, in airoha_targets.h); characteristic
declarations carry the 19-byte form {properties, value handle,
128-bit UUID in ATT wire order}; value records carry
module-built descriptors in the stock 16-byte layout encoding
the 128-bit suffix, which the walker skips.

Gate 2b (14/14): the walker cell is populated the production way
(message 0x24000001), a fabricated formed list at 0x14208218
holds a stock-shaped DIS-like node plus the module-built FP
node, and the module's real `fp_gatt_enroll` drives the REAL
handler (the record function 0x08282FD8 runs real; the callee
wrappers are stubbed with real semantics, not gate 2's log-only
stubs). Stock node alone: total 15, serialized buffer byte-exact.
Stock + FP node: total 113 (15 + 98; FP = service declaration 6
+ four characteristic declarations × 23, values skipped), buffer
byte-exact, and the 16-byte record lands at P + slot × 16 in
both enrollments.

**Open half, precisely:** no runtime append API or formed-list
builder exists in the image — the base address is referenced
only by the getter's literal, and the list is formed from the
static service definitions at stack init. The gate proves the
module's node serializes correctly through the real walker once
it is in the list; appending it to the device's own list in
production needs the list's array capacity and init ownership,
which held evidence does not establish. That is the remaining
production wiring for enrollment, and it is recorded here
rather than papered over.

## Item 2 — handle-map census: block 0x00C0–0x00C8 CONFIRMED

Gate 5 (10/10) re-derives the census from the three stock images
on every run: a full-image scan for 16-byte value records
{properties, handle, uuid, zero pad, type-descriptor pointer
into the model's descriptor family, trailing word}, the family
anchored on each model's 0x2803 descriptor (865 0x0832C191, 705
0x0832408D, 605 0x08327FA9). The attested map is **identical on
all three models**: GAP values 0x2A01@0x05, 0x2AA6@0x09,
0x2A05@0x13; GATT values 0x2B29@0x17, 0x2B3A@0x19, 0x2B2A@0x1B;
BAS 0x2A19@0x33; DIS values 0x2A24@0x64, 0x2A25@0x66,
0x2A26@0x68, 0x2A27@0x6A, 0x2A28@0x6C, 0x2A29@0x6E,
0x2A2A@0x70, 0x2A50@0x72. With the declaration records the
service spans are GAP ≈0x01–0x13, GATT ≈0x14–0x1C, BAS
0x31–0x34, DIS 0x61–0x72. **Nothing is attested at or above
0x73 in any static definition on any model**, and the image has
no runtime handle allocator (services register with
pre-assigned handles, RESULTS-JL E2). The RACE-over-GATT region
is channel descriptors, not ATT handles; JL's exclusion stands.

Verdict: **0x00C0–0x00C8 is confirmed collision-free** against
every statically-defined allocation, 0x4D handles above the
highest attested (0x72). Caveat, the same class as the FC22
collision check and recorded with the block in fastpair.h:
runtime-formed services cannot be excluded from held evidence
alone. The header's "provisional" flag is removed.

## Item 3 — S705/S605 crypto vector proof: DONE, all three models vector-verified

Gate 3 (models) passes 32/32 (16 per model), running the gate-3
batteries against the located S705/S605 entries on their own
images:

- SHA-256: real Update/Final vs hashlib (lengths 0, 3, 56, 119,
  1024 in 7-byte chunks). The core's wipe-handler cell (705
  0x14207650, 605 0x14207654) is seeded with a harness
  fake-memset, gate 3's FAKE_RNG pattern, since those models'
  stock memset entries were not separately located.
- uECC P-256: the curve descriptor is discovered in-image from
  the standard prime (705 0x0830787C, 605 0x0830B688) and the
  located getter returns exactly it; descriptor constants match
  the standard curve; shared_secret matches the pure-Python
  reference (d=2/peer=G, d=fixed/peer=7G) and reproduces the
  kernel SMP debug-pair vector; make_key with a harness RNG
  installed through the located set_rng entry (make_key − 0x1C,
  disassembly-verified on all three models) yields pub ==
  priv·G.
- AES-128: verified to the hardware-engine boundary as on 865 —
  mode-wrapper halfwords (0x2301/0x2300) and descriptor
  consumption into the driver context, whose ROM-RAM window is
  per-model (705 base 0x042487B8, 605 base 0x042487F8; input at
  the base, key at +0x20), located from each AES core's literal
  pool.

The SMP convenience wrappers remain 865-only knowledge and are
not exercised on 705/605. Located for items 3 and 6 and recorded
here: the per-model GAP contexts (865 0x14241518, 705
0x14241034, 605 0x14241014 — in airoha_targets.h, used by
fp_adv_acquire) and the GATTS slot table / walker cell pairs
(865 0x14232566 / 0x142325C8; 705 0x142328F6 / 0x14232958; 605
0x1423287A / 0x142328DC — the cell sits at table + 0x62 on all
three models).

## Item 4 — AFP1 record decisions

**Size check: the 290 B single record stands; the split-record
fallback is NOT implemented, because the check passes.** Gate 4
(10/10) parses each stock NVDM with the tree's own parser
(nvdm_assemble.py, the package audit's code; every record
checksum verified on the way): 320 records (865), 320 (705),
357 (605); the largest stock payload on every model is 960 B.
Structurally, records live inside 4 KiB sectors (12 B sector
header + 20 B record header + names + payload + 2 B checksum,
payload size a u16), so the ceiling for the AB15/FC22 name pair
is 4,052 B of payload — 290 B fits with wide margin, and FC22 is
absent from every stock record set. The 290 is now also pinned
by a `_Static_assert` in fastpair.h.

**Production state home: a defect found, a decision recorded,
the wiring blocked on one named proof.** The P1 link places the
module's .bss inside the flash slot (build_segment.py). That is
not a viable production home: the slot is flash (XIP), so .bss
at a flash VMA is not writable RAM on hardware; it works in the
harness only because the harness maps the slot writable. The
decided production home is the MagicPairing pattern: a
fw_malloc block allocated by fp_init, re-discovered through a
stock node the module controls (MP keeps zero static .bss and
rediscovers its state via its L2CAP CID node). The FP
rediscovery anchor would be the module's adv-set context
(handle 1), but its write footprint is not statically
boundable: adv_set_config is a per-selector dispatcher that
posts config messages (via the helper at 0x08273BCC) to the GAP
task, and the set context's fields are written by the GAP task's
message handlers — so no offset in the 624 B context is proven
quiet from held evidence. Landing the home on an unproven
offset would repeat the .bss mistake in subtler form. The
blocker, the decision, and the warning that **P3 must not ship
a package until the home lands** are recorded at the link site
in build_segment.py. (Gate 2b's forming storage has the same
home question when it moves to production.)

## Item 5 — passkey seam and pairing predicate: both sharpened to exact blockers; seam fail-closed proven

**Passkey.** The BR/EDR GAP auth surface was mapped in full.
`bt_gap_send_auth_operation` (S865 0x08277E0C) reads an operation
pair from the GAP context (+0x18C/+0x190); if either is null it
only logs, else it dispatches through 0x0826C668 with the op id
at [pair+1], rolls back via 0x082824B0 on failure, and clears
the pending cell. The auth-param handler cluster
(0x082787F8–0x0827898C) touches only bytes and flags — event
+0x19, +0x22, ctx +0x199 (bit 7), ctx +0x19B (compared against
3 and 0) — and two timer-shaped calls. **No passkey-shaped field
exists anywhere in the GAP auth surface**: no 3-byte passkey,
no 0..999999 range-checked value, no numeric-comparison value.
Conclusion: `fp_set_local_passkey`'s production feed **cannot
be wired at GAP level**; the exact remaining gap is the
controller/LM layer below the 0x0826C668 dispatcher, settleable
only by E4's settling observation (a real-pair HCI capture —
HCI_EV_USER_PASSKEY_REQUEST 0x34 / _NOTIFY 0x3b presence or
absence) or an LM-level RE effort outside P2's scope. The
module's gate semantics are unchanged by fiat and are
fail-closed: the battery's new P2 cases prove that with the
seam unfed, a Case 1 session's provider block carries 0 and
`fp_passkey_verified()` is 0.

**Pairing-mode predicate.** No gate-grade stock source exists
in the image. There are no pairing strings; the GAP auth
surface carries no pairing-mode boolean; the popup machinery's
conditional mode (NVKEY 0xFB03 value 2 = conditional) resolves
through the popup trigger chain — the 0xFC04 Apple-mode gate
getter (0x08263B0C), the FB03 mode getter, and prompt logic —
not through a reusable boolean the module can call; the sink /
case state that would answer it is not statically pinned (the
case-analysis platform truth is that "pairing mode" on this
hardware is the wake-from-case connectable state, with no lid
gate in bud firmware). The seam (`fp_set_pairing_mode`) stays
the production interface, defaults OFF at fp_init, and is
documented as such in fastpair.h; wiring it needs the same
class of observation as E4 or a sink-level RE effort. Inventing
a source was not an option.

## Item 6 — allocator precondition in the module's adv-set usage: DONE

`fp_adv_acquire()` (fastpair.c) is the module's adv-set usage:
it checks the GAP pending-request cell (ctx + 0x124, per-model
context base in airoha_targets.h) BEFORE calling the stock
allocator; on a busy cell it returns FP_ADV_BUSY (1) **without
entering the allocator**; otherwise it returns the allocator's
own result for handle FP_ADV_HANDLE (1) with the module's
recorded argument blocks. Gate 1b (9/9) drives the compiled
module against the REAL stock allocator with an allocator-entry
code hook: pending clear → acquire succeeds, exactly one entry,
handle-1 context linked, bitmap bit 1; pending set → FP_ADV_BUSY,
entry count unchanged, bitmap and set list untouched; pending
cleared → acquire succeeds again (get-or-create, still one
context). A per-set release is not wired: no verified per-set
free entry is located (the located clear path tears down ALL
sets, stock's included), and none of the six items requires it;
it is recorded here so P3 does not assume it exists.

## Battery and confinement

- Battery (unicorn_harness.py): **59/59** — the 51 P1 cases plus
  8 P2 cases (3 passkey fail-closed, 5 formed-node). P1 gates
  re-run after all module changes: gate 1 24/24, gate 2 6/6,
  gate 3 30/30. New KX gates: gate 1b 9/9, gate 2b 14/14,
  gate 3 (models) 32/32, gate 4 10/10, gate 5 10/10.
- Flag OFF (865): built sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  — the standing segment hash, byte-for-byte, with all KX
  changes in place.
- Flag ON: confinement PASS on all three models, every diff
  byte inside the declared Fast Pair set, identity_mode "none"
  on all three; module content 3,736 B in the 12,616 B slot
  (P1: 3,216 B; the growth is fp_gatt_form_node, fp_adv_acquire
  and their tables):

| model | built sha256 | diff bytes (all inside) | module content |
|---|---|---|---|
| 865 | 4dea87188da368f0fcdbb060a8bb71475608495192697e58a9e838cc65bc7a02 | 20,412 | 3,736 B |
| 705 | 617472652d4a60ba39e8070cf2851929a11327f95b05c5fd2fb29d7470117a56 | 20,407 | 3,736 B |
| 605 | efba02d7f8398b9e6721070b35a1c805f1c923cad0987d738ba83e07d3ec7984 | 19,393 | 3,736 B |

## §gates

- (a) Every gate and battery figure above is from the scripts'
  own completion summaries in this run: gate 1 24/24, gate 1b
  9/9, gate 2 6/6, gate 2b 14/14, gate 3 30/30, gate 3 (models)
  32/32, gate 4 10/10, gate 5 10/10, battery 59/59.
- (b) Census and NVDM figures are re-derived from the raw
  images by the gates themselves on every run (gate 5's
  attested map is asserted exactly, gate 4's record counts and
  payload maxima come out of the tree's own NVDM parser), not
  transcribed.
- (c) The module sources compile clean as a set for all three
  targets: the flag-ON segment builds compile and link the
  module per model (gcc15, -Wall), and the harness builds the
  865 target with -Wall -Wextra.
- (d) Name scrub over every KX file (module, headers, targets,
  build tooling, harness and gates, this report): 0 hits.
- (e) Confinement: flag OFF reproduces the standing hash
  byte-for-byte; flag ON passes on all three models with the
  diff confined to the declared set. No package built,
  published or flashed; no census ledger file touched.
