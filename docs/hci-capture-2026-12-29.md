# HCI capture 2026-12-29 — first pairing of the maintainer's Pro 3 V7 TB pair

Task NF. Phone-side btsnoop (HCI UART H4), captured by the maintainer on
2026-12-29 with snoop set to Full and Bluetooth restarted before pairing.
The raw log is **not** in this repo and must not be copied into it; this
note records structure only — opcodes, event codes, lengths, timing.
No addresses, link keys, passkeys or confirmation values appear here.

Capture shape: 1,157 records (219 HCI commands, 580 HCI events, 358 ACL
data records, 0 SCO), spanning 127.6 s from controller reset. Record
indices below are btsnoop record numbers; times are seconds from the
first record.

## E4 — the Fast Pair passkey feed: settled for a real first pairing

The pairing with the buds (the capture's second BR/EDR connection, the
first being a previously paired device that re-authenticated with a
stored link key):

- The phone asked for a link key and the host answered with the
  negative reply — no stored key; this is a first pairing
  (records 627–628, t≈31.40).
- IO capabilities: phone **DisplayYesNo**, OOB data not present,
  authentication requirements 0x03 (MITM required, bonding) —
  IO Capability Request Reply, record 631. Buds: **NoInputNoOutput**,
  OOB data not present, authentication requirements 0x04 (MITM not
  required, dedicated bonding) — IO Capability Response event 0x32,
  record 642, t≈31.46.
- Association model actually used: **User Confirmation** — event 0x33
  (record 676, t≈31.82), answered by the User Confirmation Request
  Reply command (record 679, t≈33.79, ~2 s later: a human tap).
  Simple Pairing Complete event 0x36, status 0x00 (record 681,
  t≈34.14); Authentication Complete status 0x00 (record 683).
- Link Key Notification key type **4** — Unauthenticated Combination
  Key derived from P-192 (record 682). Secure Connections (P-256,
  key types 7/8) was **not** used; the key is unauthenticated, which
  is the Just Works outcome.
- **No passkey event of any kind occurs in the capture.** Event codes
  0x34, 0x35 and 0x3B are all absent from the full event census, and
  no User Passkey Request Reply / Negative Reply command appears.
  With NoInputNoOutput declared, the buds can neither enter nor
  display a passkey, so the Passkey Entry association model is not
  selectable for this peer at all.

**Answer:** on a real first pairing, no passkey ever traverses HCI in
a form a Fast Pair implementation could consume — the pairing is
passkey-free (Just Works family, surfaced on the phone as a numeric
confirmation). Scoped to this phone + this pairing; the buds'
declared IO capability makes the same outcome structural for any
standards-following host. This settles the E4 bullet in
`docs/fast-pair-plan.md` (the "Settling observation" paragraph): the
FP Passkey characteristic flow follows the spec's Just-Works
conditions. What a capture cannot show — the buds' internal
`bt_gap_auth_param` surface, there being no HCI boundary inside the
buds — remains formally unobservable from outside and is no longer
load-bearing for the design.

## JQ finding 1 — MagicPairing RequestKeys framing: unobserved here

No AACP session exists in this capture. The buds' link carried only
the standard Android profile set — SDP (PSM 0x0001), RFCOMM (0x0003),
AVDTP (0x0019), AVCTP (0x0017, requested by the buds). No L2CAP
channel to PSM 0x1001 was opened, and the AACP header
`04 00 04 00` appears in none of the 357 reassembled L2CAP frames on
either connection. HCI ACL payloads are host-side plaintext, so this
is absence, not an unreadable layer: an Android host does not speak
AACP, and no RequestKeys exchange (opcode 0x30/0x31/0x32) takes place.

**Verdict:** the question whether a genuine RequestKeys payload
carries a leading `05 00` prefix stays **open**. Settling it needs a
capture from an AACP-speaking host (an Apple host, or a host stack
driving AACP deliberately) — a phone-side Android pairing capture
cannot contain the exchange.

## Double-connection signature: not observed in this capture

The buds' ACL connection completed at t≈31.38 (record 611) and stayed
up continuously for ~95.7 s until the host tore both connections
down at capture end (Disconnect commands record 1117/1119, reason
0x15; Disconnection Complete records 1151/1154, reason 0x16 —
terminated by local host). No intermediate disconnect, no reconnect.
The connect → ~1 s → drop → reconnect pattern does **not** appear;
this is unobserved, not disproven — the capture covers one pairing
plus ~96 s of steady connection.

## Session facts

- Buds' advertised name (Extended Inquiry Result, record 562,
  t≈28.87): **"AirPods Pro3"**.
- Version data the phone visibly received: LMP version 9
  (Bluetooth 5.0), manufacturer ID 0x004C, LMP subversion 0x7100
  (Read Remote Version Information Complete, record 636). SDP PnP
  Information record (records 701/746): SpecificationID 0x0102,
  VendorID 0x004C (Bluetooth SIG source), ProductID 0x2027,
  Version 0x0165.
- Partner bud: no separate ACL or LE connection to the phone exists
  in the capture. LE traffic is exclusively Extended Advertising
  Reports (LE Meta subevent 0x0D, 117 records) — no LE connection
  was established to anything. Bud-to-bud relay traffic does not
  traverse the phone's HCI and is unobservable from this capture.
- The capture's first BR/EDR connection (completed t≈2.41) is a
  different, previously paired device: it answered the link-key
  request from storage and authenticated at t≈2.83 with no pairing
  flow. It is not part of the buds' pairing.
