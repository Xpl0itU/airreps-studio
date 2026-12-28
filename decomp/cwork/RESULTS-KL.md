# RESULTS-KL — protocol.test.ts ROFS dump failure: diagnosis + fix

Task KL, 2026-12-28. Verdict: **(b) — the defect pre-exists on fork main
independent of the upstream v2.4.3 merge.** It is fork-side, introduced by
Task JA checkpoint 1 (commit `9f8ad3fa`). Fixed on the merits in this task.

## 1. The defect

`src/lib/demo/airoha.ts`, `DemoTransport.storagePagePayload()` (line 863):

```ts
if (addr === 0x0046f000) {
  out.set(enc.encode("ROFS"), 8);   // `enc` is not defined in this method
}
```

`enc` exists only as a local in two other scopes of the same file (the
constructor, line 300, and an unrelated handler, line 412). Reading the
ROFS header page (0x0046f000) through the demo transport therefore throws
a `ReferenceError`, which `dumpFlashRegion` wraps as
`FlashDumpError … (0x46f000: enc is not defined)`, reported at
`src/lib/dumper.ts:415` (the `makeError` constructor line).

## 2. Reproduction (current main)

On a pristine worktree of `origin/main` (`f2ce1d80`):

```
npx vitest run src/lib/protocol.test.ts -t "dumps ROFS header region" --testTimeout=120000
→ 1 failed: FlashDumpError: … (0x46f000: enc is not defined)
  ❯ makeError src/lib/dumper.ts:415 ❯ dumpFlashRegion src/lib/dumper.ts:453
  ❯ src/lib/protocol.test.ts:1450
```

Deterministic, exactly as Task KI observed.

## 3. Attribution

Same single-test run, scratch worktrees, figures from each run's own
completion notice:

| Tree | Result |
|---|---|
| `9f8ad3fa^` (`fb283a98`, fork main before JA cp1) | **1 passed** |
| `9f8ad3fa` (Task JA checkpoint 1) | **1 failed** — identical `enc is not defined` error |
| `a98dc065` (pre-merge fork head = first parent of the v2.4.3 merge `8213b1e4`) | **1 passed** |
| `origin/main` (`f2ce1d80`) | **1 failed** |

Mechanism: before JA cp1, the `out.set(enc.encode("ROFS"), 8)` line sat
inline in the direct `0x0403` handler, in a scope where
`const enc = new TextEncoder()` was defined (line 366 of the parent
version). JA cp1 extracted that handler body into the new private method
`storagePagePayload()` — to share it with the `0x0D01` relay path — and
carried the line verbatim into the new method, where no `enc` exists.

`9f8ad3fa` is **not** an ancestor of the merge `8213b1e4` nor of its fork
parent: it reached fork main during the sync push window via a
fork-incoming merge, after the upstream merge was already staged. The
merge's one conflict was in ConnectHelp/FailureHelp; this file was not
touched by the merge or by upstream at all (`DemoTransport` is fork-side
simulator code). Not (a), not (c).

Why it survived JA's own gates: vitest transpiles without typechecking,
JA's new simulator tests never drove a `0x0403` read of the ROFS page
through the demo transport (the protocol.test.ts ROFS test is the one
that does), and the one full-project `tsc -b` attempt in JA's run was
OOM-killed under contention before producing a figure.

## 4. Fix

One line, the smallest correct change, matching the same file's own
idiom at line 298:

```ts
out.set(new TextEncoder().encode("ROFS"), 8);
```

No other file changed.

## 5. Verification (with the fix, pristine worktree of origin/main + fix)

From the runs' own completion notices:

- `src/lib/protocol.test.ts` (full file): **54 passed / 54**.
- `src/lib/dumper.test.ts` (solo): **30 passed / 30**.
- `src/lib/parityHarvest.test.ts` + `src/lib/flashGolden.test.ts`:
  both files passed in a combined three-file run. That combined run
  showed 59/60 with the sole failure a `dumper.test.ts` identity
  assertion under extreme contention (548 s of test time, several tests
  at 30–90 s each); the failing test passes on solo re-run and the full
  dumper file passes solo 30/30 above — the known timeout-class flake
  pattern, not the fix and not this defect.

## §gates

- (a) figures re-derived from the runs' own completion notices (above).
- (b) attribution by execution at four commits (table in §3), not by
  reading alone.
- (c) staged diff is the one-line change in §4 plus this file.
- (d) name scrub: 0 hits on the fix diff and this file (pattern read
  from `~/workspace/.scrub-name`, never printed).
- (e) TS-app change only; no firmware segment involvement, confinement
  build not applicable.
