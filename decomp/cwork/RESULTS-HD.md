# RESULTS-HD — daemon probe job wired into the live chain

Task HD: land HC's daemon probe job (hc-probe 8995c044,
RESULTS-HC §5) in fork-rewrite now that Task HB has landed
(fork main 50b546e0). Wiring followed RESULTS-HC §5 in
order. The probe phase is live: fp_probe — and through it
the per-record drivers gt_probe_each / gx_probe_each —
now probe through the ae2run daemon.

## 1. What landed

- decomp/tools/ae2run/src/probe.rs + the one dispatch arm
  in src/main.rs (`mod probe;` +
  `Some("probe") => probe::run_probe_job(&job)`).
  Drift check against the hc-probe branch first: the live
  crate differed from HC's by exactly those two lines —
  HB never touched the crate, drift nil. Landed files are
  byte-identical to HC's (diff-verified after landing).
  Commit fb2d0243.
- decomp/tools/gl/ae2run_probe.py (the shim) and
  decomp/tools/gl/probe_parity.py (the gate harness),
  byte-identical to HC's.
- Rebuild: ./build.sh --pgo → native binary md5
  26985db70490e6bc7097d4425b8850ac, hostsig
  ce3fd0536697590d (AVX-512 flag set, this host);
  ./build.sh --v2 → md5 3ad090627cad42f369b5c48ec99055bc.
  Stamps rewritten by the builds, as §5 requires.
- decomp/cwork/tools/fp_probe.py: the single probe call
  swapped — ae2.probe_fn(cand, args.cases) →
  ae2run_probe.probe_fn_rs(cand, args.cases), same
  (res, orig, cand_store) triple. AE2RUN_PROBE_PAR=4 is
  set in fp_probe.py itself
  (os.environ.setdefault("AE2RUN_PROBE_PAR", "4") at
  module level): that is the pool-run setting — every
  driver that reaches the probe through fp_probe inherits
  par-4, an explicit env value still wins, and the parity
  harness is unaffected (it drives probe_fn_rs directly
  with ladder_par=1, the parity configuration).
  fq_probe_manifest.py carries its own ae2.probe_fn call
  and was NOT swapped: §5 makes it conditional on the
  driver still being in use; it is a band-2-era standalone
  manifest driver, nothing in the current driver chain
  invokes it. Recorded here so the omission is a decision,
  not an oversight.

## 2. Drift found (beyond the crate): cprobe helpers

The first build.sh --pgo run failed in its TRAINING step:
gr_bench.py → parity.build_cand calls
cprobe.undefined_symbols, which did not exist in the live
decomp/cwork/tools/cprobe.py (AttributeError). Root cause:
cprobe.linked_bytes + cprobe.undefined_symbols (the Task
GH linked-build helpers) were never committed — they
survived only as uncommitted working-tree state and were
lost from this tree, while committed callers
(ae2_probe.probe_fn itself, parity.py, gr_profile.py,
profile_chain.py) all reference them. The Python probe
ground truth was therefore broken in the live tree
independent of HD. The helpers survived verbatim in the
hc-scratch working copy; restored from there as a pure
+56-line addition, no other change (commit 7d63262c),
after which --pgo completed. This is the second time
uncommitted working-tree state has proven load-bearing
in this programme; the helpers are now committed.

## 3. GV admission

Expected and not bypassed: the rebuilt binary's stamp
changed, so the GV resolver treated it as new and ran
the full admission gate on first canonical use. Visible
in the parity run: the first record whose probe reached
a semantic sub-call through ae2run_client (0x081cb500)
took 153.8 s while admission ran; every later record
ran at ~1.2 s. Admission passed; the resolver serves
the new binary.

## 4. Fallback / opt-out semantics (unchanged contract)

- The AE2RUN_CHAIN guard is untouched (RESULTS-HC §5:
  the probe was never under it; verify_band / ft_formed
  wiring untouched).
- ae2.probe_fn remains in place as ground truth and as
  the shim's tripwire fallback — that fallback is part of
  probe_fn_rs's own contract, not an env opt-out: the two
  capstone tripwires (_check_vma_orphans over the daemon's
  extraction artifacts, _check_fp_hard's VFP-mnemonic
  half) run their real Python code inside the shim; if
  either fires, the record falls back to the Python
  probe_fn wholesale, counted with reason in
  ae2run_probe.FALLBACKS. No new opt-out switch was
  added and none is needed: the daemon path is the only
  path fp_probe calls, and the fallback lives inside it.
- Parity run fallback count: 0.

## 5. Gates

- Probe parity, forced fresh on the live tree
  (results file deleted first; the harness always runs
  the full sample): **19/19 exact, 0 fallbacks,
  0 disagreements** — full res-dict equality plus
  cand_store equality by per-candidate SHA-256, serial
  ladder (ladder_par=1). Record:
  decomp/tools/gl/probe-parity-results.json.
- Regression spot-run through the WIRED fp_probe
  (par-4 default active), records chosen from probe-era
  populations with ledger promotions: 0x0828e88e and
  0x082ba8f8 reproduce C-byte (byte-identical compiler
  lists match), 0x081cc058 and 0x081cc090 reproduce
  C-semantic — **4/4 identical to their ledger records**.
  Evidence: population-hd-spot{,2}.json +
  results-hd-spot{,2}.json in decomp/cwork/.

## 6. Benchmark confirmation (live tree, paired)

probe_parity.py --bench, the RESULTS-HC 12-record sample,
3 interleaved rounds, per-record medians. HC's figures
were taken under HB pool contention; this run had the
box to itself, so absolutes drop across ALL THREE
columns — the paired ratios are the claim, per the
GR/GS method:

| median / record | HC (contended) | HD live tree |
|---|---|---|
| Python probe_fn | 10.36 s | 5.18 s |
| daemon serial | 3.58 s | 1.21 s |
| daemon par-4 | 1.54 s | 0.80 s |
| paired par-4 speedup | 6.7× | 6.5× |

Full std chain per record at the live figures: probe
par-4 0.80 + verify stage 1.29 (GV, this host) ≈
**2.1 s/record**, against ~11.7 s/record pre-port on
HC's contended basis and ~6.5 s/record on this run's
uncontended Python basis (5.18 + 1.29). Record:
decomp/tools/gl/probe-bench-results.json.

## 7. Ship-It gates for this task

(a) parity 19/19 forced-fresh on the integrated binary —
the probe job's own gate, §5 step 4: PASS.
(b) counts re-derived from the raw results files above:
PASS. (c) landed sources diff-verified byte-identical
to the gated hc-probe originals; fp_probe.py parses and
ran end-to-end in the spot-run: PASS. (d) name scrub
over all landed/changed files: 0 hits. (e) segment
confinement: the wiring touches no firmware sources;
build_segment confinement re-run at this commit: see
the integration commit (parent's post-merge rebuild is
the deciding check, as usual).
