# RESULTS-KI — Linux kernel survey follow-ons KG-1 / KG-3 / KG-2 (2026-12-28)

Implements the three applicable items from Task KG's survey
(`~/workspace/research_notes/linux-kernel-survey-20261228/report.md`,
shortlist items 1, 4, 2). Kernel pin: torvalds/linux
`a79543c10b2022bbe6bc557a4c2f945f3b959e9e` (2026-12-24).

## Item 1 (KG-1) — SMP self-test vector cross-check pack

Pack: `emulator/smp-kernel-vectors.json` — the `CONFIG_BT_SELFTEST_SMP`
vectors from `net/bluetooth/smp.c` (test_ah, test_c1, test_s1, test_f4,
test_f5 with MacKey+LTK, test_f6, test_g2, test_h6, and test_debug_key's
ECDH pair), extracted as data with a provenance block (source commit,
file, line ranges, licence note: Bluetooth Core Specification sample
values, data only, no kernel code). All byte strings are in the kernel's
in-memory (LSB-first) array order; consumers apply the reversal mapping
the kernel's own `swap_buf` implies, documented in both test files.

Pre-wiring verification (by hand, before the tests were written): every
construction was computed against the vectors with an independent
script — all matched. One transcription defect was found and fixed in
the PACK (not in any model): the g2 `expectedValue` was initially
hand-computed as 457786; the kernel expression `0x2f9ed5ba % 1000000`
evaluates to 938554, which is also what both models' constructions
produce. The pack now carries 938554.

- (a) TS model — `emulator/smp-kernel-vectors.test.ts`: **9 passed / 9**
  (vitest, from the run's completion notice). ah runs twice: through the
  kernel construction over the model's `aes128Ecb`, and directly through
  the model's own `deriveBleRpa` (kernel IRK verbatim as the stored
  LSB-first form; prand fed most-significant byte first — the vector's
  r[2]=0x70 already carries the 01 top-bit form, so deriveBleRpa's
  forcing is a no-op). c1/s1/f4/f5/f6/g2/h6 run as reference
  constructions transcribed from the kernel functions over the model's
  `aes128Ecb`/`aes128Cmac` primitives — the primitives the model's
  KDF/SIV/session code is built from. **No vector failure; no finding
  against the TS model.**
- (b) Fake-bud Python model — `tests/test_kernel_vectors.py` in
  `~/workspace/airreps/bumble-fakebud` (consumes the same pack file):
  **9 passed / 9**; the full fake-bud suite with the new module is
  **29 passed / 29** (20 pre-existing + 9 new). Includes the ECDH debug
  key: the public key derived from `debug_sk` through the `cryptography`
  library's P-256 (kernel arrays reversed to big-endian) reproduces
  `debug_pk` exactly — the vector JZ can cite for the Fast Pair stock
  uECC entry ABI verification. **No vector failure; no finding against
  the Python model.**

### Item 1, part 3 — CID 0x0030 accepted-opcode-per-state table

Declared table enumerated from `decomp/src/magicpairing/magicpairing.c`
(`mp_l2cap_cid30_cb` + the three handlers): states UNPROV
(has_cloud_keys=0), IDLE (provisioned, sess.active=0), PENDING
(sess.active=1); opcodes Msg1 0x01, Msg3 0x03, Ratchet 0x04, Ping 0xF0,
plus Msg2 0x02 and unknown 0x77 as negative cells, and the dispatcher's
version gate. Instrument: `scripts/magicpairing/state_table_probe.py`
(drives the compiled 865-custom module through the Unicorn harness,
same artefacts as `build_custom_firmware.run_harness`).

**Result: all 23 cells MATCH the declared table — no state accepts an
opcode its table entry does not declare.** Declared behaviours the
probe confirms as designed (recorded so they are not re-litigated as
surprises): Msg1 has no session-state gate and replaces a pending
session on re-entry; Ratchet is not session-gated — mid-session it
advances the STORED ratchet (observed 1→2 in NV) while the pending
session completes from its own snapshot; Ping and unknown opcodes
answer without disturbing a pending session; a failed Msg3
(FAILED_VERIFICATION) clears the session, and a replayed Msg3 gets
INTERNAL_ERROR.

## Item 2 (KG-3) — CRC generation proof

`src/lib/crc-differential.test.ts`: **6 passed / 6.**

- `crc8Airoha` (race.ts): its table is generated from poly 0x31 in
  code. The test generates the table independently (kernel
  `crc8_populate_msb` algorithm), recovers the implementation's
  effective table through single-byte calls (un-reversing the
  documented final bit-reversal), and compares: **all 256 entries
  equal, zero differing entries.** Full-buffer differential over the
  buffer set also passes; the JX F5 fixture (256×0x11 → 0x17) is
  pinned.
- `bluetrumCrc16` (bluetrum.ts:370): bitwise CRC-16/CCITT-FALSE.
  Differential against a polynomial-generated (0x1021) table-driven
  reference over the buffer set, default and non-default seeds:
  **equal everywhere**; the canonical CCITT-FALSE check value
  ("123456789" → 0x29B1) is pinned.

No table disagrees with its polynomial generation; **no finding** —
KG-3 closes as a proof, as the survey allowed.

## Item 3 (KG-2) — E4 passkey checklist (docs only)

- `docs/fast-pair-plan.md` §4.3, appended to the E4 bullet: genuine
  hosts surface passkey via dedicated HCI events
  `HCI_EV_USER_PASSKEY_REQUEST` 0x34 / `HCI_EV_USER_PASSKEY_NOTIFY`
  0x3b with a digit-entry counter (Linux `net/bluetooth/hci_event.c`
  :6173/:6184, counter :6226-6248), never inside a generic auth
  struct; the recorded prior is therefore Just-Works /
  numeric-comparison-only for the stock image; the settling
  observation is unchanged (a real-pair capture).
- `~/workspace/research_notes/bumble-20261228/report.md` §8 item 3
  (the connect-cycle capture task): the same checklist added, so the
  future hardware brief carries it — that capture doubles as E4's
  settling observation.

## §gates

- (a) Vector headers vs source: every pack value transcribed from the
  pinned kernel file read in this run; constructions pre-verified by
  an independent script before the tests were written (see the g2
  note above — the one error found was in my own hand arithmetic in
  the pack, fixed and recorded).
- (b) Counts re-derived from the runs' own completion notices: TS
  vectors 9/9, Python vectors 9/9, fake-bud full suite 29/29, CRC
  6/6, state-table probe 23/23 cells.
- (c) Neighbour suites: `emulator/magicpairing.test.ts`,
  `src/lib/bluetrum.test.ts` pass; `src/lib/protocol.test.ts` shows
  ONE pre-existing failure unrelated to this task (next bullet).
- (d) Name scrub: 0 hits over all KI files (pattern from
  `~/workspace/.scrub-name`).
- (e) No firmware source, ledger, or shipped code changed: KI adds
  tests, one probe script, one vectors file, and doc text only. The
  state-table probe ran against the existing 865-custom module build
  (2026-12-28 14:05, current magicpairing.c unchanged since 2026-12-18).

## Out-of-scope observation (not a KI item; for the parent)

`src/lib/protocol.test.ts` > "Browser read-only firmware dumper >
dumps ROFS header region from DemoTransport using hardware-true
8-byte 0x0403 header" fails deterministically on current main,
including a solo re-run at a 120 s test timeout:
`FlashDumpError … (0x46f000: enc is not defined)` from
`src/lib/dumper.ts:415`. The files involved are untouched by KI and
clean in git; the locus is the DemoTransport/simulator ROFS path
(last touched by the upstream v2.4.3 merge). Recorded here because
the neighbour run surfaced it; fixing it is outside KI's brief.
