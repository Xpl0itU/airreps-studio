# RESULTS-JZ — Fast Pair Phase 1: module core (emulator-first)

Task JZ, per `docs/fast-pair-plan.md` as amended by Task JL
(RESULTS-JL). Identity route B (debug model IDs only, the
maintainer's decision). P1 scope only: the module core. No census
ledger file was touched; no package was built or published (P3 is
a separate, maintainer-flagged step).

**Verdict: P1 COMPLETE.** All four JL gates pass in the brief's
order; the harness battery passes 51/51; the build-flag-OFF
segment reproduces the standing hash byte-for-byte and the
flag-ON delta is exactly the declared Fast Pair set on all three
models.

Deliverables:

- Module: `decomp/src/fastpair/` (`fastpair.c`,
  `fastpair_crypto.c`, `fastpair_crypto.h`, `airoha_targets.h`,
  `fastpair_identity.h`, `targets.json`) + the shared header
  `decomp/src/include/fastpair.h`.
- Build integration: `--fast-pair` in
  `decomp/tools/build_segment.py` (default off, custom baseline
  only), mirroring the `--did-apple-vendor` pattern.
- Harness: `scripts/fastpair/` (`fp_harness_common.py`,
  `fp_module_build.py`, `gate1_adv_capacity.py`,
  `gate2_gatts.py`, `gate3_crypto.py`, `unicorn_harness.py`).

## Gate 1 — second advertising set capacity: PASS (24/24)

Script: `scripts/fastpair/gate1_adv_capacity.py`. The REAL stock
`bt_gap_le_allocate_adv_set` (S865 0x08274788) and the real clear
path (0x08273E20) were driven under Unicorn over the stock image
with a fabricated GAP context and faithful callee stubs.

Allocator contract (from full disassembly, recorded for P2):

- GAP context pointer 0x14241518. Fields: +0x124 pending-request
  list head (the allocator REQUIRES it to be 0 at entry, else
  returns 0x03FFFFF4 "busy" — a one-request-at-a-time
  precondition the P2 wiring must respect); +0x136 u16 max
  advertising interval; +0x138 allocated-sets list head (nodes:
  [0]=next, [4]=handle byte); +0x13C handle bitmap.
- Call shape: allocate(handle byte, mode byte, mode word,
  6-byte field pointer, config-A pointer (MANDATORY non-null),
  interval struct, params struct). Error family 0x03FFFFFx
  (null config-A 0x03FFFFF1 observed; interval violation
  0x03FFFFF2 observed; busy 0x03FFFFF4 observed).
- Semantics are get-or-create: an existing handle is
  reconfigured in place; a new handle allocates a 624-byte set
  context, sets its bitmap bit, links it, and finishes with the
  schedule kick (0x082743C4).

Proof: handle 0 allocates; **handle 1 allocates while handle 0
lives (two distinct contexts)**; re-allocation reconfigures in
place; sweep handles 2..7 all succeed (**8 concurrent sets**,
bitmap 0xFF); the busy precondition, the interval bound and the
null-config refusal all fire cleanly; the real clear path tears
all 8 down. **The design uses the second set; neither the
scan-response nor the alternation fallback is needed.** The
absolute ceiling is a runtime pool property, not a static bound;
the design needs exactly 2 sets and headroom to 8 is proven.

## Gate 2 — module-side GATTS registration: PASS (6/6)

Script: `scripts/fastpair/gate2_gatts.py`; the battery re-checks
the enroll/unenroll pair against its own module instance.

The handler `bt_gatts_service_get_attribute_value` (S865
0x082065C0, span 1222) IS the GATTS internal message handler:
r0 = message id, r1 = subcode (must be 0), r2 = descriptor
pointer. 0x1000000A = REGISTER, 0x1000000D = UNREGISTER. REGISTER
scans the RAM slot table at 0x14232566 (8 usable slots of 12 B;
JL's survey said 9 — the register/unregister scans cover
indices 0..7) and copies u16 [desc+0] and u8 [desc+2] into the
first free slot. UNREGISTER compares the u16 at [desc+1] (note
the offset) against each slot handle and zeroes the match.

Proof: the compiled module's own `fp_gatt_enroll()` /
`fp_gatt_unenroll()` were driven against the REAL handler under
Unicorn: slot table empty after init; enroll while disabled
returns -1 and touches nothing; after enable, slot 0 =
(handle 0x00C0, count 9); unenroll clears all slots; re-enroll
works. 6/6.

**Split recorded for P2:** when the walker cell at 0x142325C8 is
non-null, REGISTER also allocates a 1500-byte buffer and runs
the attribute-array walker over the formed service list. Getting
the FP service definition into that formed list is a P2
integration surface; gate 2's P1 deliverable is the
register/unregister message proof, with the walker cell null —
the state of a booted device before any service forms its list
is the P2 wiring's starting question, not a P1 unknown.

**Handle block (provisional):** the module's semantic attribute
table needs 9 handles (service declaration, Key-based Pairing
decl+value, Passkey decl+value, Account Key decl+value, Model
ID decl+value). Provisional block 0x00C0..0x00C8, above the DIS
block 0x62..0x72. The production block awaits the P2 full stock
handle-map census; it is flagged provisional in `fastpair.h`.

## Gate 3 — stock crypto ABI verification: PASS (30/30)

Script: `scripts/fastpair/gate3_crypto.py`. Vectors: FIPS 180-4
(SHA-256) and the Linux kernel's CONFIG_BT_SELFTEST_SMP vectors
from `net/bluetooth/smp.c` (the test_debug_key ECDH P-256 pair,
transcribed from the sparse clone; Task KI is pinning them as a
tree cross-check pack), plus an independent pure-Python P-256
reference validated against the curve constants.

### SHA-256 — fully verified

Entries: Update 0x0823C564, Final 0x0823C5DE, compression core
0x0823BE6C. No Init entry and no H0 table exist in the image;
the module initialises the context inline with the FIPS 180-4
H0 constants as little-endian words. All vectors matched
hashlib, including the buffered-remainder and two-block padding
edges (lengths 0, 3, 56, 119, 1000 in 65-byte chunks, 1024 in
7-byte chunks).

**Context layout (as corrected by the battery, below):**
+0x00 total length lo, +0x04 total length hi, +0x08 state[8]
(little-endian words), +0x28 block buffer[64], **+0x68 one
trailing word; the context is 0x6C bytes.** Runtime dependency:
the compression core scrubs its frame through a wipe-handler
pointer in the RAM cell at 0x14207650 (dispatcher 0x0823BDA0,
called as (ptr, 0, size)); stock crypto init populates the cell
on a booted device — the harness seeds it with the stock memset
(0x082665C0, thumb bit set; the dispatcher blx's the cell).
Update's memcpy routes through the import thunk 0x08309DE0 to
the mask-ROM memcpy at 0x04000378.

**Battery addendum to gate 3 (a convicted finding):** the stock
Final reads the word at ctx+0x68 after the padding compression
and **skips copying the last state word (digest bytes 28..31)
when that word is nonzero** (Final body at 0x0823C6AA:
`ldr r3, [r4, #0x68]; cbnz r3, return`). Gate 3's harness
context sat in zeroed heap memory, so the word read as zero and
every vector passed with a 0x68-byte context; the JZ battery
convicted the gap when a stack-resident context inherited a
nonzero neighbour word and HMAC digests lost their last word in
a caller-layout-dependent way. The module's `fp_sha256_ctx_t`
now carries the word as an owned field (`final_gate`), zeroed
by `fp_sha256_init`. With it, the battery's HMAC and Bloom
filter checks pass from every caller layout tested. The gate 3
figures stand; the pinned layout grows by one word.

### uECC P-256 — fully verified

Curve pair B is secp256r1: getter 0x081FBFC0 returns descriptor
0x0830F6F8. API layout: the curve pointer addresses the fields
word (+0x00 u8 num_words=8, +0x01 u8 num_bytes=32, +0x02 u16
num_n_bits=256, +0x04 p, +0x24 n, +0x44 G, +0x84 b — constants
stored little-endian, verified byte-exact against the standard
curve; the four curve-ops pointers follow at +0xA4). All
key/secret byte strings at the API boundary are BIG-endian.

Entries: uECC_shared_secret 0x081FC04C (public, private,
secret, curve) returns 1 on success; uECC_make_key 0x081FBFC8;
uECC_set_rng 0x081FBFAC. shared_secret matched the independent
reference for d=2/peer=G, d=fixed/peer=7G, d=random/peer=11G,
directly and through the SMP wrapper (0x081FD240). Kernel
cross-check: the debug pair is consistent under the reference
(sk·G == pk) and **stock shared_secret(debug_sk, G) ==
debug_pk.x**. Measured stock guard: shared_secret returns 0
when the result point would equal the peer point or its
negation (private scalar 1 or n−1) — a contributory-behaviour
rejection, probability ~2^-255 for real keys; recorded in
`airoha_targets.h`.

### AES-128 — verified to the hardware-engine boundary

There is NO software AES in the image (no S-box, inverse S-box
or T-tables in any byte order). The only stock AES is the
bt_os_layer driver: encrypt entry 0x081FC5BC (mode 1) and
**decrypt entry 0x081FC5C2 (mode 0)** — JL's open decrypt
question is answered: a stock decrypt entry EXISTS — both
tail-branching to the common core 0x081FC3C0. ABI (the shipped
MagicPairing convention): three {ptr, len} descriptors called
as (out, in, key), out buffer 32 B. The core keeps working
contexts in the ROM-RAM window at 0x04249598..0x042495F8 and
drives a hardware DMA crypto engine (channel manager at
0xE0180000). Boundary proof: both entries were run through
their software stages with the engine window mapped absent;
for both, the key bytes land in the driver context at
0x042495B8 and the input bytes at 0x04249598, and the mode
wrappers' raw halfwords were asserted from the image
(0x2301 / 0x2300). The engine data path is hardware absent
from the corpus, the same class of boundary as the mask ROM.
Module consequence: `fw_aes_encrypt` / `fw_aes_decrypt` wrap
the verified driver entries (the production path stock and
MagicPairing use); the JZ battery models both entries with a
software AES, the MagicPairing battery precedent. The module
carries NO AES of its own (Route N discipline).

## Gate 4 — placement decision: COMPLETE (all three models)

Method: ATCI tables decoded from the raw images; handler
extents mapped from the census ledgers; a direct-branch caller
scan plus a thumb-pointer site scan over every plausible census
extent, per model.

**The carve (identical geometry on all three models): 12,616 B,
37 census records, 15 ATCI handlers** — EVERINFO, ERTC, EWDT,
EREG, CLOCK, EGPIO, ECPT, EPMUREG, SM, CPUFGET, CPUFSET,
DVFSDBG, CAPID, ECHAR, ECRYPTO (silicon/engineering debug
commands: register access, GPIO, PMU, CPU frequency, watchdog,
RTC, charger test, crypto self-test — the deepest factory-only
set in the table). Ranges: **S865 [0x0822BDD8, 0x0822EF20);
S705 [0x0822BDB8, 0x0822EF00); S605 [0x0822C8F0, 0x0822FA38)**;
module_len 12,616 on every model. ATCI indices of the carved
handlers (identical on all three): [0, 1, 2, 4, 8, 9, 11, 20,
22, 23, 24, 25, 26, 27, 34]; the redirect sites (table +
idx*16 + 4) are recorded per model in
`decomp/src/fastpair/targets.json`.

Boundary derivation (S865 worked example, same rule per model):
the first candidate window was cut at both ends by evidence —
an 8-byte stub record at 0x0822BDCC is called from outside
(0x0822B9D4), so the low edge moved up to EVERINFO's entry;
thumb-pointer sites in EAUDIO's extent and at 0x08230684
reference gap helpers at 0x0822EF20/0x0822EF60/0x0822F010, so
the high edge was cut to 0x0822EF20. The only other scan hits
were data bytes misdecoded as branches (incoherent
disassembly), not callers. **Final stretch: zero external
direct-branch callers and zero external pointer references on
all three models; no census record crosses either edge; a
record starts exactly at the high edge.** The only outside
reachability is the ATCI table dispatch for the 15 handlers,
redirected via targets.json to `fp_atci_stub` (the MagicPairing
mechanism).

Per-model FP stock entries were located by the gate-3 recipes
(K-table literal site → SHA entries at fixed relative offsets;
P-256 p constant → uECC descriptor/getter/make-key/
shared-secret; name-literal sites → GATTS handler and the
allocator, the latter cross-checked by the 0x03FFFFF4
busy-constant pool site and byte-identical prologues; AES
decrypt = encrypt + 6, halfword 0x2300 on all three):

| entry | S865 | S705 | S605 |
|---|---|---|---|
| SHA-256 Update | 0x0823C564 | 0x0823C544 | 0x0823DE70 |
| SHA-256 Final | 0x0823C5DE | 0x0823C5BE | 0x0823DEEA |
| SHA-256 core | 0x0823BE6C | 0x0823BE4C | 0x0823D778 |
| uECC getter | 0x081FBFC0 | 0x081FBFA0 | 0x081FCAC0 |
| uECC make_key | 0x081FBFC8 | 0x081FBFA8 | 0x081FCAC8 |
| uECC shared_secret | 0x081FC04C | 0x081FC02C | 0x081FCB4C |
| GATTS handler | 0x082065C0 | 0x082065A0 | 0x082070C0 |
| adv allocator | 0x08274788 | 0x08270A00 | 0x08272B60 |
| AES encrypt | 0x081FC5BC | 0x081FC59C | 0x081FD0BC |
| AES decrypt | 0x081FC5C2 | 0x081FC5A2 | 0x081FD0C2 |

S865 entries are vector-verified (gates 1–3). The 705/605
entries are located + span/prologue shape-verified; their
vector proof follows their own harness runs (P2), exactly as
the plan's P1 gate states. The NVKEY / random / malloc /
address / AWS entries per model come from MagicPairing's
shipped `airoha_targets.h` precedent.

## The module

Sources (lines): `fastpair.c` 701, `fastpair_crypto.c` 207,
`airoha_targets.h` 154, `fastpair_crypto.h` 66,
`fastpair_identity.h` 29, shared `fastpair.h` 215. The module
compiles clean with `-Wall -Wextra` for all three targets.

**Size (measured): linked module content 3,216 B in the
12,616 B slot** on every model (objects, S865: fastpair.o text
2,460 B, fastpair_crypto.o text 744 B, .bss 464 B). Against
JL's density-derived estimate of 6.0–10.1 KB and Task KA's
measured SDK figures at plan scope (7,388 B with trace at
ERROR, 10,280 B with VERBOSE trace), the module lands at
roughly a third of the low end — the Route N prediction: stock
provides SHA-256, P-256 and AES, so the module is the provider
state machine, the account-key store and the GFPS compositions
only. The carve was sized to the full ~10 KB per the plan and
KA's confirmation; the headroom is retained, not re-carved.

Behaviour implemented (plan §1/§5, SDK wire constructions as
the behavioural reference):

- Discoverable frame: 0xFE2C service data = the 3-byte model
  ID, big-endian — only in pairing mode and only with a
  provisioned identity.
- Not-discoverable frame: flags 0x00, Bloom filter LT
  ((s<<4)|2, s = (6n+15)/5), salt LT 0x21 with a 2-byte salt,
  optional battery LT (0x33 + 3 level bytes); the filter hash
  is SHA-256(key || salt || battery LT field with header when
  present), 8 bit positions per key — the SDK construction,
  verified bit-for-bit by the battery.
- Key-based Pairing: 80-byte ECDH path (pairing mode +
  identity required, else silence), 16-byte account-key trial
  path (Case 2). K = SHA-256(shared secret x)[0..16) via the
  stock uECC + SHA-256. Decrypted request: type 0x00, provider
  address field [2..7] must match the module's BLE or public
  address (big-endian) — else silence. Raw and extended (0x02)
  response forms per the SDK.
- Passkey: type 0x02 seeker block in, type 0x03 provider block
  out (local passkey from the E4 seam, below);
  `fp_passkey_verified()` reports the local/seeker comparison
  the module can make.
- Account Key: the decrypted block itself is the stored key
  (byte 0 == 0x04), per the SDK; byte 0 == 0xFF marks the
  temporary session key — held in RAM only, never stored.
- Additional Data: [8-byte truncated HMAC-SHA256][8-byte
  nonce][AES-CTR payload], data id 0x01 = personalized name,
  per the SDK construction; tried under the session key, then
  each stored account key.
- Account-key store: 10 keys (spec floor 5) with LRU metadata
  in the AFP1 record; insert dedupes + touches, evicts the
  smallest last_used at capacity.
- Failure accounting: 5 consecutive failures lock the pairing
  path out; pairing-mode re-entry (a physical user action)
  clears it — the SDK's failure-count idea, adapted.
- Replay rejection: a ring of the last 4 accepted requests
  (ciphertext block + decrypted salt); an identical block or a
  fresh block reusing any of their salts is rejected. The ring
  deliberately survives session resets and is cleared only by
  `fp_init`. (The SDK leaves replay as a TODO; the plan
  requires rejection.)
- Two-layer toggle: build flag default OFF (confinement,
  below); runtime enable byte in AFP1 default OFF. Disabled
  means: `fp_build_service_data` returns 0 in both modes,
  enroll refuses (-1), every characteristic handler is silent,
  and stored keys + the personalized name are RETAINED
  (disable ≠ forget; the identity-reset path wipes them with
  MagicPairing's material).

**NVDM decision (recorded):** AFP1 takes NVKEY **0xFC22**
(JL's collision check). Following the FC20 precedent, **there
is no NVDM default record for AFP1** — `nvdm-defaults.json` is
unchanged; the module initialises the record (enable byte OFF)
on first run. The record is a single 290 B packed struct
(header 12 B; 10 keys × 21 B; name_len + name[64]; battery[3]).
If a single record cannot hold it on a real device, the plan's
split (state record + key-list record) is the recorded
fallback; whether an NVDM record-size limit binds at 290 B is
a P2 check, not assumed here.

**Identity (plan §5.3, route B):** the anti-spoofing private
key + model ID are build-time inputs only. `build_segment.py
--fast-pair` reads them from a gitignored env-style file
(`FASTPAIR_IDENTITY_FILE`, else
`~/workspace/airreps/work/fastpair-identity.env`; fota-keys.env
precedent) and generates the identity header; a present but
invalid file refuses the build. **Absent the input, the build
has NO identity** (`fp_has_identity()==0`, discoverable frame
never emitted, Key-based Pairing silent) — never a placeholder
that looks real. Identity mode of every JZ build: the harness
builds use a TEST identity (the published kernel debug key
pair + test model ID 0x000001, in `fp_module_build.py`); **all
three segment builds report identity_mode "none"** — no
identity file exists on this box.

**State home (P1 choice, recorded):** module state lives in
the module image's own .bss inside its slot link, initialised
by an explicit `fp_init`. The production state home is a P2
init-hook wiring decision.

## Battery: 51/51

Script: `scripts/fastpair/unicorn_harness.py` — the compiled
module (test identity) driven on the stock S865 image; the
module's SHA-256 and uECC calls run the REAL stock code (gate
3); AES driver entries are modelled in software (the gate 3
boundary, the MagicPairing precedent); NVKEY is a dict; random
is a deterministic stream. Groups:

- Setup sanity (1): the kernel debug pair is consistent.
- Toggle/init (5): toggle OFF after init; disabled ⇒ no
  service data, silent key-pairing; AFP1 created (magic,
  version, enable 0, 0 keys); enable works.
- Discoverable (2): pairing mode ⇒ exactly the 3-byte model
  ID; not pairing + no keys ⇒ no frame.
- Case 1 happy path (7): response decrypts (type 0x01 +
  provider public address); passkey exchange (type 0x03 +
  provider passkey BE24, verified); account key stored
  verbatim; second write rejected (session done, K wiped).
- Additional Data (3): personalized name accepted + stored
  under the stored account key in state DONE; corrupted HMAC
  rejected.
- Case 2 (2): a stored key answers while not discoverable;
  an unknown key stays silent.
- Filter frame (3): LT shape, bits match the SDK construction;
  battery LT (0x33 + levels) with the field inside the hash;
  salt rotation changes the salt and the filter still
  verifies.
- WhisperPair negatives (plan §1.3 classes, named):
  W1 ECDH request outside pairing mode is silent and leaks no
  session; W2 wrong provider address field is silent;
  W3 exact replay of an accepted request is silent;
  W4 a fresh block reusing an accepted salt is silent;
  W5 account-key write before the passkey step on a bonding
  flow is rejected, accepted after it; W6 account-key write
  with no session is rejected; W7 mismatched passkey ⇒
  `fp_passkey_verified()==0`, wrong passkey type byte is
  silent; W8 five failures lock out even a valid request,
  pairing-mode re-entry clears; W9 the 0xFF temporary key is
  accepted, never stored, works for Case 2 while held, and is
  gone after reboot; LRU group: the list caps at 10, the
  least-recently-used key is evicted, the newest still
  answers.
- GATT (2): enroll lands (0x00C0, 9) in the real handler's
  slot table; unenroll clears it.
- No-identity build (3): `fp_has_identity()==0`; discoverable
  frame never emitted; ECDH request silent.

Battery-convicted findings fixed during JZ: (1) the SHA-256
context +0x68 gate word (gate 3 addendum, above) — a real
stock-ABI finding; (2) a harness-side seed detail (the wipe
cell takes the memset address with the thumb bit set, gate
3's exact seed). One battery check was itself corrected: the
first W3 draft replayed a request across an `fp_init`, but the
replay ring is per-boot state by design; the shipped W3
accepts the original in-boot first, then replays it.

## Confinement (build flag)

`build_segment.py --model <m> --baseline custom [--fast-pair]`,
final sources:

- **Flag OFF (865): built sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  — the standing segment hash, byte-for-byte**, with all
  JZ changes to build_segment.py in place. Module uncompiled,
  no hook sites, no NVDM default: the delta is provably empty
  (the JC2 mode-OFF method).
- **Flag ON:** confinement PASS on all three models; every
  diff byte inside the declared change set (the FP slot + the
  15 ATCI redirects added to the standing classes):

| model | built sha256 | regions | diff bytes (all inside) | content | superseded promoted |
|---|---|---|---|---|---|
| 865 | ffd72282b14fe3ecc50825c7d9a57beeaa8404e676f8df1397245548db93644b | 33 | 20,408 | 3,216 B | 0x822c6c4, 0x822e704 |
| 705 | ead806a9815a533cf663750a8df6a027b6af5666213909b2b0ddf5042c529586 | 33 | 20,400 | 3,216 B | — |
| 605 | de8ef177a909e2dd2363ef799cc431a0ba63aa4f8caadf904c01afc12d16d352 | 37 | 19,386 | 3,216 B | — |

  The two 865 superseded records (AT+EREG and a record inside
  ECHAR's region) are converted records fully inside the
  carve, superseded by the module exactly as declared. All
  three builds report identity_mode "none".

## E4 dependency list (OPEN — P2 input, not a P1 blocker)

E4 (the SSP passkey path in this build) remains open per JL:
no "passkey" string exists anywhere in the raw image, and
whether this build enables SSP passkey entry at all vs
Just-Works-only is not determinable from held static evidence.
The module is written against the plan's stated invariants and
marks the dependency in code (`fastpair.h`, `fastpair.c`):

1. `fp_set_local_passkey()` is a seam: the local passkey value
   the provider block carries is supplied from outside the
   module. In production it must come from the BR/EDR bonding
   exchange (the value the controller compares); P1 supplies
   it from the harness.
2. `fp_passkey_verified()` compares the Seeker's passkey
   against that seam value module-side. On a real stack the
   authoritative comparison is the controller's (the SDK
   forwards the Seeker passkey to the platform); the module's
   account-key gate uses the module-side verdict, which is
   stricter than the SDK's forward-and-forget behaviour.
3. The pairing-mode predicate is likewise an `fw_*`-style
   input the harness supplies at P1 (`fp_set_pairing_mode`);
   wiring it to the real user-action surface is P2.
4. Settling observation (unchanged from JL/KG): an HCI-level
   capture of a real stock pairing (Bumble host route or the
   parity harvest when the pair arrives) — HCI_EV_USER_PASSKEY
   _REQUEST 0x34 / _NOTIFY 0x3b presence or absence. If the
   stack proves Just-Works-only, the Passkey flow follows the
   spec's conditions for that case; P2 decides with the
   capture in hand.

## Carried into P2 (named, not blockers)

- The formed-list walker half of GATTS enrollment (gate 2
  split): getting the FP service definition into the list the
  walker at 0x142325C8 consumes.
- The production handle block (full stock handle-map census;
  0x00C0..0x00C8 is provisional).
- The NVDM record-size check at 290 B (split fallback
  recorded above if a limit binds).
- S705/S605 vector proof of their located crypto/GATTS/
  allocator entries (their own harness runs).
- Pairing-mode predicate wiring, the E4 passkey seam wiring,
  the second-set allocation call site (gate 1 contract,
  including its one-request-at-a-time precondition), AWS
  partner sync, and the production state home.
- The runtime-default and separate-variant questions stay
  where the plan leaves them: recommendations standing, the
  maintainer's word decides at P3.

## §gates

- (a) Gate + battery figures are from the scripts' own
  completion summaries in this run: gate 1 24/24, gate 2 6/6
  (re-run after the final source changes), gate 3 30/30,
  battery 51/51.
- (b) Confinement figures re-derived from the final
  build_segment reports (table above); flag OFF reproduces
  the standing hash 3996c307… byte-for-byte.
- (c) All module sources compile clean as a set for all three
  targets (-Wall -Wextra, gcc15 -Os), and link into the slot
  on all three models via the segment build.
- (d) Name scrub over every JZ file (module, headers,
  harness, this report): 0 hits.
- (e) No census ledger file touched; no package built,
  published or flashed; nothing sent anywhere.
