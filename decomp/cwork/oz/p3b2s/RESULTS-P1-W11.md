# RESULTS-P1-W11 — Step 5: PB module placement (teardown_log + aacp_caps) into the v10 line

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Drivers and
evidence in `decomp/cwork/oz/p3b2s/p1w11/`. The maintainer
approved this exact content 2027-01-02 11:22 CET ("commit the
v10 artefacts and run the acceptance + Step 5"); the v10
acceptance re-run (RESULTS-P1-W10, all 11 legs PASS on sha256
86b8de68…) is the prerequisite and is met. Nothing published,
nothing flashed. The accepted v10 package and its population
record are untouched (re-verified this run: package sha256
86b8de6875b72662fbb44c6f29af24c1954077b879c39e0acdaace4e229618a4,
segment-w9 sha256 5e09b923…).

## 0. Headline dispositions

| module | disposition |
|---|---|
| teardown_log | **PLACED-INERT (named partial)** — linked at its cave with boundary externs bound to the real stock addresses; NOT bound-live. Blocker in §3. |
| aacp_caps | **PLACED-INERT by design** — flag default reproduces the stock advertised set; the blob replay site is unconverted, so the evaluated set cannot reach the wire (PB's own finding, recon §6 / RESULTS-PB §3). |

No stub binding was faked for either module.

## 1. Slot allocations (measured, not estimated)

Both modules were compiled from the PB sources imported
verbatim into this branch (`decomp/src/rust/teardown_log.rs`
sha256 4f0ef6ef…, `decomp/src/rust/aacp_caps.rs` sha256
5cb2086e… — byte-identical to pb-tranche1 @ 60008687e, verified
by sha256 this run) and linked at their allocated addresses
with PB-B2's recorded rustc recipe (`build_modules.py`).
Allocation site: free extension tail of the v10 segment —
the highest relocated cave in v10 ends at 0x8393F62; both
regions verified 0xFF in segment-w9 and outside the v10 change
set before writing.

| module | slot (flash) | reserved span | compiled bytes (measured) | binary sha256 | entry |
|---|---|---|---|---|---|
| teardown_log | 0x08394000 | 0x400 (1,024 B) | 1,016 | 0bb2b0a561d528cc5db6f45899039bb7fe65ad1c70764fd5042fc4d917472532 | `pb_log_teardown` @ slot base; PB_STATE (bss) at 0x083943F8, inside the reserved span, not emitted in the binary (NOBITS) |
| aacp_caps | 0x08394400 | 0x100 (256 B) | 236 | 922f358dece84ba6bd5fcd58e65ff1e94fa1f87ca25c11c35f7ab4bfe5ced3f1 | `mp_pb_caps_advertised` @ base+8 |

teardown_log's boundary externs are bound in its link script
to the real S865 stock addresses (Thumb bit set, PB-B2's
bindings): `pb_syslog` = 0x081FC311 (stock syslog logger
0x081FC310), `pb_nvkey_write` = 0x081E640D (stock NVKEY write
0x081E640C). aacp_caps is pure (no externs). Its C-ABI entry is
PB-B3's `mp_pb_caps_advertised` body verbatim, carried as
build glue (`p1w11/aacp_entry.rs`) because the v10 line's
MagicPairing module is the C-source build, so the entry cannot
ride inside it here; the aacp_caps module source is unmodified.

## 2. The Step-5 artefact

| artefact | sha256 | bytes |
|---|---|---|
| `p1w11/V310.1.865.10_custom_fota_v10pb.bin` | aec3f13f71458d97e9475f7dbc5bafe647f98a0a184c3f03458a4a81930e3e5a | 1,671,168 |
| `p1w11/segment-w11.bin` (packaged CM4 segment) | fd9b351e48c6fcf73406f74cb2270a6421d368c0cf7b55ef5093846126b0542f | 2,030,920 |

segment-w11 = segment-w9 with only the two module binaries
written at their slots. Packing is pack_w9.py's route verbatim
with the FC06 tag `V310.1.865.10.CUSTOM.v10pb` (26 B + NUL =
27 ≤ 28 budget); round-trip unpack == raw asserted in the
pack driver (`pack-leg-w11.json`). This is a NEW working
package, distinct from the accepted v10; the v10 population
record (573 placed) is unchanged and does not claim these
modules.

## 3. Binding disposition — teardown_log: NOT bound-live (blocker, minimized)

All ten PB call-site records (0x081FAB14, 0x081FA608,
0x081FA390, 0x082954DC, 0x082966B8, 0x08295A78, 0x08296038,
0x0829552C, 0x0829548C, 0x08344E98) ship as **stock bytes** in
v10 — none is in placed-w9.json (checked per record this run).
Binding `pb_log_teardown` live therefore means placing one or
more of those records in a form compiled with the module call
inserted mid-body. The chain cannot adjudicate such a record:
a call to a new module entry with no stock address is not an
adjudicable binding (PB §2: records 0x082954DC / 0x082966B8
already lose C-leg fn_diff adjudication for exactly this
reason). Shipping those records unadjudicated would break
this line's admission standard, so they were not shipped.

- Named blocker: the chain module-entry binding extension
  (PB §6 remainder) — fn_diff must learn to adjudicate a
  record whose body calls a programme-module entry at a
  declared slot.
- What unblocks it: that chain extension, then a placement
  tranche compiling the ten records (C twins with the PB
  calls; the two records with Rust ports likewise), gating
  each, and placing them (in-span or relocated) with the
  calls bound to 0x08394001 (`pb_log_teardown` | Thumb).
- Second named inert reason, independent of the first: the
  module's PB_STATE is a bss static; in this placement it
  sits at a flash address (0x083943F8), so the registry/wake
  paths must not execute until a binding tranche also gives
  the module RAM state. The syslog formatter path itself is
  stateless.
- What IS live-shaped: the module is linked at its final
  address with its real boundary addresses resolved — a
  future binding tranche changes only the call sites, not
  the module.

## 4. Binding disposition — aacp_caps: placed-inert by design

Per PB §6 / RESULTS-PB §3 and this task's own terms: the
0x0002 blob replay site is unconverted stock code, so no
shipped-form site exists to bind `mp_pb_caps_advertised` to.
The module ships with its default flags
(FLAGS_DEFAULT = stock advertised set exactly;
TRIM_TO_SERVICED bit 2 default OFF — the maintainer flag
item from RESULTS-PB §5.1, unchanged). It is inert, and the
reason is the unconverted replay site, not a missing slot.
Unblock: a conversion tranche for the AACP blob replay site,
after which the evaluated set can replace the replay under
the flags.

## 5. Mini-leg results (on the Step-5 artefact's shipped bytes)

Drivers: `p1w11/w11_check.py`, `p1w11/w11_boot.py` (W10's
drivers adapted by artefact substitution), output
`p1w11/w11-check.json`, `p1w11/w11-boot.json`.

| leg | verdict | evidence |
|---|---|---|
| PRESENCE | **PASS** | Both module binaries present verbatim at their slots in the freshly unpacked packaged segment (2/2); packaged segment byte-identical to segment-w11.bin. |
| CONFINEMENT | **PASS** | Vs stock .10 segment, change set = report-w9 change set + the two module spans: common-length diff 21,596 B in / 0 out; extension tail 115,294 non-0xFF B in / 0 out. Total **136,890 diff bytes, 0 outside** (= v10's 135,645 + 1,245 module bytes). |
| BOOT (mapped, re-pinned) | **PASS** | Stock re-run reproduces the pin field-for-field (cycle 37,198,443, {exc 6, addr 0xFFFFFFF1, pc 0x08267E62}). Step-5 artefact reaches the **same endpoint class**: budget stop, single fault {**cycle 37,244,039**, exc 6, addr 0xFFFFFFF1, pc 0x08267E62}, ipsr 6, sp 0x14240e90. Fault cycle is +57 vs v10's 37,243,982 (cycle is not part of the re-pinned identity; no module code executes on the boot path and no new fault class appears). |
| BINDIFF vs v10 | **PASS** | Segment diff vs the v10 segment: **1,245 bytes, all inside the two module spans, 0 unattributed**. Package-level differences are the packer's own structures (header SHA-256 / length / mover TLV) plus the FC06 tag sector — the same named classes as W10 leg 9. Raw image lengths equal (3,054,920 B both). |
| HARNESS — teardown_log | **PASS (module form)** | PB-B2 Unicorn battery re-run fresh this run against the imported source (sha-identical to PB's): `checks: 72, failures: 0` / `RESULT: all checks passed` (work dir `p1w11/harness-b2/`). The battery links the module standalone at base 0 with stubbed boundary externs; it does NOT execute the placed cave-linked form, and no placed-form execution is claimed. |
| HARNESS — aacp_caps | **PASS (module form)** | PB-B3 battery recompiled fresh + independent reference check re-run: `checks=49 fails=0` (`p1w11/caps_battery_w11.out`). Same scope note: module form, not the placed bytes executed in situ. |

Daemon note: no fn_diff / adjudication leg exists in this
mini-leg and none was run. For the record, oz-wt's local
`target-blood` binary md5s 3244bc5e… (the retired OJ pin),
not the production e906c9c621c55534af184225483eb8ea; nothing
in this leg was decided by any daemon.

## 6. Overall

**Step 5: PLACED, BINDING PARTIAL — named, not papered over.**
Both PB modules sit at measured slots in a new v10+PB working
package that passes confinement, boot endpoint class,
presence and bindiff attribution. Neither module is live:
aacp_caps is inert by design (unconverted replay site, flag
default OFF = stock set); teardown_log is inert because its
call-site records ship stock in v10 and binding them first
requires the chain module-entry binding extension (PB §6) —
that extension, plus a RAM-state assignment for PB_STATE, is
the exact remaining work, in that order. Hardware behaviour
unproven, as for every generation on this line; nothing here
is a flash recommendation.

Token-savers: rtk 13 calls, ctx 0 calls
