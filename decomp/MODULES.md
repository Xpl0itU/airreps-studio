# Module map — S865 CM4 app decompilation

Which original module each function in the restructured source tree
(`src/`, `src/reference/decompiled/`) is attributed to, on what evidence, and with
what confidence. Produced by the Task Q restructure (2026-12-13);
the machine-readable form is `src/modules.json`, computed by
`tools/restructure.py` from the image, so the map is reproducible —
not hand-maintained. Per-function state remains in `ledger.json`;
naming confidence remains in `names.json` and follows STYLE.md.
This document is about *module attribution*, a separate axis from
naming confidence: a function can have a pattern-grade name and a
locality-grade module, and both grades travel with it.

## 1. Method and grades

Evidence available in the image, in descending strength:

1. **Independent records** — builder scripts and ground-truth tests
   that cite a function's address (the NVDM checksum), or the
   census `known` tier (the startup scatter helpers).
2. **Source-file path strings** — the image carries 118 original
   source-file path strings (Airoha SDK assert/`__FILE__` strings,
   e.g. `src/DM2L/LM/LM_RoleSwitch.c`). A word-scan for each string's
   address finds the census functions whose literal pools reference
   it: **551 anchor functions**. A tree function whose *own* literal
   pool references a path string is attributed to that file's
   module directly.
3. **Link-order locality** — the anchors are link-ordered: the DM2L
   sub-family anchors form clean consecutive spans (Command →
   Event → HCI → LL → LM → core), and LC anchors span one large
   region. A function between one sub-family's first anchor and the
   next sub-family's is attributed to the former. This is an
   *inference from layout*, graded as such — object files are
   contiguous in a link, but a span boundary is not a proof about
   any single function inside it.
4. **Caller evidence was measured and rejected as a primary
   signal.** Of the 453 mapped functions, 423 have callers in at
   most one anchor-attributed family — tiny leaves are mostly
   called from near home or not called at all (200 have no direct
   caller in traversed code) — and where caller and locality
   signals both existed they disagreed more often than they agreed
   (18 vs 9). Caller data is therefore recorded nowhere in the
   attribution; locality (signal 3) is strictly the function's own
   neighbourhood.

Grades used in `modules.json` and the tables below:

| Grade | Meaning |
|---|---|
| **known** | Independent evidence outside the function body (records/tests/census-known) |
| **evidence** | The function's own literal pool references an original source-file path string |
| **locality** | Link-order locality inside an anchor-bounded region (inference, marked) |
| **unassigned** | No module evidence; filed in an explicitly-marked address-band cluster file |

Result for the 454 mapped functions (441 byte-verified + the NVDM
C candidate + 12 decompiled-only views): **known 3, evidence 3,
locality 158, unassigned 290.** *(Task Y note, 2026-12-13: the
manifest has since grown to 1,000 functions — 999 byte-identical
plus the NVDM candidate — via the Task U/Y tranches, attributed by
the same `tools/restructure.py` rules at merge time; the tables
below describe the Task Q population and have not been re-rendered.
`src/modules.json` is the current map.)* The unassigned majority is the
honest state of the evidence: most of the app segment (everything
below ~0x0829B000 and the app's own code throughout) contains no
path strings at all — only the DM2L/LC controller components were
built with full assert paths — and tiny leaves carry no references
of their own. Unassigned functions are grouped by address band
purely for navigation; the grouping claims nothing.

## 2. Proven modules in the tree

### startup — `src/startup/` (5 functions)

The segment-start block (s865-app-map.md): the reset code, the
scatter-load table and its helpers, and the `__aeabi_dcmp*` runtime
family. `scatter_copy` (0x081CA180) and `scatter_zero` (0x081CA190)
are census-`known` [grade: known]; the three leaves at
0x081CA424–0x081CA468 sit in the same block [locality].
Files: `scatter_copy.S` (registered, byte-verified), `startup.S`
(the other four), `scatter_copy.c` (the C candidate — harness
target; byte-identical at no opt level, kept for the record), and
the Ghidra view `src/reference/decompiled/startup/081ca180.c`.

### nvdm — `src/nvdm/` (1 function)

`nvdm_cksum_section` (0x081E64C0) [known]: builder records cite the
address, and `tools/test_checksum_semantics.py` proves the C
reimplementation against all 320 real NVDM records. The module's
other members are not yet in the verified set — the leaves that
happen to sit near 0x081E64C0 have no NVDM evidence and were *not*
filed here. Format definitions: `src/include/nvdm.h`,
`src/include/nvkey.h`.

## 3. The DM2L / LC controller block (locality + 3 evidence)

The Bluetooth controller occupies the anchor-dense region from
0x0829B5FC to ~0x08365400. Anchor counts and spans (census
functions referencing each family's source files):

| Family (original path) | Anchors | Anchor span |
|---|---|---|
| src/DM2L/DM2L_Command | 9 | 0x0829B5FC–0x0829D71C |
| src/DM2L/DM2L_Event | 36 | 0x0829DC20–0x082A35FC |
| src/DM2L/HCI_CMD_EVT | 13 | 0x082A386C–0x082ABF4C |
| src/DM2L/HCI_VCMD_VEVT | 4 | 0x082ACEF0–0x082AE4FC |
| src/DM2L/LL | 95 | 0x082AEB40–0x082BB4FC |
| src/DM2L/LM | 172 | 0x082BB550–0x082CF38C |
| src/DM2L (core) | 47 | 0x082CFA3C–0x082D483C |
| src/LC (all sub-families) | 137 | 0x082D4D8C–0x083653F0 |

DM2L sub-family spans are consecutive and barely overlap, so tree
functions inside them are filed per sub-family
(`src/bt/dm2l/<sub>.S`) [locality]. LC sub-family anchors
(bb/link/sched/tsvr/frame) interleave across the whole LC span, so
LC members are attributed to LC as a whole and filed in
address-band files (`src/bt/lc/lc_<band>.S`) [locality] — no
sub-family claim is made for them.

Three tree functions carry grade **evidence** (own literal pool →
path string): 0x082BA7FC → `src/DM2L/LL/LL_ISO.c`,
0x082C5A2C → `src/DM2L/LM/LM_Security.c`,
0x082D483C → `src/DM2L/DM2L_Aws.c`. All three agree with the
locality attribution of their neighbourhoods — a useful spot-check
of the span method.

## 4. Census-level modules with no verified members yet

These original modules are proven to exist in the image by their
path strings and anchor functions, but no byte-verified or
decompiled function has been attributed to them yet. Future
tranches file into them as evidence lands:

| Module (original path) | Anchors | Anchor span | Notes |
|---|---|---|---|
| src/bt_os_manager | 16 | 0x08298AC8–0x0834730C | anchors interleave widely (shared OS/memory services) |
| src/HW_ll_lc.c | 11 | 0x082986D4–0x08346620 | interleaved like bt_os_manager |
| kernel syslog (syslog_version_2_variant.c) | 11 | 0x08266A58–0x08346294 | the log plumbing; referenced from everywhere |
| middleware anc_control.c | 3 | 0x082F97B0–0x082FC8C0 | CM4-side ANC control island inside the LC span; **no tree function falls inside it** |
| kernel swla.c | 2 | 0x0826B8AC–0x0834634C | software logic analyser |
| driver version_code.c | 1 | 0x08266A08 | build version stamping |
| middleware hfp (bt_hfp_at_parser.c) | 1 | 0x0828937C | HFP AT parser |

The four high-interest subsystems from the double-connection work
(`tags-high-interest.json`: BT connection manager, RHO/role-switch,
AWS-MCE, profile sequencing — string-cluster attributions at census
level) cross-cut these modules. Only one tagged function is in the
verified set: 0x08291A60 (profile sequencing), filed under
unassigned — the tags say *what it participates in*, not which
object file it came from, and the map does not conflate the two.

## 5. Tree layout

```
src/
  include/            recovered shared headers (see §6)
  modules.json        manifest: addr -> file, symbol, module, grade, basis
  startup/            startup.S, scatter_copy.S, scatter_copy.c
  nvdm/               nvdm_cksum.c
  bt/dm2l/            dm2l_event.S, hci_cmd_evt.S, hci_vcmd_vevt.S,
                      ll.S, lm.S, dm2l_core.S   (dm2l_command: 0 members yet)
  bt/lc/              lc_082d.S … lc_0836.S (address-band files)
  unassigned/         cluster_<band>.S (address-band files, explicitly unassigned)
src/reference/decompiled/
  startup/ nvdm/(—) bt/dm2l/ bt/lc/ unassigned/   (same module split)
```

`tools/pipeline.py` resolves every candidate through
`src/modules.json`; each asm function keeps its own
`.text.func_<addr>` section inside its module file, so the
per-function byte-compare is exactly the pre-restructure check.
New tranches land in the module file for their attribution (or a
new cluster file), with a manifest entry — see STYLE.md.

## 6. Recovered headers (src/include/)

Definitions shared across functions, each citing its evidence in
its own header comment:

| Header | Contents | Evidence |
|---|---|---|
| `nvdm.h` | NVDM record sections + `nvdm_cksum_section` prototype | builder ground truth, 320/320 test |
| `nvkey.h` | NVKEY ids (name/serial/model/version/PEQ/MagicPairing) | docs/firmware-analysis.md, ULTRA catalogue |
| `race.h` | RACE frame layout, relay + FOTA page commands | docs/firmware-analysis.md §5, app map (CRC-8 identity) |
| `ccni.h` | CCNI bases, payload window, callback table, channel facts | dsp-emu/docs/cm4-dsp-boundary-cm4side.md (proven) |
| `magicpairing.h` | NVKEY 0xFC20 record layout, AACP opcodes 0x0030–0x0032 | docs/icloud-connect-analysis.md §2.1/§2.2 |
| `regs.inc` | Assembler equates (SCB, CCNI, chip-config) | app map + boundary spec |

Asm leaves may use `regs.inc` equates where a body references one
of these addresses (equates emit no bytes). The current 441-leaf
set contains no literal-pool loads — that class was excluded from
the tranche — so no current leaf body references them; the equates
stand ready for the tranches that do. No struct layout is defined
for the anonymous structs the Ghidra views access by offset (e.g.
the +0x04/+0x08/+0x0C/+0x10/+0x18 block of
`struct_init_fields__08235c6c`): only one function touches each, so
there is no *shared* layout to recover yet, and inventing named
fields would outrun the evidence. Offsets themselves are recorded
in the function bodies and headers.

## 7. Member tables

Generated from `src/modules.json` + `names.json`. Full per-function
rows for the small modules; per-file summaries for the band-filed
modules (every member is listed in `modules.json`).

### startup / nvdm / bt-dm2l (full member lists)

| Address | Name | Grade | File |
|---|---|---|---|
| 0x081CA180 | scatter_copy | known | startup/scatter_copy.S |
| 0x081CA190 | scatter_zero | known | startup/startup.S |
| 0x081CA424 | leaf_teq_itt_mov_bx__081ca424 | locality | startup/startup.S |
| 0x081CA444 | leaf_teq_itt_mov_bx__081ca444 | locality | startup/startup.S |
| 0x081CA468 | leaf_lsls_asr_rrx_lsl__081ca468 | locality | startup/startup.S |
| 0x081E64C0 | — | known | nvdm/nvdm_cksum.c |
| 0x082A35E4 | word_copy_loop__082a35e4 | locality | bt/dm2l/dm2l_event.S |
| 0x082A3794 | ret_const_0__082a3794 | locality | bt/dm2l/dm2l_event.S |
| 0x082A8124 | leaf_ldr_ldr_orrs_ldr__082a8124 | locality | bt/dm2l/hci_cmd_evt.S |
| 0x082ABD52 | leaf_push_mov_movs_strh__082abd52 | locality | bt/dm2l/hci_cmd_evt.S |
| 0x082ABD62 | arith_adds_r0_imm0xe__082abd62 | locality | bt/dm2l/hci_cmd_evt.S |
| 0x082AC82C | ret_const_1__082ac82c | locality | bt/dm2l/hci_cmd_evt.S |
| 0x082AEAC8 | scan_loop__082aeac8 | locality | bt/dm2l/hci_vcmd_vevt.S |
| 0x082B02D4 | scan_loop__082b02d4 | locality | bt/dm2l/ll.S |
| 0x082B4748 | word_copy_loop__082b4748 | locality | bt/dm2l/ll.S |
| 0x082B5480 | leaf_ldrh_add_ldrh_strh__082b5480 | locality | bt/dm2l/ll.S |
| 0x082B5F34 | scan_loop__082b5f34 | locality | bt/dm2l/ll.S |
| 0x082B7C30 | leaf_push_ldrd_ldrb_subs__082b7c30 | locality | bt/dm2l/ll.S |
| 0x082B9878 | leaf_cmn_b_cmp_b__082b9878 | locality | bt/dm2l/ll.S |
| 0x082BB808 | field8_load_r0_off0x2e0__082bb808 | locality | bt/dm2l/lm.S |
| 0x082C076A | leaf_movs_pop__082c076a | locality | bt/dm2l/lm.S |
| 0x082C0BAA | leaf_movs_pop__082c0baa | locality | bt/dm2l/lm.S |
| 0x082C376C | word_copy_loop__082c376c | locality | bt/dm2l/lm.S |
| 0x082CC06C | leaf_ldr_cbz_ldr_subs__082cc06c | locality | bt/dm2l/lm.S |
| 0x082CC2B8 | leaf_ldr_cbz_ldrb_cmp__082cc2b8 | locality | bt/dm2l/lm.S |
| 0x082CF654 | arith_adds_r0_imm0x1c__082cf654 | locality | bt/dm2l/lm.S |
| 0x082CF6EC | leaf_subs_eor_ubfx_bx__082cf6ec | locality | bt/dm2l/lm.S |
| 0x082D259E | leaf_ldrh_add_ldrb_cbnz__082d259e | locality | bt/dm2l/dm2l_core.S |
| 0x082D2604 | scan_loop__082d2604 | locality | bt/dm2l/dm2l_core.S |
| 0x082D2E0C | struct_init_fields__082d2e0c | locality | bt/dm2l/dm2l_core.S |
| 0x082D2F80 | scan_loop__082d2f80 | locality | bt/dm2l/dm2l_core.S |
| 0x082D3114 | leaf_push_strb_ldrb_strb__082d3114 | locality | bt/dm2l/dm2l_core.S |
| 0x082D3134 | struct_init_fields__082d3134 | locality | bt/dm2l/dm2l_core.S |
| 0x082D32A0 | scan_loop__082d32a0 | locality | bt/dm2l/dm2l_core.S |
| 0x082D3A9C | ret_const_0__082d3a9c | locality | bt/dm2l/dm2l_core.S |
| 0x082D3AA0 | ret_const_0__082d3aa0 | locality | bt/dm2l/dm2l_core.S |
| 0x082D3AA4 | field8_store_off4__082d3aa4 | locality | bt/dm2l/dm2l_core.S |
| 0x082D3DF0 | scan_loop__082d3df0 | locality | bt/dm2l/dm2l_core.S |
| 0x082D4834 | leaf_push_lsls_push_lsls__082d4834 | locality | bt/dm2l/dm2l_core.S |
| 0x082D4838 | leaf_push_lsls_push_lsls__082d4838 | locality | bt/dm2l/dm2l_core.S |
| 0x082D483C | leaf_push_lsls__082d483c | evidence | bt/dm2l/dm2l_core.S |
| 0x082BA7FC | check_with_log__082ba7fc | evidence | src/reference/decompiled/bt/dm2l/082ba7fc.c — readable-C view |
| 0x082C5A2C | byte_opcode_dispatch__082c5a2c | evidence | src/reference/decompiled/bt/dm2l/082c5a2c.c — readable-C view |

### bt/lc (per-file summary)

| File | Members | Address range |
|---|---|---|
| bt/lc/lc_082d.S | 4 | 0x082D5124 – 0x082D7C08 |
| bt/lc/lc_082e.S | 14 | 0x082E4706 – 0x082EE9D8 |
| bt/lc/lc_082f.S | 1 | 0x082F7846 – 0x082F7846 |
| bt/lc/lc_0830.S | 24 | 0x08302B78 – 0x0830F7A4 |
| bt/lc/lc_0831.S | 14 | 0x083101F6 – 0x0831F040 |
| bt/lc/lc_0832.S | 10 | 0x08320BAE – 0x0832F6C0 |
| bt/lc/lc_0833.S | 9 | 0x08330A98 – 0x0833EDD2 |
| bt/lc/lc_0834.S | 28 | 0x08340384 – 0x0834FAEE |
| bt/lc/lc_0835.S | 3 | 0x0835B028 – 0x0835EAB4 |
| bt/lc/lc_0836.S | 10 | 0x083611D8 – 0x083653DC |
| src/reference/decompiled/bt/lc/082eb220.c | 1 | 0x082EB220 – 0x082EB220 |
| src/reference/decompiled/bt/lc/08313788.c | 1 | 0x08313788 – 0x08313788 |
| src/reference/decompiled/bt/lc/083138f8.c | 1 | 0x083138F8 – 0x083138F8 |
| src/reference/decompiled/bt/lc/0832954e.c | 1 | 0x0832954E – 0x0832954E |

### unassigned (per-file summary)

| File | Members | Address range |
|---|---|---|
| src/reference/decompiled/unassigned/081d6d98.c | 1 | 0x081D6D98 – 0x081D6D98 |
| src/reference/decompiled/unassigned/081e46cc.c | 1 | 0x081E46CC – 0x081E46CC |
| src/reference/decompiled/unassigned/0820bc84.c | 1 | 0x0820BC84 – 0x0820BC84 |
| src/reference/decompiled/unassigned/0821643c.c | 1 | 0x0821643C – 0x0821643C |
| src/reference/decompiled/unassigned/08245650.c | 1 | 0x08245650 – 0x08245650 |
| src/reference/decompiled/unassigned/08283a08.c | 1 | 0x08283A08 – 0x08283A08 |
| unassigned/cluster_081c8000.S | 17 | 0x081CAD0C – 0x081CEE8C |
| unassigned/cluster_081d0000.S | 3 | 0x081D035C – 0x081D4BB8 |
| unassigned/cluster_081d8000.S | 7 | 0x081DA740 – 0x081DF5CE |
| unassigned/cluster_081e0000.S | 19 | 0x081E309C – 0x081E68E0 |
| unassigned/cluster_081e8000.S | 15 | 0x081E934C – 0x081ED06A |
| unassigned/cluster_081f0000.S | 4 | 0x081F4E84 – 0x081F70B0 |
| unassigned/cluster_081f8000.S | 17 | 0x081F99AE – 0x081FEBF0 |
| unassigned/cluster_08200000.S | 6 | 0x0820265C – 0x082060EC |
| unassigned/cluster_08208000.S | 3 | 0x0820C1AE – 0x0820E5F0 |
| unassigned/cluster_08210000.S | 2 | 0x0821338C – 0x08217088 |
| unassigned/cluster_08218000.S | 2 | 0x082184F8 – 0x08218500 |
| unassigned/cluster_08228000.S | 2 | 0x0822B4A8 – 0x0822E704 |
| unassigned/cluster_08230000.S | 30 | 0x08230B68 – 0x08236922 |
| unassigned/cluster_08238000.S | 12 | 0x08238184 – 0x0823FCB2 |
| unassigned/cluster_08240000.S | 9 | 0x082423F8 – 0x08246F7C |
| unassigned/cluster_08248000.S | 3 | 0x08249F20 – 0x0824EF98 |
| unassigned/cluster_08250000.S | 8 | 0x082505AC – 0x08255758 |
| unassigned/cluster_08258000.S | 3 | 0x08258F30 – 0x0825C4BC |
| unassigned/cluster_08260000.S | 12 | 0x08260404 – 0x08267054 |
| unassigned/cluster_08268000.S | 7 | 0x0826B9CC – 0x0826E90C |
| unassigned/cluster_08270000.S | 6 | 0x08271178 – 0x08275394 |
| unassigned/cluster_08278000.S | 11 | 0x0827898C – 0x0827C8B0 |
| unassigned/cluster_08280000.S | 29 | 0x0828196C – 0x08287C7E |
| unassigned/cluster_08288000.S | 11 | 0x0828A434 – 0x0828F14E |
| unassigned/cluster_08290000.S | 41 | 0x08290F44 – 0x08297EB0 |
| unassigned/cluster_08298000.S | 4 | 0x08298D5A – 0x0829B5DE |
| unassigned/cluster_08360000.S | 1 | 0x08365890 – 0x08365890 |

