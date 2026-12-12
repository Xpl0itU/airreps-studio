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
