# RESULTS-HK — §16.3 counter reroute characterised (lead closed)

## Headline

§16.3 joined two things that are not joined in the binary:

1. **The hook at 0x08261C8A does not reach the counter block.**
   §16.3's target address is a transposition: the BL (`f7ce fc17`,
   hand-decoded and re-read) calls **0x082304BC**, a proper cave
   function entry — a pre-hook wrapper on stock 0x08262624. Iff
   NVKEY F082 reads back as exactly one byte 0x55, the wrapper
   applies the NVKEY delete operation (0x081E649C) to **FC20**,
   then calls the stock callee in full (literal 0x08262625) and
   returns its result. Nothing is skipped. It is an
   **identity-reset trigger**: the stock provisioning marker
   F082 = {0x55} (written by stock 0x0824B828) wipes the
   MagicPairing identity record; the state constructor
   regenerates fresh IRK/EncKey on next use.
2. **The +0xD4 counter is `adv_ticks`, the BLE RPA rotation
   count.** It lives in `mp_ble_adv_encrypt` (the §4 B.W
   whole-function replacement of stock 0x0825F67C, hooked since
   v1.5.0), counts that function's invocations since the last
   rotation, and on the 256th the RPA is re-derived
   (ah(acc_irk, fresh prand) → fw_ble_set_rand_addr) and the
   count resets to 0. Our reconstructed module source
   (`scripts/magicpairing/magicpairing.c`) names every piece —
   `MP_RPA_ROTATE_TICKS 256`, `adv_ticks`, `rpa_initialized`,
   `mp_rotate_ble_rpa` — and the T1 binary matches it in each
   relevant path.

## Method

- Packages decrypted + SHA-verified with `scripts/unpack_tb.py`
  (verdict `unpacked`, all segment SHAs valid): S865 stock,
  v1.5.0, v1.6.0, v1.7.0, v1.8.0 T1/T2/T3/T5/T6/T7; S705 stock,
  v1.8T1, v1.8T2. T1 CM4 `4b7435ad…` matches §16.1.
- Full Thumb disassembly of each CM4 (arm-none-eabi-objdump,
  base 0x081CA000), literal pools decoded from raw words,
  BL targets hand-decoded where a catalogue claim rested on
  them, image-wide xref scans (BL/B.W targets, literal
  pointers, register-base +212/+216 accesses).
- Constants verified against code, not transcribed (§17.5
  method): the "cap" at 0xFF is `cmp #255; bhi` after an
  unconditional store — a threshold, not a clamp; the 0xA9
  compare in stock 0x08262624 is a loop bound, not the
  0x081E649C return (its return is consumed only as
  zero/nonzero at every stock call site).
- Cross-checked against the reconstructed module source and
  `airoha_targets.h` (ADDR_GEN_RANDOM 0x081FC4FC,
  ADDR_BLE_SET_RAND_ADDR 0x08273CDC, ADDR_NVKEY_LEN
  0x081E6474 — which is what pins 0x081E649C as the remaining
  family op, delete).

## Object identification

`mp_state_t`, the type-0x30 "AMP1" singleton: getter
0x822F774 walks the L2CAP fixed-channel list (type halfword
at +4 == 0x30, magic word at +0x0C); constructor 0x8230018
allocates 412 B (T1 build), loads the FC20 record image at
+0x10, generates + saves a fresh record when the stored one
is absent/invalid. Fields (T1): +0x1C `acc_irk` (record
+0x0C), +0x2C `acc_enc_key` (record +0x1C), **+0xD4
`adv_ticks` u32, +0xD8 `rpa_initialized` u8**. Writers/
readers of the pair, image-wide on this object: constructor
memset; `mp_rotate_ble_rpa` (0x822F900) writes both
(+0xD8 := 1, +0xD4 := 0, after deriving); `mp_ble_adv_encrypt`
reads +0xD8 and read/increments +0xD4. No other consumer
exists. In stock the object does not exist.

`mp_rotate_ble_rpa` (0x822F900): no-op if `acc_irk` is all
zero (the `0x822F382` all-zero test + `cbnz` — the branch
direction was verified from raw bytes after a first reading
had it backwards); else fw_gen_random(4 B) →
mp_derive_ble_rpa (0x822F70E: prand byte shaped 01xxxxxx,
RPA = last 3 transform bytes ‖ prand) → fw_ble_set_rand_addr
(0x08273CDC) → set the pair.

## Consumer evidence for the hook's payload call

0x081E649C stock call sites: 0x08262624 on F082 itself
(read-then-clear; proceeds only on return 0), 0x8254DA8 on
0xF304 (state transition, result discarded), 0x82FF66C on
0xE1E5 (result discarded), the new wrapper on FC20 (result
discarded). Inner function 0x81E7538 rewrites the key's
NVDM item headers via 0x81E685C. Identification as the
delete operation rests on this + the wrapper-family layout;
the v1.5.0 source drop does not name it (residual, stated
in §16.7.1).

## Cross-build verdict

- Counter/RPA: all generations measured, both models
  (S705 T1 cave fn 0x8230248, hook at stock 0x825BD64).
- F082 hook: S865 v1.8.0 T1–T7 only (identical BL encoding,
  target 0x082304BC in every build); absent v1.5.0–v1.7.0;
  **absent on S705 v1.8T1/T2** (site 0x825DF02 → stock
  reader 0x825E89C directly).

## Verdict / disposition

- Counter: **governs BLE RPA rotation** — re-derive every
  256 adv-encrypt invocations. ALREADY-ADOPTED (core §4/§14
  MagicPairing, in our source). Bounded unknown: the
  wall-clock period (the counter's unit is invocations;
  deciding evidence = a harness count per advertising
  interval).
- Hook: characterised identity-reset trigger, stays
  **CATALOGUE-ONLY** (our Forget semantics already
  regenerate identity; the F082 writer-side policy is
  outside the binary). No port built. Package stays
  .CUSTOM v3.
- Harness leads recorded in §16.7.4 (F082 trigger test with
  S705 as differential control; 256-cadence count;
  constructor regeneration oracle).

## Deliverables

- `docs/ultra-delta-catalogue.md`: §16.7 (16.7.1 hook,
  16.7.2 counter, 16.7.3 cross-build, 16.7.4 disposition +
  harness lead); correction note appended to §16.3;
  correction note on §16.2's "no stock-side hook" aside;
  §16.6 hook row updated.
- This file. No emulator or firmware code changed.
