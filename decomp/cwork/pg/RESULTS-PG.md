# RESULTS-PG — Task PG: PF tranche 1 (PF-1 decoder + PF-3 Studio preflight)

Date: 2027-01-01. Branch `pg-tranche` (off origin/main `1a20b1fce`).
Inputs: RESULTS-PF.md + SPEC-case-system.md + SPEC-im4m.md +
SPEC-bud-case-pair.md + SPEC-bud-openlegs.md (branch `pf-apple2`,
tip `333d93e9d`). Shards: RESULTS-PG-PF1.md (this directory),
RESULTS-PG-PF3.md (merged from branch `pg-pf3`). STATE-PG.md,
STATE-PG-PF1.md, STATE-PG-PF3.md carry the checkpoints.

Boundary (unchanged from PF): Apple material local-only; decoded
content is specification/evidence only — no Apple code or bytes in
any deliverable beyond hash/digest evidence values. Nothing flashed,
no package built, no ledger standings changed, no other branch
touched.

## Verdict in one paragraph

PF-3 is **done and gated**: the Studio flash path now has the
readiness preflight PF specified, inside the incumbent, refusal-only.
PF-1 is **not done**: the token-blob bit grammar resisted, and it
closes with the minimized blocker the task allowed — but the run was
not empty. The self-verification harness is built and proven, the
IM4M verification is now **10/10** (upgrading PF's 8/10 and resolving
both "structural" exceptions), the packing model gained proven
structure a successor starts from, and the two cheap downstream legs
(B2P ids, PE A1 retest) were run to their honest answers: UNKNOWN and
NO MATCH. The sbd threshold leg stays blocked on the same grammar.

---

## Item 1 — PF-1: the CTAB/sbd packing decoder [host-side tooling]

Shard: RESULTS-PG-PF1.md. Tool: `decomp/tools/ctab-tool/` (Rust,
std-only, no unsafe; `cargo build --release --offline`, rustc
1.100.1). Commands: `selftest`, `verify <ftab> <ctab>`, `scan <file>`.

### 1.1 What was built

- SHA-384 implemented from scratch (FIPS 180-4) and proven three
  ways: FIPS test vectors (empty, `abc`, 10⁶×`a`), `openssl dgst
  -sha384` agreement on sbd1, and the DGST table in §1.2. One
  memorized K constant proved wrong during development and was
  caught by recomputing all 80 K values from prime cube roots —
  recorded here because the harness catching its own author is the
  point of the exercise.
- `verify` parses the plain FTAB segment table (37 entries),
  extracts the 10 IM4M DGSTs, hashes every component segment, and
  locates each DGST in the packed CTAB's literal stream.
- The decoder core (token-stream expansion) is the part that did
  **not** land — see §1.4.

### 1.2 Per-segment digest verification table (IN FULL)

Segment bytes are the plain bud FTAB's — the unpack target's
segments for these 10 components. Computed = SHA-384 over the
segment bytes (this run, reproduced independently by the coordinator
with a second implementation: identical values). Expected = the
IM4M DGST; the same DGST byte string also occurs literally in
CTAB's own IM4M at the offset in the last column, so CTAB's manifest
carries the identical component digests.

| tag | unpacked off | len | SHA-384 computed (= DGST expected) | result | DGST literal in CTAB at |
|---|---|---|---|---|---|
| acib | 0x113020 | 0x1044E0 | 8c20086f18d1a8b43c0181b4a3f21ad52d9be588573989145ed4386e39d6fb31d8bce1670c341225cae0cb0e99a0c09f | MATCH | 0x639B54 (first 5 B token-covered, tail literal) |
| aopf | 0x20EA0 | 0xB7F20 | 7cfb5a62dd2be98a77212293b1ad3d649ee6d34b32dd62953e86d06835b2515466d86e0a545900bfc2dad85d69ac87a6 | MATCH | 0x639BA9 |
| bver | 0x8049C0 | 0x40 | caf37a0db592705ddf2649530d795fc398c7417c52f519fe6657e61d6936acc6e17c6769f0351010d64ecb14a4d2a269 | MATCH | 0x639BEE |
| lpda | 0x804540 | 0x480 | 23aa5905200b5b6137525bdb2fd5d63ee896c2049494299c20146ddb9a77f336bef25e3436b6b7a72d6ac62d6e75e148 | MATCH | 0x639C33 |
| phyb | 0x217500 | 0x12200 | 18539be9f4af1ff61b9f300e5751ffe106133aaafab9bdd7f7a984170b3908a28369ce31203983da40346e207540de91 | MATCH | 0x639C79 |
| rkof | 0x3ACFFC | 0x26DCA0 | f892309427054b645ee9500337d6c01646d6094844aa2172fef608b253b58fba60afed8fae2065327c960be2e5516fa6 | MATCH | 0x639CBE |
| rkos | 0x280 | 0x20C20 | d3cc22ec49a18776dcb9d45099b5fce27d814d17c8389fe663a3c6cddb8d8d2b88344f4a1f0c955393b0e14b63bf8899 | MATCH | 0x639CFD |
| rtpf | 0xD8DC0 | 0x3A260 | e7757ac0cb78b5d7651619b44749bbb8a45eb7436c4d08828e0fde42f77681d97cf28bd5b3b51ae95dc22d67ab4d9df6 | MATCH | 0x639D40 |
| sbd1 | 0x229700 | 0x182400 | ac932bd0197fcee0e01dfb6e1d005b0335351e717f45a63fc1ee1bced142901eacfab8d42225f00e0c20daa65f1eeaa8 | MATCH | 0x639D85 |
| sbd2 | 0x0 | 0x0 | 38b060a751ac96384cd9327eb1b1e36a21fdb71114be07434c0cc7bf63f6e1da274edebfe76f65fbd51ad2f14898b95b | MATCH | 0x639DC4 |

**10/10 MATCH.** This upgrades SPEC-im4m §4's 8/10 and resolves
both exceptions as bookkeeping, not content: `rkos` verifies over
its real table entry (0x280 / 0x20C20 — PF's parser had used the
`rkosftab` pseudo-entry), and `sbd2`'s DGST is exactly SHA-384 of
the empty string — sbd2 is a genuinely empty segment. **Inferred**
(shard §1.3): the case bundle's 10 IM4M components are
byte-identical to the bud bundle's segments. The remaining CTAB
segments (ls**, Ldn/Ldo/Lho, dstn, apmu, btpw, uuid) are not
DGST-covered; case-vs-bud equality there stays unproven.

Coordinator reproduction, this run: `ctab-tool selftest` PASS;
`ctab-tool verify 13_FTAB.bin 12_CTAB.bin` → "10/10 DGSTs verified
against segment bytes"; the table above recomputed with Python
hashlib — identical digests.

### 1.3 Packing model — proven structure gained (shard §2, condensed)

- **Block structure:** the stream is blocks of [token section]
  [literal section]; blocks cut plain structure at arbitrary points
  (mid-tag, mid-name); block plain length is not fixed (measured
  spacing ~84–137); the flush rule is unknown and is part of the
  blocker.
- **Token sections are bit-packed:** the same plain transition in
  Pro 2 vs Pro 3 CTABs yields token sections with an identical core
  differing only in their first ~2 bytes — a bitstream whose early
  ops encode the phase-shifted block edge, not byte-coded tokens.
- **The strongest grammar clue:** every MANB token section carries
  a unary 1-run whose length is exactly
  48 − ((entry_index + 3) mod 8) per transition (43, 42, 41, 48,
  47, 46, 45, 44), identical in both bundles — the signature of a
  fixed-size op sequence cut at drifting bit phases.
- Byte-aligned regions read as (length, source) byte pairs
  (first components 3–7; second components 0x6F–0x7F pointing at
  zero-rich plain offsets), and string-cluster token sections show
  a bit-packed front + u16LE tail plausibly read as (len, dist)
  pairs — neither reading could be separated/confirmed with the
  samples available. Both are recorded verbatim in the shard for
  the successor.

### 1.4 The minimized blocker

**Unknown: the token-section bit grammar** — op boundaries, the
copy op's length/distance field encodings, literal-run counting,
and the block flush rule. Everything else a self-verifying decoder
needs exists and is proven (§§1.1–1.3).

Smallest failing unit: one 13-byte MANB token section
`e7 07 00 00 80 07 1e ff ff ff ff ff ff` (Pro 3, phyb→rkof) whose
plain block is known byte-for-byte and whose op list is tightly
constrained (copies of 54 B, 6 B and 19 B, all at plain distance
137, interleaved with literals held in the literal section). No
grammar in the families tried (byte-pair (dist,len)/(len,dist),
u16LE pairs, LEB128 varints, nibble quads, flag-bit LZSS with fixed
fields, whole-section bit-shift equivalence) reproduces the known
op lists of all sampled sections at once.

Deciding evidence, in order of expected value: (1) a third bundle
with the same MANB structure at a different bit phase (the Gen 3
6F21 asset or another Pro 3 build); (2) a pinned block boundary in
the rkof string cluster (a copy with large, distinctive,
non-periodic content and an isolated token section); (3) any
Apple-side format documentation (the only format identifiers found
are the `sbd` name and CTAB header field `08 00 00 00`; header
field 2, 0x3558/0x352B, remains unexplained).

Cold-restart state: STATE-PG-PF1.md (updated with this run's
findings); every measurement is reproducible from the carved files
at the offsets cited.

### 1.5 Downstream legs

- **(c) sbd thresholds — still blocked, no values quoted.**
  SPEC-sbd-thresholds.md records the state, the names/roles as PA
  stated them, and the standing caps (ANC trim −6…+3 dB, PassThru
  −6…+6 dB). Two layers remain: this packing (the sbd1 payload form
  inside CTAB) and sbd1's own DSP image format, which PF already
  showed is not float-scannable. Quoting the float-scan artefacts
  would be invention; none are quoted.
- **(d) B2P numeric command ids — UNKNOWN.** No `B2P_CMD_*` strings
  occur in any literal byte of CTAB, BAPP, STFW or the bud
  rkof/rkos (fresh scans this run). The regions that could contain
  them are exactly the undecoded ones. None invented.
- **(e) PE A1 crashlog retest — NO MATCH.** `CLHE`, `Cstr`,
  `Cver`, `Cmbx`, `Crg8`, `CrgA` are absent from every literal byte
  of CTAB, BAPP and STFW (fresh scans + the tool's `scan`). Bound
  stated exactly: a FourCC wholly inside a token-covered span of
  CTAB cannot be excluded until the unpack exists; BAPP/STFW are
  not packed, so their absence is unqualified. A1 stays a no-match
  on all currently readable payload, consistent with PE's bud-side
  result.

---

## Item 2 — PF-3: Studio FOTA readiness preflight [host-side]

Shard: RESULTS-PG-PF3.md. Branch `pg-pf3` merged into `pg-tranche`
(merge 70a3d6a8e; 4 files, +377/−1). Files touched:
`src/lib/flashGates.ts`, `src/lib/flashGates.test.ts` only.

### 2.1 What was built

All inside the incumbent `planYfyFlash`, refusal-only, each leg
running only when its input is supplied — every existing caller and
test keeps its exact prior behaviour:

New optional plan inputs: `deviceVersion` (buds' reported running
version), `pendingVersion` (resumable pending session's version),
`battery` (the existing `BatterySnapshot` surface from
`src/lib/battery.ts`, unchanged), `minChargePercent` (floor
override — flashGates' configuration idiom is optional plan inputs;
no settings file exists or was needed).

New refusal codes (incumbent style — a code, not a sentence):

- `pending-version-conflict` — a pending session holds a different
  build than the loaded package. Same build passes (the resume
  case). Checked first among the new legs.
- `offer-not-newer` — the package does not advance past the running
  version: numerically older, or the identical build (same dotted
  number AND same suffix). Same number, different suffix (a
  `.CUSTOM` package over the stock build of that number) is a
  different build and passes. Unreadable versions skip the leg.
  This models the case's offer-vs-current half
  (SPEC-bud-case-pair §2 hop 3) alongside the pending half above.
- `charge-too-low` — lowest readable bud level (left/right, else
  agent/partner) is below the floor. The case level is deliberately
  not gated: the buds are what get written.
- `charge-unknown` — a battery snapshot was supplied but holds no
  readable bud level: fail-closed, the floor cannot be proven.

Both-buds leg: the plan input already carried `partnerLinked`,
already enforced on the dual-cup, pair and AB156x routes. The one
gap — the `tws` fallback returning ok with the partner unlinked —
now returns the existing code `pair-needs-partner`. That is the
single behaviour change to an existing route; the single-unit Max
route is untouched.

Version comparison is a small self-contained dotted-numeric
comparator inside flashGates.ts (missing parts = 0; suffix compared
only for build identity). `models.ts`'s `readBaseVersion` was not
reused: models.ts imports flashGates, so importing back would be a
cycle.

### 2.2 Charge floor

`DEFAULT_MIN_FLASH_CHARGE_PERCENT = 50`, exported from
flashGates.ts, overridable per plan via `minChargePercent`.
Status, stated plainly: **a chosen Studio default, not Apple
evidence.** SPEC-bud-case-pair §2 hop 3 proves the case's readiness
is charge-dependent; it gives no TB number. Apple's second
readiness input, lid state, is not modelled: no TB battery or
connection surface exposes it, and it was not faked.

### 2.3 Verification evidence (IN FULL)

Worker runs (branch pg-pf3):

- Targeted: `rtk test -- ./node_modules/.bin/vitest run
  src/lib/flashGates.test.ts src/lib/fotaResume.test.ts
  src/lib/fotaInterrupted.test.ts src/lib/batteryHistory.test.ts
  src/lib/models.test.ts src/lib/catalogFlashable.test.ts`
  → Test Files 6 passed (6); **Tests 239 passed (239)** — the 6 new
  PF-3 cases included (tws partner leg; all-green three-way;
  offer-not-newer incl. same-number-different-build and
  unreadable-skip; pending conflict/resume/none; charge
  below/at/above + custom floor + role fallback; charge-unknown
  incl. skipped-when-absent).
- Full suite: `rtk test -- ./node_modules/.bin/vitest run`
  → Test Files 5 failed | 193 passed | 9 skipped (207); Tests
  3 failed | 3566 passed | 34 skipped (3603). All failures proven
  pre-existing or environmental, none from this change:
  `decomp/cwork/nx/s2/install-over.test.ts` (2 tests, the known
  pair expecting the cancelled v6 package) and
  `src/lib/race.test.ts` (1 timing test) fail identically on the
  clean tree (stash-baseline rerun: same 3 failed, 28 passed);
  `flashTexts.test.ts`, `hosting.test.ts`,
  `platform/texts.test.ts` failed to collect in the full run only
  because the worker removed its borrowed node_modules symlink
  mid-run — with the symlink intact they pass.
- Typecheck: `./node_modules/.bin/tsc -b` → 192 errors, all in
  `e2e/*.e2e.ts` (playwright-core types absent from the borrowed
  node_modules), zero in `src/`; identical 192 on the clean tree.

Coordinator post-merge smoke (merged tree, this run):
`./node_modules/.bin/vitest run src/lib/flashGates.test.ts`
→ 1 file passed, **20/20 tests passed** (14 pre-existing + 6 new).

### 2.4 Deliberately not changed, and the one flag

- `fotaResume.ts` stores no version (resume is keyed by file bytes
  + unit), so the pending leg consumes a caller-supplied
  `pendingVersion`; fotaResume needed no change and was not
  touched. `battery.ts` likewise already carries every level
  needed.
- **Flag:** caller wiring (`src/firmware/useTbFlasher.ts`) was
  outside the worker's file boundary. The screen does not yet pass
  the new inputs, so in the shipped UI the new legs are dormant
  until a caller supplies them. The preflight weakens no standing
  gate — it can only add refusals in front of the existing routes —
  but "implemented in flashGates" must not be read as "active in
  the flasher UI". Wiring is a named follow-up (§3).

---

## 3. Updated open-items list

1. **PF-1 decoder core** — blocked on the token-section bit
   grammar (§1.4). Next evidence: a third bundle at a different
   bit phase, or a pinned string-cluster block boundary. State is
   cold-restartable (STATE-PG-PF1.md + ctab-tool on this branch).
2. **sbd numeric thresholds (PA-9 / PA-12)** — still blocked;
   two layers deep (this packing, then sbd1's own DSP format).
   No values exist to quote; none were invented.
3. **B2P numeric command ids** — UNKNOWN; recoverable only from
   the packed regions the decoder would open.
4. **PE A1 (CLHE crashlog container)** — no-match on all readable
   payload; the token-covered-span caveat closes only with item 1.
5. **PF-3 caller wiring** — pass `deviceVersion` / `pendingVersion`
   / `battery` / `minChargePercent` from `useTbFlasher.ts` into
   `planYfyFlash`, with screen wording for the four new codes
   (the screens own the wording, per the incumbent's design).
   Small, host-side, no gate changes.
6. **CTAB header field 2** (0x3558 / 0x352B) — still unexplained;
   noted by PF, re-noted by PF-1, no new evidence this run.

## 4. Provenance

- pg-tranche commits: f62c18931 (STATE-PG), aee0306d3 + 75ff6a2f1
  + 4527fefbd (PF-1), 404193f6d (dispatch state), merge 70a3d6a8e
  (PF-3: dc767849d, 18431fc2f, 9ad32d7b3, adf30f6e3), this report.
- Push verified by content read-back from origin after the final
  commit (see STATE-PG.md).

Token-savers: rtk 21 calls, ctx 0 calls (coordinator 3 + PF-1 worker 18; PF-3 worker reported rtk 29 calls, ctx 0 calls separately — box total for the task window: rtk 50 calls, ctx 0 calls. PF-3's ctx deviation is stated in its shard: bulk output went through rtk and targeted reads instead.)
