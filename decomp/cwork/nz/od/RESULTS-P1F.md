# RESULTS-P1F — fixes for the three OD-P1b edge bugs + OD-P3 fn_diff newline

All fixes in Blood 0.0.28 builds. Checker never tuned (P1b drivers copied to p1f with only the binary-dir path resolving to the fixed builds; comparison logic untouched). Work dir: od/p1f (repro.py, edge.log, scale.log, soak.log, soak_harness3.log, soak_fndiff2.log).

## Bug 1 — _section_size tab-separated fields: FIXED
Repro `"\t0\t.text\t00000007\ta\n"` → Python 7, Rust 7, Blood was 0, now **7**.
Fix (w1/section/main.blood): normalize the line with `.replace("\t"," ").replace("\r"," ").replace("\v"," ").replace("\f"," ")` before `split(" ")` — matches Python `line.split()` whitespace-generic splitting for the ASCII whitespace class.

## Bug 2 — _section_size non-hex size "ZZZZ" silent 0: FIXED (crash-parity)
Python rc 1 (ValueError), Rust rc 101 (panic), Blood was rc 0 size 0, now **rc 101**: `blood trap: assertion_failed in section:section.parse_hex at main.blood:24`.
Fix: parse_hex rewritten to Python `int(s,16)` semantics — optional sign, optional 0x prefix, strict hex digits, `assert` trap on any invalid digit or empty digits; i64 accumulation unchanged.
Named boundary re-confirmed, NOT fixed (per brief): size `ffffffffffffffff` → Python 18446744073709551615; Blood still traps `integer_overflow in section:section.parse_hex` rc 101 — traps, does not wrap.

## Bug 3 — harness extract_original below-base flash: FIXED
Repro base 0x08122000, flash −16, len 32, 16 KiB image → Python 0 bytes, Blood was 16 bytes at offset 0, now **0 bytes** (`""`).
Fix (w1/harness/main.blood): exact Python slice normalization — negative bounds wrap by +len first, then clamp to [0, len]; start>end yields empty. Extra probe beyond the brief's repro: flash −100, len 32 → Blood returns the same 32 tail bytes as Python (`9c9d…bb`), where a naive "empty below base" fix would diverge.
NOTE for coordinator: the Rust harness port has the same bug (still returns the 16 clamped bytes; edge verdict lists rust only). Out of scope, not fixed.

## Bug 4 (OD-P3 addition) — fn_diff trailing newline: FIXED
P3 minimal repro `{"pairs":[["pass","pass"]]}`: Blood content now equals P3's recorded `blood_stdout` + `"\n"` exactly (verified string equality against od/p3/shadow/fndiff-minimal-divergence.json), and three-way byte-identical Python == Rust == Blood (98 B in the NZ driver form, all ending 0x0a). One output object covers both kernels (case_outcome outcomes + tally), so the single `out.push_str("\n")` in w1/fndiff/main.blood closes both.
Same-class check on the other ports: section and harness Blood binaries also omit the trailing newline, but their wire schemas differ from their Python drivers (`{"sizes":[…]}` vs `{"size":…}`; batch harness vs single-case), so no byte-parity contract exists there — observation only, no fix made.

## Re-verification numbers
- NZ differential (w1/check.py): section PASS 77/77; harness PASS (8 diffs + 5 extractions = 13); fndiff PASS 64 pairs + tally. Re-run again on the canonical w1 rebuilds: same PASSes; canonical binaries byte-identical (sha256) to the p1f fixed builds.
- P1b edge sets (edge.py): section 14 cases — 13 PASS + nonhex PARITY-FAIL (py 1 / rust 101 / blood 101) + huge_size verdict unchanged (native trap, named boundary); Blood matches Python on every case. Harness 16/16 Blood == Python (flash_below_base FAIL label is Rust-only). fndiff edge 8/8 PASS.
- P1b scale, one rep each: section-hit all equal sha 36cabd1f560a1ab8; section-scan all equal sha 8692dd0b13a01d48 (83.4 MB text); harness all equal sha 02c487b21372a626 (= P1b's sha; 40+40 MiB); fndiff all equal sha 228053d664f8ba13 (= P1b's canonical sha; 2,025,000 pairs).
- Soak 20 reps, zero drift: section-scan Blood 20/20, 0 crashes, 1 distinct output, RSS max 224,424 KB; harness Blood 20/20, 0 crashes, 1 distinct, RSS max 526,096 KB (Rust 20/20 too, 739,360 KB); fndiff Blood 20/20, 0 crashes, 1 distinct, RSS max 543,616 KB (Rust 20/20 too). One earlier fndiff/harness soak pair was discarded: two soak processes ran concurrently and shared scale_soak.py's fixed tmp filename, injecting empty-file hashes from rep 2 — driver artifact, re-run sequentially, clean.

## Canonical sources updated (and rebuilt in place, NZ check re-PASS on the rebuilds)
- ~/workspace/airreps/nz-scratch/w1/section/main.blood
- ~/workspace/airreps/nz-scratch/w1/harness/main.blood
- ~/workspace/airreps/nz-scratch/w1/fndiff/main.blood (no Blood fn_diff source exists under w2 — grep confirms; w1 is canonical)
Also refreshed deployed binaries: nz-scratch/bench-bin/{blood-fndiff,blood-section,blood-harness} now carry the fixed builds (sha fndiff e8ede23e…, section 5f793d5c…, harness 6c4a1aa2…). P1b's bin28 evidence copies untouched. Nothing committed.
