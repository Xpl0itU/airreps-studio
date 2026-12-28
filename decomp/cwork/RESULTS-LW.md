# RESULTS-LW — contained-entry guard extension (guard A extension)

**Status: implemented as designed; acceptance FAILED on the
refusal count — STOPPED AND REPORTED, NOT landed on origin/main.**
The code, tests and this report are committed on the local
`lw-guard` branch only. Nothing was pushed; the ledger was not
touched.

## 1. What was built

`build_segment.py` `--rust-ports` gains a third displacement
guard, immediately after guard A, in the same
`rust_report["refused"]` reporting (named, reasoned, counted;
a refused entry drops from placed/promoted exactly as guard A
refusals do). For each guard-A-accepted Rust entry, every census
entry strictly inside its **audited span** that

- (a) carries its own ledger conversion — a C-semantic/C-byte
  standing (an `asm` STAY row is an adjudication, not a
  conversion; all six of LO's victims are C-semantic), and
- (b) is not itself a Rust candidate,

must be provably reachable only from inside the span. Reference
sites are searched in the stock segment image (`residue_seg` at
`APP_BASE` 0x081CA000, already in scope in `main()`):

- 4-byte-aligned literal/pointer words equal to the victim
  address or its Thumb form (addr|1);
- direct-branch sites from a hand-rolled linear Thumb decode
  (B T1/T2, CBZ/CBNZ, BL, B.W T3/T4, BLX — no capstone in this
  environment).

Fail-closed, per the design: a contained entry is admissible
only on positive evidence — at least one reference site found
AND every site inside the span. No findable sites, or any site
outside the span, refuses the container by name.

Helpers (`thumb_branch_target`, `reference_site_index`,
`contained_entry_violations`) sit in the Rust-ports section of
`build_segment.py` and are unit-tested directly.

## 2. Validation legs (all green)

- **Decoder vs objdump**: the hand-rolled decoder was fitted and
  then verified against `arm-none-eabi-objdump -D` over the
  whole S865 stock segment: **120,173 branch sites decoded by
  objdump, 0 disagreements** (B T1/T2 48,876; CBZ/CBNZ 15,658;
  BL 48,814; BLX 20; B.W T3/T4 6,805). Two encoding facts were
  settled empirically against objdump during fitting: B.W T3
  takes raw J2:J1 (not the inverted I1/I2 of T4/BL), with
  hw2 bit12 discriminating T4 from T3; CBZ/CBNZ is mask
  0xF500/value 0xB100 with the i bit at bit9.
- **Anchors (LO's documented sites)**: word sites for
  0x082665c0 = exactly {0x0834004c, 0x08340b30, 0x08366584};
  the call to 0x081de5b4 from LO §4.5 is found at instruction
  address 0x081ddbe0 (LO records it by its return address
  0x081ddbe5 = site+4|1). 0x081d117c, 0x081e50a0, 0x081e50ac
  refuse under the outside-site/no-site evidence their spans
  produce; 0x0833979c (TBB case body) has branch sites only
  outside the span.
- **test_lw.py: ALL PASS** (21 checks) — decoder unit checks
  (synthetic + real instruction bytes), synthetic guard
  verdicts (admissible-inside, outside-site, no-sites,
  asm-STAY victim ignored, no-ledger-row victim ignored,
  Rust-candidate victim ignored, span-boundary victims
  ignored, audited-span-not-census-span discrimination), and
  the five real records: with audited spans measured by
  compiling each port exactly as `rust_port_entries` does, the
  guard refuses all five with victim sets **exactly** LO's:
  0x08266534→{0x082665c0}, 0x081d1138→{0x081d117c},
  0x081e4fc8→{0x081e50a0, 0x081e50ac},
  0x08339684→{0x0833979c}, 0x081de474→{0x081de5b4}.
- **OFF mode**: `--model 865 --baseline custom` reproduces the
  standing segment sha256 byte-for-byte:
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
  confinement PASS.
- **ON prototype**: confinement PASS
  (`stock_confinement.confinement_pass: true`).

## 3. Acceptance outcome — the difference, named

Expected (the design's verified accounting): the guard refuses
**exactly the 5** contained-entry records; the tool then places
228, and the 2 port-defect records (0x083439e0, 0x0834615c) are
excluded at the accounting level, giving the admissible 226.

Measured ON run (`--rust-ports`, current origin/main tree):
388 ledger Rust candidates → 8 audit refusals, 48 guard-A
refusals, 332 guard-A-accepted → **the contained-entry guard
refused 184 entries**, leaving **148 placed** (segment sha256
`9c9d921a6011cb17123a845c2b40238cded6fc00ad2118bb769532417ae22356`).

- All 5 expected records ARE refused, with LO's exact victims
  (§2). The difference is **+179 further entries** refused for
  the same stated reason (a converted census entry inside the
  audited span with a reference site outside the span, or no
  findable sites). The 2 port-defect records are among the 184
  (both contain converted victims), so they fall to the guard
  rather than to accounting-level exclusion.
- The 179: 0x81ce5f4, 0x81cf78c, 0x81d26bc, 0x81d4440,
  0x81d4768, 0x81d5808, 0x81d5cf0, 0x81d6d98, 0x81d7228,
  0x81d7460, 0x81d7d6e, 0x81dab64, 0x81dbf6c, 0x81dc5ec,
  0x81ddc9c, 0x81e6128, 0x81e61a8, 0x81ec024, 0x81ec070,
  0x81ecfe8, 0x81ed7f0, 0x81efe60, 0x81f2210, 0x81f3aa4,
  0x81f4618, 0x81f470c, 0x81f4838, 0x81f7560, 0x81f9894,
  0x81fb48a, 0x81fc234, 0x81fcb3c, 0x81fd3f4, 0x81fdbc8,
  0x81ff6d4, 0x8202eb8, 0x82045e0, 0x82075e8, 0x8209fbc,
  0x820c358, 0x820e3c4, 0x820ebcc, 0x820ecd4, 0x820f2dc,
  0x8210a60, 0x82128a4, 0x821480c, 0x8218d80, 0x821d744,
  0x821e90c, 0x821fd24, 0x82201ac, 0x8228ea0, 0x822ba44,
  0x822d1fc, 0x822f010, 0x8230c26, 0x8236162, 0x8236a6c,
  0x823ba54, 0x823cce8, 0x823ee18, 0x8240064, 0x8243124,
  0x82431ae, 0x82433ca, 0x82434b8, 0x8245044, 0x8245aa4,
  0x82476bc, 0x8248088, 0x8249c34, 0x824b828, 0x8255668,
  0x8255fd8, 0x825644c, 0x8256e44, 0x8257b20, 0x8258c10,
  0x825a4d0, 0x825c210, 0x825fa00, 0x8263814, 0x8264bd4,
  0x8265674, 0x826eba0, 0x82704d0, 0x8274d3c, 0x82777dc,
  0x8279960, 0x827ab5c, 0x827b290, 0x8281f64, 0x8283940,
  0x82840a4, 0x82864c4, 0x82883bc, 0x828b230, 0x828f704,
  0x8294a64, 0x8294d14, 0x8297efc, 0x8298d18, 0x829b89c,
  0x829bda2, 0x829cc48, 0x829cfa8, 0x829d42c, 0x829fe1c,
  0x82a026c, 0x82a0c48, 0x82a0d20, 0x82a0fe0, 0x82a2608,
  0x82a5ab0, 0x82a5d48, 0x82a60ea, 0x82a6a00, 0x82aeae2,
  0x82afc58, 0x82b0c40, 0x82b109c, 0x82b17f0, 0x82b2024,
  0x82b4a98, 0x82b7c4c, 0x82b8adc, 0x82b99c8, 0x82ba988,
  0x82c0948, 0x82c2154, 0x82c3820, 0x82cacec, 0x82cc010,
  0x82cf578, 0x82d09dc, 0x82d0d90, 0x82d17e0, 0x82d1e44,
  0x82d4a34, 0x82d52e8, 0x82d591c, 0x82d5f30, 0x82ddb98,
  0x82de130, 0x82de568, 0x82de898, 0x82e5cb0, 0x82e6840,
  0x82f7d78, 0x82f7fec, 0x833a06c, 0x833cfc4, 0x833d9ee,
  0x833e464, 0x833fa28, 0x83439e0, 0x834615c, 0x8346874,
  0x8346e0c, 0x83484c0, 0x834ae68, 0x834b6d0, 0x83536a4,
  0x8355214, 0x83555cc, 0x8358b58, 0x8359d14, 0x835c4fc,
  0x835e2b0, 0x835e978, 0x835ea44, 0x835ead4, 0x8361334,
  0x8361ab4, 0x8362708, 0x8363000, 0x836382c, 0x8364e20.
  (Full per-entry reasons, with victims and first outside
  sites, are in the ON build's `report.json` rust_ports
  section, reproduced in the run log.)

## 4. Why this is not an implementation artefact (measured)

- The decoder is exact against objdump (§2), and the guard's
  verdicts on the five convicted records reproduce LO's
  evidence precisely, so the machinery is the designed one.
- The extra refusals are not decode phantoms: of the 212
  victims across the 184 entries, **198 have at least one
  outside reference site that lies inside a census function's
  extent** (real code, not data regions). Restricting sites to
  census-function interiors would still refuse 170 entries.
- No alternative reading of the design text reproduces the
  expected accounting: testing sites against the census span
  instead of the audited span refuses 183; selecting victims
  by census span refuses 4–5 entries but the **wrong set**
  (it misses four of the five convicted records — e.g.
  0x081d1138's victim lies outside its census span entirely).
- LO's own §4 preamble anticipated this: 179 of the 233 spans
  contain another census entry and "static screening does not
  bound the class". The fail-closed rule as designed is
  genuinely this conservative: most contained converted
  entries are referenced from outside their container's
  audited span, whether or not the boot ever enters them.
  The design's "exactly 5" accounting appears to have been
  verified against the convicted set rather than by running
  the rule over the whole population.

## 5. Decision required

Landing this guard as designed changes the v5 placed set from
the expected 228 to **148 placed** (226 admissible becomes
146 by the same accounting). That is a maintainer-level
change to v5's contents, so the guard is **not** landed.
Options for the parent/maintainer: (i) accept the guard as
designed and re-scope v5 to the 148; (ii) keep the guard
OFF-by-default as a report-only audit (it is already opt-in
machinery — `--rust-ports` itself is opt-in — but its
refusals currently bite); (iii) narrow the rule (e.g. victims
boot-evidenced per LO, which is a list, not a screening rule).
The implementation, tests and this analysis are preserved on
the local `lw-guard` branch for whichever option is chosen.

## §gates

- (a) Figures re-derived from the build's own report.json
  (counts above are programmatic, not transcribed).
- (b) test_lw.py ALL PASS (21/21) on the landed code.
- (c) OFF byte-identity: standing segment sha reproduced
  exactly (§2). ON confinement PASS (§2).
- (d) Name scrub: 0 occurrences of the scrub pattern in
  `build_segment.py`, `test_lw.py` and this report.
- (e) Ledger untouched; nothing pushed to origin/main;
  `lw-guard` holds the work locally at the commit following
  this report.
