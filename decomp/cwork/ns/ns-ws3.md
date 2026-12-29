# NS WS3 — rewritten + custom code & builder audit, .CUSTOM v5 (S865)

Audit only. No source, package or ledger changed. All evidence fresh this run:
packages unpacked with the generation tree's own fota_pack (743bb2bd0),
Capstone 5.0.7 disassembly of the shipped bytes, sources read on the
generation tree. Worktree: ~/workspace/airreps/ns-ws3-wt, branch ns-ws3.

## Artefact identity (fresh)
- custom package sha256 2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee (matches brief)
- stock .10 sha256 47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615

## Population derivation (fresh diff, shipped CM4 vs stock CM4)
- DSP0: 0 diff ranges / 0 B. CM4: 806 ranges / 20,766 B. NVDM: 100 ranges /
  1,283 B (record-level: exactly 4 records, below). ROFS: 2,074 ranges /
  193,821 B (builder-level, below).
- Every CM4 diff range lies inside the merged change_set intervals of the
  generation build report (decomp/cwork/jv2/on-report.json, committed at
  743bb2bd0): 166 entries = 149 source-rust spans (sibling shard) + 17
  non-Rust entries (this shard). Two ranges (0x82d4964-995, 0x8365cec-cf6)
  straddle the seam between adjacent Rust spans (0x82d4914/0x82d4994 and
  0x8365c28/0x8365cf4); covered under merged-interval semantics, the same
  semantics the builder audit uses. Not findings.
- This shard's population: the 17 non-Rust CM4 entries (4 native-form
  functions, 1 module, 8 hook sites, 3 pointer sites, 1 data site) + the
  module's 41 ELF functions audited within the module record + 4 NVDM
  records + 2 NR-signature check records = 23 rows in ns-ws3-audit.csv.
  All read. No remainder.

## Verdicts
- clean: 2 (the two NR targets — byte-identical to stock, see below)
- divergence-with-coverage: 21 (every one maps to a recorded feature in
  the builder's CHANGES listing / catalogue; shipped code implements the
  recorded semantics and nothing beyond them — per-row evidence in CSV)
- FINDING: 0

## Per-function notes (native forms, fresh Capstone both sides)
- volume_swipe_prompts 0x824fe24: identical control flow to stock except
  up-mid prompt id 0x32 -> 0x2E (Slide_Up) and an equivalent request-block
  build (str/str in place of strd/strh; the 16 request bytes on the stack
  are identical). Max 0x34 / down 0x32 / min 0x33 unchanged.
- popup_is_enabled 0x825cdb4: only the NVKEY 0xFB03-absent path differs —
  caches 0 (ON) and returns 1; stock cached 1 and returned 0.
- popup_mode_is_conditional 0x825ce28: only the absent path's cached byte
  differs (0 vs stock 1); the call returns 0 in both.
- apple_mode_gate 0x8263b0c: shipped stub movs r0,#1; bx lr (4 B). The
  stock body remains after the stub as unreachable residue, byte-identical
  to stock from +4 (fresh diff confirms).
- Hooks (8): every shipped 4-byte site is a BL/B.W into the module span
  [0x822f300, 0x8231280); each target equals the ELF symbol named in
  targets.json (swipe read/getter trampolines, aacp hook trampoline,
  aacp_send_0031_hook, init_hook, aws_rx_trampoline, ble_adv_encrypt,
  write_info_rsp_hi). Trampoline displaced-instruction replay and resume
  addresses (0x825aa77, 0x825bae5) match trampoline.S.
- Pointers (3): 0x821e724 -> mp_gap_get_link_key|1; 0x83118d0 and
  0x8311950 -> mp_atci_stub|1. The two stock values pointed at the two
  stock functions the module slot supersedes (0x8230b68, 0x8230d84 in the
  build report's promoted_superseded_by_module).
- Data: 0x831788c "cc ultimate\0" -> "AirPods Pro\0", in place, 12 B span.

## Module record 0x822f300 (8,064 B) — MagicPairing
Sources read in full this run: magicpairing.c (1,038 lines), siv_crypto.c
(276), trampoline.S (88), airoha_targets.h, targets.json. 41 functions in
the generation build's module ELF (xor16, gf128_dbl, mp_memcpy/memset/
memcmp/is_all_zero, mp_aes128_ecb, aes128_cmac, s2v_no_ad (+large path
inlined), aes_ctr_siv, mp_aes_siv_encrypt/decrypt, mp_kdf1/2/3,
mp_derive_ble_rpa, mp_get_state, mp_save_nv, mp_send_aacp_keys,
mp_gen_nonzero_16, mp_rotate_ble_rpa, mp_send_cid30.part, mp_send_status,
mp_handle_msg1/msg3 (inlined into mp_l2cap_cid30_cb), mp_l2cap_cid30_cb,
mp_aacp_handle_ext, mp_aacp_send_0031_hook, mp_aws_rx_handle, mp_init_hook,
mp_write_info_rsp_hi, mp_gap_get_link_key, mp_swipe_host_tag,
mp_swipe_tracked_state, mp_swipe_read_hook, mp_swipe_getter_hook,
mp_ble_adv_encrypt, mp_atci_stub, mp_case_migrate,
mp_send_case_tone_config/volume.isra, rd_u32le, k_auth/k_enc data).
Shipped-byte spot proof (fresh): NVKEY 0xFC20 referenced 3x in the module
disassembly; "AMP1" record magic present; KDF constant strings
"bt_aessivauthent"/"bt_aessivencrypt" present in shipped bytes;
MP_DIAGNOSTICS absent (no "MPD1", no 0xFC21 reference, build defines no
MP_DIAGNOSTICS). Behaviour matches the recorded feature set exactly:
CID 0x0030 AES-SIV sessions with ratchet cap 64, P1-P6 accumulating
provisioning / scoped DeleteKeys / Ping+Ratchet answered / unknown opcode
INVALID_PARAMETERS, F3 full-clear identity rotation, F5 streaming S2V for
>80 B plaintexts, D3 case-tone 0x31/0x40 push+echo+legacy 12 3A bearer
(default enabled, volume 100, clamped), (S) swipe memory (stored level+1,
host tag seed 0x5A x31, Apple-vendor 0x004C gate, DeleteKeys clears it).
No behaviour beyond the recorded set found in source or shipped bytes.

Observation (prose only, not a finding): the (S) section header comment in
magicpairing.c says the read hook fires when the read "reports no record
(its abort code)", while the code (mp_swipe_read_hook) tracks only on
rc == 0 — the code matches the builder CHANGES text ("the hooked read
returning the stock function's 0 code"). Comment/code wording mismatch,
no behavioural effect.

## NR signature check (top-class risk, cleared)
NR's role-adoption fix targets 0x081fa540 (refresh, census 110 B) and
0x081fab14 (rhos_event_handler, census 672 B). Fresh byte compare over
both census spans: shipped == stock .10, byte for byte. The fix is NOT
in v5. Its branch (nr-fix) source was not read into this package.

## NVDM delta — the 4 records (fresh parse_records, checksums verified by parser)
- AB15/3901: "cc ultimate" -> "AirPods Pro" — Bluetooth device name copy 1.
- AB15/F202: "cc ultimate" -> "AirPods Pro" — name copy 2.
- AB15/F203: "cc ultimate" -> "AirPods Pro" — name copy 3.
- AB15/FC06: "V310.1.865.10" -> "V310.1.865.10.CUSTOM.v5" — firmware
  version record; must match header TLV 0x0013 (it does, both written
  from the same version_tag in the builder).
Source of the policy: decomp/src/data/nvdm-defaults.json. All other 316
records byte-identical to stock (record-set diff = exactly these 4).

## ROFS (builder-level, fresh)
27 entries differ from stock: 24 adopted ULTRA v1.7.0 chime contents
(all 28 adopted files hash-match adopted-ultra-v170.json provenance —
fresh check, 0 mismatches; 4 adopted files are byte-identical to stock),
our generated YFY_NT_Slide_Up.mp3 inserted (rid 0x010E, hash matches the
generated manifest), and en-US.bin/zh-TW.bin prompt tables regenerated
with the single 0x2E insertion (+4 B / +2 B; packaged tables byte-equal
build_prompt_tables() output re-run this run). No other ROFS content
diverges.

## Builder audit — scripts/build_custom_firmware.py @ 743bb2bd0
Every transformation applied to stock bytes, and its audited cause:
1. CM4 segment wholesale replacement with build_segment.py --baseline
   custom output (stock residue + promoted source + the 166-entry change
   set). Cause: change set audited above (149 Rust = sibling shard;
   17 non-Rust = this shard). Confinement re-checked in the builder and
   independently re-derived this run: 0 ranges outside merged intervals.
2. NVDM rewrite via nvdm_assemble.assemble_nvdm: only the records named
   in nvdm-defaults.json (3 name + FC06 version), per-record checksums
   recomputed. Cause: the 4 records above.
3. ROFS rebuild via rofs_build.build_rofs: adopted chime contents,
   regenerated prompt tables, Slide_Up insertion; entry records/order
   otherwise stock. Cause: ROFS section above.
4. DSP0: copied untouched (fresh diff: 0 B).
5. fota_pack.pack: LZMA1 compress + AES-CBC encrypt of the raw image;
   header edits limited to payload offset/length (0x106), TLV 0x0013
   version tag (0x112, 28 B), per-segment mover SHA-256s (0x16E), and
   the header SHA-256 (first 32 B). Header block otherwise the stock
   package's first 0x1000 bytes. Cause classes: version/identity +
   header/hash recomputation — no other header field is written.
6. Manifest (public/firmware/custom/manifest.json + src/lib copy):
   documentation output, not package bytes.
Negative checks: on-report flags did_apple_vendor = false and
fast_pair = false for this build — the DID one-byte correction and the
Fast Pair module are build inputs that are NOT enabled in v5, and the
CM4 confinement result leaves no room for either in the shipped bytes.
No transformation without an audited cause. No FINDING.

## Unread remainder
None. All 23 population rows read/audited this run. The 149 Rust spans
and the contained alternate (150th Rust entry) are the sibling shard's
population and are excluded here by brief, not skipped silently.
