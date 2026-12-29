# RESULTS-MT5 — Programme MT Stage 1, batch 2 (Task MT-E): placement simulation of MT-D's 45 guard-A recipe re-gates + final payload

Date: 2026-12-29. Tree: worktree mt3-wt at origin/main 2a0f376b0 (post-batch-1 ledger: MT-B's 20 contained-entry re-gates integrated; base placed state 143 placed / 337 refused, ON sha e1b5a183e97ab751933d2973c502e13e510ba6b3d5f92bc872a78119eee5028e, OFF sha 3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148). Scope: placement only. No gating, no daemon work, no source edits, no ledger change landed (mt3-wt's ledger reverted to the pre-apply state, git-clean; the coordinator integrates the final payload).

## 1. Headline

**7 of the 45 re-gates PLACE; 38 remain refused.** New totals with the full 45 applied: **150 placed (17 truncated) / 330 refused**; placed delta vs the base 143 is exactly the 7 placed rows, nothing lost. ON segment sha256 d9d0707a7b60b87029ae48136a8e2d1937250707a14063ad541688c2272e9343, confinement PASS (report: cwork/mt/on-build-mte.json). OFF segment sha256 3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148 reproduced exactly, confinement PASS.

The final payload `decomp/cwork/adjudication-mt2.json` now contains ONLY the 7 placed rows (row content unchanged from MT-D's draft; see §4). `decomp/cwork/mt/mtd-status.json`: {"draft": false, "placed": 7, "still_refused": 38, "pending": "coordinator integration + batch boot leg"}.

## 2. Method

MT-D's draft payload (45 rows, all exact holds at gcc13@-Oz, RESULTS-MT4) applied to mt3-wt's ledger with a small script: each row sets c_conversion = {"by": "Task MT-D", "date": "2026-12-29", "form": "C-semantic", "proof": row.verdict, "source": row.source, "probe_semantic_build": row.probe_semantic_build}. Before editing, the ledger's serialization round-trip was verified byte-exact (json indent=1, ensure_ascii=True, no trailing newline). Record-diff vs the pre-apply ledger: exactly the 45 payload rows, c_conversion only. Then:

- ON build: `build_segment.py --model 865 --baseline custom --rust-ports` — read report.json: which of the 45 are in rust_ports.placed, which in rust_ports.refused (reason verbatim), totals, built sha, stock_confinement.
- OFF build: `build_segment.py --model 865 --baseline custom` — standing sha must reproduce.
- Ledger reverted to the pre-apply copy afterwards (git-clean).

## 3. Placed (7)

All 7 appear in the ON report's placed set with config gcc13@-Oz. cand_text is the gate figure from MT-D (gcc13@-Os -> gcc13@-Oz).

| addr | cand_text |
|---|---|
| 0x081e3044 | 90 -> 70 B |
| 0x08270490 | 68 -> 64 B |
| 0x082b5eee | 72 -> 70 B |
| 0x082b8a94 | 74 -> 68 B |
| 0x0835b94c | 76 -> 72 B |
| 0x083652c8 | 186 -> 184 B |
| 0x08365c28 | 210 -> 204 B |

## 4. Still refused (38) — not re-gate failures

These records passed the full exact-hold gate at gcc13@-Oz (RESULTS-MT4); the placement build refuses them on span geometry, so they keep gcc13@-Os and their standing. Refusal reason verbatim from the ON report per record. 37 are guard-A displacement refusals (the z span, though smaller than the s span, still displaces the named promoted entry); 0x08296b54 is refused by the contained-entry guard instead.

| addr | cand_text | build refusal reason (verbatim) |
|---|---|---|
| 0x081cd39c | 74 -> 64 B | audited span would displace promoted entry 0x81cd3d0 |
| 0x081e6378 | 162 -> 124 B | audited span would displace promoted entry 0x81e63e0 |
| 0x081fea6c | 342 -> 340 B | audited span would displace promoted entry 0x81feb4c |
| 0x082006a4 | 694 -> 644 B | audited span would displace promoted entry 0x820087c |
| 0x08202fd0 | 62 -> 56 B | audited span would displace promoted entry 0x8203004 |
| 0x0820c2ec | 134 -> 132 B | audited span would displace promoted entry 0x820c358 |
| 0x082155ec | 94 -> 92 B | audited span would displace promoted entry 0x8215634 |
| 0x0821e0c0 | 60 -> 56 B | audited span would displace promoted entry 0x821e0f4 |
| 0x082207cc | 114 -> 104 B | audited span would displace promoted entry 0x8220810 |
| 0x08220810 | 330 -> 308 B | audited span would displace promoted entry 0x82208f4 |
| 0x082369f8 | 176 -> 168 B | audited span would displace promoted entry 0x8236a6c |
| 0x0823920c | 152 -> 148 B | audited span would displace promoted entry 0x8239278 |
| 0x0823e438 | 210 -> 200 B | audited span would displace promoted entry 0x823e4c0 |
| 0x08245a30 | 132 -> 128 B | audited span would displace promoted entry 0x8245aa4 |
| 0x08245aa4 | 138 -> 132 B | audited span would displace promoted entry 0x8245b18 |
| 0x08251160 | 120 -> 116 B | audited span would displace promoted entry 0x82511b4 |
| 0x08254a44 | 90 -> 88 B | audited span would displace promoted entry 0x8254a7c |
| 0x08258c10 | 114 -> 108 B | audited span would displace promoted entry 0x8258c5c |
| 0x0825a02c | 248 -> 236 B | audited span would displace promoted entry 0x825a0fc |
| 0x082603a0 | 110 -> 104 B | audited span would displace promoted entry 0x8260404 |
| 0x0826c8e8 | 178 -> 176 B | audited span would displace promoted entry 0x826c95c |
| 0x08271cdc | 138 -> 132 B | audited span would displace promoted entry 0x8271d2c |
| 0x08275d20 | 172 -> 160 B | audited span would displace promoted entry 0x8275d80 |
| 0x08277cc4 | 100 -> 96 B | audited span would displace promoted entry 0x8277cfc |
| 0x0827923c | 104 -> 84 B | audited span would displace promoted entry 0x827928c |
| 0x0827ab5c | 144 -> 136 B | audited span would displace promoted entry 0x827abbc |
| 0x0828bf00 | 168 -> 124 B | audited span would displace promoted entry 0x828bf78 |
| 0x0828f67c | 180 -> 172 B | audited span would displace promoted entry 0x828f704 |
| 0x082925a4 | 450 -> 420 B | audited span would displace promoted entry 0x829271c |
| 0x08296b54 | 110 -> 104 B | contained-entry guard: audited span contains census entry 0x8296bb0 (referenced from outside the span at 0x82969d0) |
| 0x0829cbf8 | 118 -> 112 B | audited span would displace promoted entry 0x829cc48 |
| 0x0829f638 | 112 -> 96 B | audited span would displace promoted entry 0x829f684 |
| 0x082cac18 | 292 -> 284 B | audited span would displace promoted entry 0x82cacec |
| 0x082d2da8 | 140 -> 120 B | audited span would displace promoted entry 0x82d2e0c |
| 0x082d49f8 | 66 -> 64 B | audited span would displace promoted entry 0x82d4a34 |
| 0x08306348 | 86 -> 84 B | audited span would displace promoted entry 0x8306388 |
| 0x08355554 | 178 -> 168 B | audited span would displace promoted entry 0x83555cc |
| 0x08365380 | 100 -> 96 B | audited span would displace promoted entry 0x83653dc |

## 5. Verdict-text check

Each placed row's verdict was read for clauses presuming a placement outcome. None makes one: the only placement-adjacent wording is the population name in the header clause ("recipe re-gate of the guard-A displacement records that shrink at opt-level=z"), which describes MT-D's derived population, not an outcome. No verdict text was adjusted; the 7 payload rows are byte-identical to MT-D's draft rows.

## 6. Verification evidence

- Apply: record-diff exactly 45 rows, c_conversion only; round-trip byte-exact check passed before editing.
- ON build (45 applied): 150 placed (17 truncated) / 330 refused; placed delta vs base 143 = exactly the 7 rows in §3, 0 base placements lost; segment sha256 d9d0707a7b60b87029ae48136a8e2d1937250707a14063ad541688c2272e9343; stock_confinement.confinement_pass = true, diff_ranges_outside_change_set = [] (report saved as cwork/mt/on-build-mte.json).
- OFF build (45 applied): segment sha256 3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148, exactly the standing sha; confinement PASS.
- mt3-wt ledger reverted to the pre-apply state after the builds (git status clean apart from the new on-build-mte.json artefact).

The batch boot leg runs after coordinator integration (standing programme order); it is not part of this task.

## §gates

- (a) All counts re-derived from this run's own artefacts: the apply script's record-diff output (45 rows, c_conversion only) and on-build-mte.json (150/330, sha d9d0707a..., confinement PASS), plus the OFF build's report.json (sha 3996c307...).
- (b) Placement decided only by the placement build: 7 of the 45 in rust_ports.placed (each with config gcc13@-Oz), 38 in rust_ports.refused with the verbatim reasons in §4; placed delta vs the base 143 is exactly those 7, nothing lost.
- (c) Payload discipline: final adjudication-mt2.json contains only the 7 placed rows, content unchanged from the draft (no verdict clause needed adjustment, §5); mtd-status.json updated to draft=false, placed=7, still_refused=38.
- (d) Neutrality: OFF segment sha256 3996c307... reproduced exactly with the 45 applied; ON confinement PASS.
- (e) The 38 still-refused rows are placement refusals, not gate failures: each passed MT-D's exact-hold gate at gcc13@-Oz; they keep gcc13@-Os and their standing, and are named with reasons in §4.
- (f) Name scrub: RESULTS-MT5.md, the final adjudication-mt2.json, mtd-status.json and on-build-mte.json grepped against the pattern in ~/workspace/.scrub-name: 0 hits.
- (g) No source edited, no ledger change landed (mt3-wt ledger git-clean after revert), no gating or daemon work in this task, nothing published as a package, nothing flashed. Behaviour-changing fixes: none found, none installed.
