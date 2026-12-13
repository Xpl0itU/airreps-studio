# High-interest subsystems — double-connection bug

**Maintainer data point (2026-12-12):** the double-connection bug
(connect → drop after ~1 s → reconnect for good) reproduces on **both
iOS/Apple devices and Android**. That rules the Apple-specific (AACP)
layer out as the primary cause: the defect sits in the **common
BT Classic link/role machinery** or the **bud-to-bud RHO handover**.
The subsystems below are tagged **high-interest** in
`tags-high-interest.json` and get **decompilation priority in later
tranches**. (This is consistent with the earlier firmware-internal
suspect ranking, which already had RHO/MCSync role handover first.)

## Tagging method

String-cluster evidence (log / assert / symbol-name strings in the
CM4 app segment) → literal-pool references to those strings →
containing function in `census-s865.json`. Address mapping
`VA = 0x081CA000 + (fileoff − 0xA8000)` verified by literal hits.
Census extents are lower bounds, so a tagged entry is the function
whose extent contains the referencing literal pool, or the nearest
preceding entry. **101 unique functions** tagged:

| Subsystem | Functions | Representative in-image evidence |
|---|---|---|
| BT connection manager (`bt_cm` / GAP) | 36 | `bt_cm_*` ATCI handlers, `bt_gap_rho_update_handle_info`, GAP event strings |
| Role switch / RHO | 28 | `src/DM2L/LM/LM_RoleSwitch.c` (assert path in image), `RHOS Prepare` / `RHOS_RETRY` / `Alert:RHO prepare`, `bt_l2cap_rho_update_context_internal, role:0x%x`, `bt_hci_rho_release/rollback_rx_queue`, `bt_hci_rho_update_context`, `unlock_role_recovery` |
| AWS-MCE bud link (MCSync) | 28 | `[AWSMCE]`, `+AWS Role:NONE/CLIENT/AGENT/PARTNER`, `bt_aws_mce_report`, `bt_cm_atci_aws_role_handler` |
| Profile connection sequencing | 19 | `BT_HFP_SLC_CONNECTING/CONNECTED_IND`, `BT_HFP_CONNECT_REQUEST_IND`, `bt_avrcp_connect_with_role`, A2DP sink strings |

## Notes for later tranches

- `LM_RoleSwitch.c` is compiled into the app (its assert path string
  survives) — the link-manager role-switch implementation is in this
  image, not only in the controller, so it is reachable by this
  programme.
- The RHO evidence is split across three layers that must be read
  together: HCI-level context transfer (`bt_hci_rho_*`), L2CAP/GAP
  context update (`bt_l2cap_rho_update_context_internal`,
  `bt_gap_rho_update_handle_info`), and per-profile RHO data
  (`bt_gatt_partner_set_rho_data`, `bt_avrcp_partner_set_rho_data`) —
  a handover that races profile reconnection is a concrete candidate
  mechanism for a ~1 s drop on *any* host.
- AWS role state (`AGENT`/`PARTNER`) is the bud-to-bud half of the
  same story: a role renegotiation immediately after first connect
  would present identically on iOS and Android.
- Priority order inside the tag set: RHO/role-switch core first,
  then AWS-MCE role handling, then BT connection-manager sequencing,
  then per-profile reconnect paths.

## Task U tranche — what the promoted code shows (2026-12-13)

Of the 101 tagged functions: **84 promoted** to byte-identical
readable source in this tranche (plus 1 already promoted earlier),
**9 held** at identified/bounded because their structural extents
absorb a neighbouring function, and **7 were census false
positives** (string data, a pointer table, a zero-filled region,
two mid-function fragments — noted in the ledger).

**Resolution (Task Y, 2026-12-13): all 9 held functions promoted**
with extents trimmed at the absorbed neighbour's entry (each
function's own literal pool ends exactly there), via
`tools/tranche_vma.py --held`. The tag set is now fully accounted:
**94 byte-identical, 7 false positives, none held.** Two names were
corrected by the trimmed bodies: 0x0829271C is
`rho_data_forward__0829271c` (the `bt_avrcp_partner_set_rho_data`
string is referenced by the following function, 0x082927A0 — a
Ghidra function absent from the census, still residue), and
0x08296754 is `callback_table_dispatch__08296754` (the
`[aws_mce_lib_vern]` strings belong to the constant getters after
it). The observations below stand, with "(promotion held)" now
read as promoted.

The observations below are code facts with addresses, **not a
root-cause claim**: proof of the double-connection mechanism still
needs the bud-side UART capture during a repro. Their job is to
sharpen or eliminate suspects.

### RHO / role-switch

- The RHOS machinery works on one context struct at **0x142318B0**,
  shared by `rhos_retry_check` (0x081FA390), `rhos_schedule`
  (0x081FA608) and `rhos_event_handler` (0x081FAB14, TBH dispatch
  over event ids 0x50000001–0x50000009; state bytes at +6 —
  0x40 = role held — +7 and +0x14; one path zeroes the peer field
  at +8 and the byte at +0x14, a full state reset).
- `rhos_retry_check` queries the AWS partner state **only** when
  the context byte at +0x14 equals 0x60, and re-arms its retry
  timer (helper 0x081FA320, slot at context+0x28) with delay
  **0x64 = 100** when the query returns 0x03FFFFFA.
  `rhos_schedule` arms the same timer (slot at context+0x24) with
  delay **0x1388 = 5000** when the 64-bit peer field at
  context+0x1C is nonzero. The two RHOS timer delays visible in
  the promoted code are therefore 100 and 5000 — neither is ~1000
  (the timer's unit scaling lives outside these functions, so
  this observation alone does not eliminate a ~1 s RHOS path).
- RHO context transfer to the partner is timer-message driven:
  `bt_timer_rho_update_context` (0x08282E60) runs on timer message
  id 0x20, walks the pending list at 0x14208774 of 0x84-byte
  records, and frees records whose flag bit at +0x14 is clear.
- HCI layer: `bt_hci_rho_release_rx_queue` (0x0826E2F8) invokes
  the rollback (`bt_hci_rho_rollback_rx_queue`, 0x0826DF18) when
  its handle argument equals 0x40; rollback drains the RX queue
  clearing the flag bit at entry+0x12 and, once drained, clears
  two RHO state bytes and tail-calls 0x08283348.
- The three-layer split is now readable at every layer: LM state
  dispatch (`rho_state_dispatch`, 0x082CA248 — TBB over a state
  byte, 5 cases), L2CAP context update
  (`bt_l2cap_rho_update_context_internal`, 0x0827CBD8, logs
  `role:0x%x`), and per-profile RHO callbacks (HSP 0x0828D568,
  AVRCP 0x0829271C — both promotions held, see ledger notes).

### Connection manager / GAP

- The GAP LE event path is readable end to end:
  `bt_gap_le_event_callback` (0x08272E54, 2484 B) dispatches into
  the advertising/connection procedures; teardown runs
  `bt_gap_le_connection_destroy` (0x0827167C) → packet-list free
  (`bt_gap_le_destroy_packet_list`, 0x08274398) → destroy-internal
  (0x0827161C), and `gap_le_current_conn_clear` (0x082750E0)
  clears the stored current-connection pointers at GAP globals
  +0x1B4/+0x1BC.
- Nothing in the promoted CM/GAP set has the shape of an
  unconditional timed disconnect: the disconnect paths found are
  the ATCI `-DSC` command handler family (0x082016FC,
  0x0820145C) and the event-driven LE destroy chain above, both
  argument/event driven.

### AWS-MCE (bud link)

- The RHOS↔AWS coupling is a single query: 0x08295D64 (promotion
  held; staging body readable) reads the AWS global's partner
  bytes — +8, where **0x40 marks the AWS link up**, and +9 — and
  consults the channel table (id 0xD). The writer of the +8 byte
  is `aws_mce_partner_state_update` (0x082954DC), which stores
  the channel-lookup result there and sets the AWS context byte
  at +0x10 (context global 0x1424193C) for link types 0x34/0x38.
  So the RHOS retry gate at context+0x14 == 0x60 ultimately
  depends on whether the AWS channel lookup has succeeded.
- `aws_mce_role_scan` (0x082966B8) is the bridge from AWS role
  state into the HCI RHO machinery: on a matching peer record it
  calls `bt_hci_rho_release_rx_queue` directly — an AWS role
  change can therefore trigger an HCI RHO queue release without
  any host involvement, which is the shape the bug would need
  (it presents identically on iOS and Android).

### Profile connection sequencing

- Sink-service HFP: `hf_event_dispatch` (0x082115CC) switches on
  event ids 0x30000002–0x3000001D, and `sink_status_dispatch`
  (0x082512AC) includes the `Alert: Partner Detached the %s`
  path — a partner detach surfaces to the sink/profile layer as
  a status event, consistent with a role handover being visible
  to (and sequenced by) the profiles.
- `profile_state_dispatch` (0x08291F68) is an 8-case TBB over a
  profile state byte with bitfield updates to the connection
  flags byte at +0x40 — per-profile connect sequencing is state
  driven, with no timed disconnect visible in the promoted body.
