# RESULTS-PD — Task PD: disposition of the PA-1 duplication

Date: 2026-12-31. Coordinator PD. Branch `pd-consolidation`
(off `pb-tranche1` 60008687e; PB's pushed history NOT rewritten —
the correction lands as new commits on top). Worktree
~/workspace/airreps/pd-wt. Scope: Task PB's PA-1 + PA-13 only.
PA-2/PA-15 and PA-10 are untouched, exactly as PB landed them.
No package built, no ledger standing changed, nothing flashed.

Commits: 009180d8f (Phase A: STATE-PD), e4a7a8364 (Phase B:
retirement), this commit (Phase C: gates + this report).

## 1. The finding

The maintainer (2026-12-31 23:19 CET): "But the anc tuning deltas
are already a thing in the studio". Verified against the tree the
same evening. The Studio already ships ANC tuning on origin/main,
pre-PB: `src/lib/dspControls.ts` — "Calibration-safe live RACE
DSP & Pro Controls" — stock NVKEY **0xE1E0** (12 bytes; ANC and
PassThru user gains as s16 LE in 0.01 dB at bytes 4..7), live
apply via the stock RACE **0x0E06 subcmd 0x0F**, bounds
`ANC_GAIN_BOUNDS` anc −6..+3 dB / passthru −6..+6 dB, with
parse/encode/clamp helpers, a layout guard
(`isAb157xAncStatusLayout`), and dual-bud write with read-back
verification (`writeNvkeyDualAndVerify`). Surfaced in the UI as
the **FineLevel** card (`src/controls/tigerBuilderExpert.tsx`,
mounted in `src/controls/yfy.tsx`, tech "NVKEY 0xE1E0") and also
consumed by `src/lib/settingsBackup.ts` (backup/restore). It
works on stock and ULTRA firmware today; no custom firmware is
involved. PB built a parallel system next to it — new NVKEY
slots 0xFC23..0xFC26, a new firmware module, a new Studio editor
mounted as the card directly beneath FineLevel in yfy.tsx.

## 2. Component-by-component audit

| PB PA-1/PA-13 component | Incumbent evidence | Class | Disposition |
|---|---|---|---|
| Versioned 16-byte record format (magic, layout/content versions, NVDM checksum) | Stock 0xE1E0 already persists both gains firmware-natively; host-side layout guard rejects foreign layouts before any write (dspControls `readExistingForWrite` / `isAb157xAncStatusLayout`) | DUPLICATED | Retired |
| Four slots 0xFC23..0xFC26 + `NVKEY_ANC_DELTA_*` defines | The module's own scan takes the first valid enabled record — one effective value, no profile/mode selection (NOTES-B1 §3: no mode selector reaches the apply sites). Four storage locations ≠ four profiles | DUPLICATED | Retired (ids unallocated again) |
| Firmware module `decomp/src/rust/anc_delta.rs` (apply + clamps) | The gains it adjusts are the stock gains, at the stock apply path of the very RACE command dspControls drives (INTEGRATION-MAP §3: parser 0x0824D820 → apply 0x0824D420 → event 0x082FD8AE). Clamp claim evaluated in §3 | DUPLICATED | Retired |
| PA-13 seal/occlusion byte (record byte 5) | Nothing consumes it. The module's getter `anc_delta_seal_model_version` has zero callers anywhere in src/, decomp/src/, decomp/tools/ (grep, this run); the only writer/reader pair was PB's own editor input + the module's parse. NOTES-B1 §2: "opaque to this module, carried and reported verbatim" | No consumer | Retired with the record |
| Studio lib `src/lib/ancDelta.ts` (parse/encode/clamp) | Imports `ANC_GAIN_BOUNDS` from dspControls; its clamps are dspControls' `clampAncGainDb` / `clampPassthruGainDb` renamed (same bounds, same centi-dB rounding) | DUPLICATED | Retired |
| Studio editor `src/controls/AncDeltaEditor.tsx` + `ancDelta.*` i18n (en/zh) | Same two sliders, same bounds, same step/ends presentation as FineLevel; mounted as the adjacent yfy.tsx expert card (tech "NVKEY 0xFC23" under FineLevel's "NVKEY 0xE1E0"). FineLevel's persist path is strictly more complete: `setAncRuntimeGain(..., persist: true)` writes both buds and verifies read-back; the PB editor used one generic `writeCustomNvkey` call | DUPLICATED | Retired |
| C hooks in `app_fn_0824d420.c`, `app_fn_082fd8ae.c` (`#ifdef PB_ANC_DELTA_HOOK`) | Serve only the retired module; macro-gated off in every build (never compiled into any segment). Both files' entire PB diff was the hooks | Serves retired code | Retired — both files restored byte-identical to origin/main |
| `build_anc_delta_module_rust` + `ANC_DELTA_RUST` switch in build_segment.py | Serves only the retired module (built standalone, never placed — RESULTS-PB §5 item 4) | Serves retired code | Retired — exactly those 83 lines; teardown_log / aacp_caps / MagicPairing builders untouched |

Kept, and why:
- **`NVKEY_PB_WAKE_CAUSE 0xFC27`** (nvkey.h) — PA-15's define,
  out of PD scope.
- **The nvkey.h PEQ define correction** (0xF27C/10 → AB157x
  0xE42C/4) — not a PA-1 component: a recon by-catch fixing
  pre-existing wrong defines, evidenced against
  `src/lib/peq.ts:333-363`. Stays.
- **`decomp/cwork/pb/b1/`** (NOTES-B1, harness, reference model)
  — the audit trail of the retired work; stays as history. Its
  mode-mapping evidence (the RACE selector never reaches the
  apply sites) remains true and is the starting fact for any
  future per-mode gain work.
- **The registry fact**: 0xFC23..0xFC26 do not appear in the
  stock NVDM registry (NOTES-B1 §1) — recorded; the ids are
  simply unallocated again.

Nothing PA-1/PA-13 survives as code. No component carried a
named, evidenced advantage the stock path cannot provide; the
one candidate argument is evaluated next.

## 3. The firmware-side clamp argument, evaluated honestly

Candidate claim: PB's apply-time clamp enforces the caps in
firmware, where dspControls clamps only host-side at write.
Three facts decide it:

1. **It does not clamp the result.** `apply_anc` returns
   `stock_gain + clamp(delta)` — the delta is bounded, the sum
   is not. With the stock gain already at the +3 dB ANC cap
   (set through dspControls), a +3 dB delta yields +6 dB at the
   apply site, outside the documented cap. The stock path's
   host clamp bounds the absolute value it writes; PB's
   firmware clamp bounds an offset added on top of it. As cap
   enforcement, PB's is strictly weaker where it matters.
2. **The case it does bound does not exist.** The clamp also
   bounds a record written out-of-range by a foreign writer to
   0xFC23..0xFC26. Those NVKEYs are PB-invented; no other writer
   exists; and the record's own magic/version/checksum gates
   already reject garbage before the clamp is reached. Retiring
   the records removes the surface entirely — deletion is the
   stronger form of the same protection.
3. **It never ran.** The module was never placed in a segment
   and the hooks were never compiled in (RESULTS-PB §5 item 4;
   NOTES-B1 gap G1). The "enforcement" existed only in a
   Unicorn harness. A protection that has never shipped
   protects nothing.

Verdict: not a surviving advantage. Retired with the rest.

## 4. What the maintainer can do today vs what PA-1 would have added

Today, in the Studio, on stock or ULTRA firmware (including the
maintainer's ULTRA 1.7.0 pair), with no custom firmware: open
the FineLevel card, move the ANC and Transparency sliders
(clamped to −6..+3 / −6..+6 dB), apply live over RACE
0x0E06/0x0F, and persist to stock NVKEY 0xE1E0 on both buds
with read-back verification. The values are also covered by
settings backup/restore.

PA-1 would have added, today: nothing — no build ever placed
the module or compiled the hooks. In a hypothetical future
.CUSTOM with placement and hook binding: one additional
relative trim on the ANC gain only, stored in 0xFC23..0xFC26,
effective only on that custom firmware; the PassThru half was
never wired even in that hypothetical (NOTES-B1 gap G2). That
hypothetical is now withdrawn. ANC tuning remains, in full,
the dspControls feature.

## 5. Consolidation (Phase B, commit e4a7a8364)

Diff vs pb-tranche1: 12 files, +43 / −920 (the +43 is
STATE-PD.md). Deletions: `decomp/src/rust/anc_delta.rs` (363),
`src/lib/ancDelta.ts` (161), `src/lib/ancDelta.test.ts` (79),
`src/controls/AncDeltaEditor.tsx` (140), the two C hooks
(28 + 16), the yfy.tsx mount (10), the nvkey.h ANC_DELTA block
(16), the build_segment.py builder + switch (83), the
`ancDelta.*` i18n keys (12 + 12). The two hooked C files and
yfy.tsx are byte-identical to origin/main again (verified:
`git diff origin/main` empty for all three). nvkey.h vs
origin/main now shows only the kept PEQ correction and the
PA-15 define. Residual grep for
`ancDelta|anc_delta|ANC_DELTA|AncDelta` over src/, decomp/src/,
decomp/tools/: zero hits.

Consequences for RESULTS-PB: §5 flag item 2 (PA-1 activation)
and the PA-1 bullets of §6 (placement tranche for anc_delta,
PassThru wiring) are withdrawn — there is nothing left to
place or wire. Flag items 1, 3, 4 (for teardown_log and
aacp_caps), and 5 stand as written. RESULTS-PB.md gains a
correction pointer at its end; its body is not rewritten.

## 6. Gates re-run on the consolidated tree (Phase C)

- Segment build: `python3 decomp/tools/build_segment.py
  --model 865 --baseline custom` →
  `"built_sha256": "3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148"`
  (the standing segment sha, unchanged), `"confinement_pass":
  true`, 8,012 diff bytes inside / 0 outside.
- Studio tests (remaining surfaces, vitest):
  `src/lib/dspControls.test.ts`, `src/lib/aacpCaps.test.ts`,
  `src/lib/settingsBackup.test.ts` → `Test Files 3 passed (3)`,
  `Tests 59 passed (59)`. (PB's merged-tree run read 47 over
  ancDelta + aacpCaps + dspControls; the ancDelta suite is
  retired with its module, and the incumbent suites are green.)
- Not re-run: the B1 Unicorn battery — it gates retired code
  and stays in cwork as history; fn_diff on the two formerly
  hooked records — PB already recorded UNTESTABLE on both the
  PB tree and the pristine tree for pre-existing reasons, and
  the files are now byte-identical to the pristine form.

## 7. Corrected summary (replaces the PA-1 part of PB's account)

ANC tuning was already a shipped Studio feature before Task
PB: dspControls' FineLevel drives the stock runtime gains
(NVKEY 0xE1E0 + RACE 0x0E06/0x0F, caps −6..+3 / −6..+6 dB) on
stock and ULTRA firmware today. Task PB's PA-1 + PA-13 built a
second, parallel implementation of the same capability —
versioned delta records, a firmware module, and a second
editor — which never shipped in any build and is now fully
retired on branch `pd-consolidation`. What the tranche still
adds is exactly what it added outside PA-1: PA-2/PA-15
(teardown logging, wake cause) and PA-10 (capability
discipline), unchanged.

## 8. Process finding

PB's Phase A recon did not fail to find dspControls — it found
it and filed it as a precedent: INTEGRATION-MAP §2 names
NVKEY_ANC_STATUS 0xE1E0, quotes the clamp functions as "the
existing write-side clamp precedent PA-1 mirrors", and §2/§3
walk the FineLevel mount and the full ANC apply chain. The
failure was one of framing, not search: the PA dossier had
already chartered "ANC tuning deltas as versioned NVKEY
records", so recon scoped itself to integration points for
that design — where to hook, which ids are free — and never
asked the prior question, whether the user-visible capability
already existed and the chartered design was a duplicate of
it. An incumbent catalogued as prior art for bounds and layout
was treated as raw material instead of as the feature itself.
Proposed rule for AGENTS.md (proposed here, not applied):
**"Before building any Studio-facing feature, grep the Studio
lib and controls for the capability name and its bounds; if an
incumbent exists, the task charter must be re-justified against
it — extend it or retire the new design — before any new
surface is built."**

Token-savers: rtk 29 calls, ctx 0 calls
