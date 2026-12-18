# RESULTS-ET — S705 stay-candidate regeneration (Task ET, 2026-12-18)

Scope: the 196 EK stay records in scope for regeneration — 142
inconclusive + 54 candidate-wrong (FAIL) from the 2,115-record S705
batch (Task EK). Out of scope and untouched: 51 coverage-incomplete,
10 harness crash/hang, TBH-extent, VFP-refused, no-passing-candidate.

All 196 records were regenerated and gated on EK's ladder
(probe_ek.py + verify_ek.py / verify_band, LADDER_MODEL=s705,
FLASH_OF_RAW0 0x08122000), shards run sequentially. No ledger was
touched; verdicts live in `adjudication-s705-regen.json`, probe record
in `results-s705-regen-full.json`, verify record in
`results-s705-regen-verify.json`, staged list in `staged-et.json`.

## Outcome: 33 promotions of 196

- **1 C-byte, 32 C-semantic** — staged into `src/unassigned/` with
  Task ET proof headers (EK naming; no `_s705` suffix was needed —
  no filename collisions with different content).
- 163 stay asm with fresh evidence recorded per record.

Per EK original class:

| EK class | n | promoted | stay: INCONCLUSIVE | stay: FAIL | stay: other |
|---|---|---|---|---|---|
| inconclusive | 142 | 4 C-semantic | 135 | 2 | 1 no-build |
| candidate-wrong | 54 | 28 C-semantic + 1 C-byte | 3 | 21 | 1 PASS, coverage-downgraded |

Notes on the two "other" stays:

- `0x081f676e` (ex-inconclusive): regenerated candidate emitted a
  libc `memset` call; the probe rejects it on every compiler/opt
  ("undefined symbol memset is not an ext_<addr> binding"), so no
  semantic build exists to verify. Recorded in the adjudication
  entry's `probe_error`.
- `0x081d75a2` (ex-candidate-wrong): the regeneration FIXED the
  original defect — extended differential PASS — but the coverage
  case set exercises only 3/4 basic blocks (block 0x081d75ba
  unexercised), so the ladder downgrades it to asm. It belongs to
  the coverage-incomplete class now; steering/coverage work, not
  regeneration, is the follow-up.

Net effect if the parent merges: S705 batch conversions
1,855 → 1,888 of 11,493 (744 C-byte + 1 C-semantic net changes:
+1 C-byte, +32 C-semantic).

## Route performance — the free route largely failed; paid carried the batch

Generation ran through opencode + the 9Router gateway. Two driver
shapes were used: EH-style chunked sessions (agent reads batch
files) and a minimal-session driver (one record per session, input
inlined, single file write). Long agentic sessions wedge on this
VM on every route tried — gateway traffic stops after ~8–15 calls
with zero files written — so the minimal-session driver did the
bulk of the work. Route order per record: `openrouter-free-fallback`
combo → GLM 5.3 free direct → paid DeepSeek fallback.

Attempts and successes logged in `route.jsonl` (minimal-session
driver; a success = candidate file written):

| route | attempts | files written |
|---|---|---|
| openrouter-free-fallback (Flint 1.1 free → GLM 5.3 free) | 211 | 41 |
| z-ai/glm-5.3:free (direct) | 163 | 20 |
| ~deepseek/deepseek-flash-latest (paid fallback) | 142 | 131 |
| paid via EH chunk driver (incl. redos) | 5 | 5 |

Route of the final accepted candidate per record (all 196):
paid DeepSeek 128 (123 minimal-session + 5 chunk-driver), combo 38,
GLM direct 20, not logged 10 (seqs 1–8 from the earliest driver
runs — of which 1–2 paid smoke, 3–6 GLM chunk sessions — and seqs
128/131, whose log appends were lost in a VM restart; the
adjudication file carries the per-record attribution).

Route of the 33 winners: paid 26, GLM free 6, combo 1.

Free-route failure modes observed:

- Flint (combo head) wedged every long session it was given
  (2/2 chunked sessions, zero files) and most minimal sessions
  timed out or completed empty.
- GLM free: first-ever attempt refused with an upstream 429
  ("overloaded", shared Decart pool, retry_after 5s); later 429s
  killed sessions mid-run; most GLM sessions either wedged,
  completed with no file write, or produced malformed C.
- The paid fallback was used for 128 of 196 records — the free
  route did not cover the batch. This is the fallback the task
  brief anticipated; it is stated here plainly rather than
  smoothed over.

Quality fallout, all caught before gating: 13 of 196 first-pass
candidates failed the EF format checks (syntax errors, a 5-arg
signature, an extra function definition, bare `sp` used as a base
pointer instead of named stack-slot locals, one `defined`
identifier). All 13 were regenerated (9 via the minimal-session
driver, 4 via the chunk driver) and the final set passes the EF
checks 196/196. The `memset` rejection at probe time (above) is
the same builtin-discipline lesson as EK's quarantine, one level
down.

## Survivability notes

The VM restarted at least five times during the task (wiping /tmp
each time). Everything durable lived under
`~/workspace/freebuff-scratch/batch-s705-regen/`; generation and
verify both checkpointed per record and resumed cleanly each time.
One shared-config change was needed and is flagged for the parent:
the opencode gateway provider's model allowlist in
`~/.config/opencode/opencode.json` rejected non-listed models with
HTTP 500, so the three free-route models were added to
`provider.gw.models` (backup at `opencode.json.et-bak`).

## Deliverables

- `decomp/cwork/adjudication-s705-regen.json` — per record: EK
  original class, route used, probe tier, ladder verdict, coverage
  figures.
- `decomp/cwork/results-s705-regen-full.json` (probe),
  `results-s705-regen-verify.json` (verify_band adjudications),
  `dispositions-s705-regen.json`, `staged-et.json`.
- 33 staged sources in `decomp/src/unassigned/` with proof headers;
  all 33 pass `arm-none-eabi-gcc -fsyntax-only` (cortex-m4/thumb).
- Regenerated candidates in `decomp/cwork/s705-regen/` (196).
- Batch tree + drivers + route log:
  `~/workspace/freebuff-scratch/batch-s705-regen/`.
