# RESULTS-PF-P1 — Phase 1 index: thorough analysis of the 9B47 material (case system, bud open legs, IM4M, bud↔case pair)

Date: 2026-12-31. Static analysis only; nothing executed from the archives, nothing uploaded, nothing flashed, no ledger/package change. Phase 0 (RESULTS-PF-P0.md) proved both new archives are build 9B47 = the corpus build, so Phase 1 ran as the charter's same-build branch: depth on the case system and on PA's named open legs, not a build delta. Task PE's RTKit reference (branch `pe-rtkit`) was adopted; PE's bounds are cited in the SPECs, not re-derived.

## Deliverables

| File | Shard | Commit |
|---|---|---|
| `SPEC-case-system.md` | Worker A — the case firmware as a system (CTAB/BAPP/STFW) | `23bb2908e` |
| `SPEC-im4m.md` | Worker B — IM4M tail decode (the new material's only byte-level novelty) | `a44e27837` |
| `SPEC-bud-openlegs.md` | Worker B — PA open legs, deeper pass | `a44e27837` |
| `SPEC-bud-case-pair.md` | Worker C — bud↔case interaction as a pair | `a43b62206` |

Scratch: `~/workspace/airreps/pf-scratch/p1a/` (CTAB work), `p1b/` (IM4M + open legs), `p1c/` (pair strings/xrefs).

## Headline results

### IM4M — Phase 0's UNIDENTIFIED item is closed [PROVEN]
The entire zip1↔zip2 difference is **one manifest property plus its consequential re-signing**: the global MANB property `srvn` (OCTET STRING, 20 B, FTAB tail offset 198) differs, and the 384 B manifest signature differs because it signs the MANB (both signatures RSA-verify against their own bundle's certificate over their own MANB — both valid). 20 + 383 = Phase 0's 403 B, fully accounted. All other global properties and all 10 component entries are identical; the certificate is byte-identical; segment digests (DGST = SHA-384) verify for 8/10 segments, the 2 non-matches being structural and identical across bundles. `srvn` is payload-independent and appears exactly twice per UARP (FTAB + CTAB, byte-equal within a bundle): a per-bundle signing value — characterised as a signing-instance nonce/personalisation token, **inferred**. No board or asset property differs. The CTAB-side signature identification is **inferred** (position/size/pattern); CTAB's encoding blocks a full DER walk there.

### CTAB structure — the named blocker is partially broken [PROVEN model, partial decode]
CTAB is a plain FTAB-format bundle stored under a **substring-deduplication packing**: previously-seen byte substrings are deleted from the stored stream and represented by token blobs interleaved in the stream; table offsets/lengths refer to the unpacked layout. The segment map is recovered (SPEC-case-system §1.4) because surviving literal table values are legible and cross-validate. Ruled out by direct test: raw LZVN (faithful reimplementation, all start offsets), LZ4, zstd, LZFSE, zlib. **Still blocked: the exact token-blob format** — a full mechanical unpack is not yet possible (§1.5 states precisely where). Corrections to prior work: BAPP/STFW bodies are plaintext, not encoded (only CTAB is packed); STFW is a full RTKit application image for the case processor, and BAPP is the RTKit BootApp (bootloader/update agent).

### Case system (SPEC-case-system §2)
Component roles, charging/power management, pairing/Find My case-side implementation, case-side update mechanics, and case communication endpoints are specified from strings/headers/xrefs with per-claim evidence grades. Details in the SPEC; Phase 2 draws the transfer candidates from it.

### Bud open legs (SPEC-bud-openlegs)
- **Watchdog [decoded]:** checker/armer at rkof 0x247f8; the complete call-site constant set is {16,000,000 / 4,000,000 / 1,000,000} — per-client periods (units **inferred** µs → 16 s / 4 s / 1 s), not one global period. rkof-level consequence is log-only; the kernel-level consequence is blocked precisely (rkos's own wrapper at 0x5f98 has no direct BL or pointer to it anywhere in rkos — exhaustive scan).
- **ULLA wait-resp timeout [sharper]:** log site decoded; the logged `isPrimary` is a computed boolean from two records, not a raw field; post-timeout target state narrowed to the dispatch region 0x32710+, not yet named.
- **DSP/sbd numeric thresholds [still blocked, sharper]:** aligned float32 scan of sbd1 shows an encoded-data signature (5,167 distinct plausible values, histogram-like frequencies) — non-diagnostic. The missing step is a decoder for the sbd/CTAB-family encoding; no Ghidra loader exists for it.
- **APMU [format superseded, internals still blocked]:** PA's "unidentified core format" is resolved — a plain Cortex-M RAM image (VA = 0x20000000+offset, CRT decoded: BSS memset range, memcpy helper, SysTick write). Internal states remain blocked on the unlabelled high-entropy tables; extraction needs the rkof↔APMU mailbox protocol first.
- **Ghidra retry [reported either way, as chartered]:** 3 timeboxed attempts; no `java` on PATH (JDK 21 located under decomp-tools), then `Script not found: Decompile` aborts pre-analysis. No PF claim depends on Ghidra output; all findings are Capstone/string/xref-based.

### Bud↔case pair (SPEC-bud-case-pair)
- **Channel [PROVEN, upgraded vs prior work]:** B2P over UART is present on the Pro 3 **bud itself** (rkof `b2p_uart` 0x250be1, full session-gated, queued, fail-closed engine error surface), not only Gen 3; same strings case-side in CTAB and STFW. Proven message families include `CaseReq{UNDOCK,DOCK,DOCK_D,SHUTDOWN}` (case→bud), LED state and battery sync (case→bud), update offer (bud→case), `caseLRTAB` exchange. **The case originates requests — it is a peer, not a peripheral.** Numeric B2P command ids remain UNKNOWN (named only in Gen 3) and were not invented.
- **Update flow [PROVEN hop-by-hop]:** host→bud only (one shared restore identity); the bud is a UARP *controller* offering onward; the case accepts via STFW offer machinery with a **deny path**, readiness gated on charge + lid state, and offer-vs-current-vs-pending version comparison. BAPP dual-bank metadata/selection/bootloop/invalidation strings prove rollback = previous-bank fallback. Cross-build deny policy UNKNOWN.
- **Pairing/Find My [PROVEN]:** the case runs its own pairing FSM in STFW, owns button/gesture triggers, advertises Find My alone (`case_only_adv_s`), holds its own iCloud ID and serial. Coupling is checked on both sides. Swap *detection* proven; swap *policy* UNKNOWN.
- **Power/charging [PROVEN]:** the case measures (per-bud charge state; `ggSoC` gauge vs `uiSoC` reported), negotiates a boost rail to the buds, and identifies its own charge source incl. puck-ID machinery; the bud relays battery to the host (AACP component 0x08 — there is no case AACP). Lid = ST interrupt → LidFSM → B2P → bud `CASE_LID_OPEN`. The STFW case-tone enum (`find|track|low_batt|pairs|pairc|pwr|miss|err|factory|uf|dt`, gain −80..0) is the case-side counterpart of the bud's `caseTone`/`caseVol`.
- **Joint-only:** STFW shadows the buds' link world-model (`S0/S1` status words); update readiness is a three-party gated condition; case crashlog/telemetry maps ship inside the bud asset and flow out via the bud (PE endpoint bounds cross-referenced; B2P kept distinct from the RTKit fabric).

## What Phase 1 did not do
No delta analysis (no new build exists to delta against). No CTAB full unpack (token-blob format unreversed). No sbd threshold extraction (same encoding family blocks it). No numeric B2P ids, no ULLA post-timeout state name, no kernel watchdog consequence, no APMU internal states — each is left as a named, evidence-bounded open item in its SPEC, not filled in.
