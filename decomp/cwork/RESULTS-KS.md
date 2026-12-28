# RESULTS-KS — the largest-functions programme: census,
pipeline design, first attacks

Directive: reverse-engineer the largest functions to C,
then the whole pipeline to optimised native Rust. Axis is
bytes, not count. Population: the 3,990 asm-stay records
(1,551,368 census bytes) of 11,228 active census rows
(7,233 in C, 422 dissolved).

## 1. Phase 1 — census of the top 50 by census span size

Method: rank ledger asm rows by ledger `size`; classify
by the ledger's own stay-reason text; cross-check extents
against every prior payload's `size_correction`.

Headline, stated against itself: the top of the ranking
is dominated by census span artefacts, not functions.

- Top 50 naive sum: 738,432 census bytes = 47.6% of all
  asm census bytes. Union of the 50 spans: 528,728 bytes
  (unit-alternate rows sit inside their heads' extents).
- The top 3 alone are 522,692 census bytes. Extent truth:
  - 0x083199aa (272,110): GT triage `overlaps-next`,
    fragment suspect, CFG undecodable at 0x0831a066; the
    next census entry sits 328 bytes later. No adjudicated
    span exists. The 272 KB is inter-root distance.
  - 0x082e405c (153,646): GT extent adjudication puts it
    inside unit head 0x082e3fd8 at an adjudicated span of
    122 bytes. HM later ran it standalone (8 blocks) and
    convicted a divergence (see table).
  - 0x08346a2a (96,936): unit-alternate of head
    0x08346a0c, adjudicated span 92 bytes.
- Of the top 50, 18 carry a known adjudicated span from
  prior payloads; their adjudicated bytes total 82,982
  against 738,432 census bytes for the 50. Any yield
  figure quoted in census bytes at the top of this list
  is fictitious until the row is extent-adjudicated.

Class distribution, top 50 (count / census bytes), from
reason text:

| class | n | census B |
|---|---|---|
| coverage-partial | 17 | 85,520 |
| unit-alternate | 13 | 136,358 |
| no-candidate | 3 | 283,460 |
| divergence-convicted | 4 | 165,972 |
| no-comparable | 9 | 52,808 |
| fragment | 3 | 11,190 |
| other (multi-entry unit head) | 1 | 3,124 |

Same classification over all 3,990 asm rows:
coverage-partial 2,136 / 561,200 B; unit-alternate 530 /
313,044 B; no-candidate 135 / 310,492 B; divergence-
convicted 46 / 174,286 B; no-comparable 476 / 116,626 B;
fragment 360 / 37,068 B; other 307 / 38,652 B. (Reason-
text classifier; the per-record table below is the
hand-verified record for the top 50.)

### Per-record table (rank, address, census B, class, blocker / mechanism)

1. 0x083199aa 272,110 no-candidate — CFG undecodable at
   0x0831a066; extent itself unresolved. Blocked: decode.
2. 0x082e405c 153,646 divergence-convicted — real extent
   122 B (unit slice); HM: all-zero case, memory writes
   differ (scratch, win_14000000); coverage 7/8. Defect
   hunt, not conversion: the programme's one convicted
   defect (HL gen_band model) is the precedent for
   chasing this to ground before any claim.
3. 0x08346a2a 96,936 unit-alternate — head 0x08346a0c
   (92 B, coverage-partial 6/7). Attacked in Phase 3.
4. 0x0825bae0 24,312 coverage-partial — 285 comparable,
   blocks 55/104 (HM). Attackable: steering + dead-arm.
5. 0x0835f984 10,586 unit-alternate — head 0x0835f854
   (276 B, 20/23). Attacked in Phase 3 via the head.
6. 0x082ac3b4 9,218 no-comparable — formed seeder draws
   no completing case. Part of the 0x082ac164–0x082ac3b4
   cluster (ranks 6, 8–12; ~48 KB census over 6 records,
   one subsystem: rank 8 makes 24 calls). Blocked:
   entry-state/input-structure discovery.
7. 0x082e8c90 9,116 no-candidate — extent closes inside
   the census span (GT), but both generator backends
   unsupported. Blocked: candidate generation.
8. 0x082ac164 8,790 coverage-partial — 95 comparable,
   blocks 5/459 (HM). Cluster member (rank 6 note);
   coverage too thin for steering alone.
9. 0x082ac36e 7,856 no-comparable — cluster.
10. 0x082ac35a 7,620 no-comparable — cluster.
11. 0x082ac346 7,584 no-comparable — cluster.
12. 0x082ac332 6,884 no-comparable — cluster.
13. 0x0822f0e0 6,734 coverage-partial — 77/388 (HB).
    Attackable in principle; 311 uncovered blocks is a
    campaign, not a tranche item.
14. 0x08281bd8 6,156 divergence-convicted — arg0=0x1
    case, writes differ (win_00000000). Defect hunt.
15. 0x0830cae8 5,712 fragment — GZ extent oracle found
    no parent-grade extent. Blocked: parent proof.
16. 0x082ef4a4 5,332 coverage-partial — 49/326 (GU).
17. 0x082f0978 4,868 coverage-partial — 3/149 (GU).
18. 0x08224b48 4,748 no-comparable (GU).
19. 0x08280480 3,928 divergence-convicted (compare-env)
    — PASSes 128 cases under the declared model
    (out-of-span callees abstracted identically);
    coverage 46/213 under that model (GX). Attackable
    as coverage-partial under the declared model only.
20. 0x0827f500 3,908 coverage-partial — 50/224 (GU).
21. 0x0820cdbc 3,828 coverage-partial — 17/232 (GU).
22. 0x0834c558 3,786 coverage-partial — 72/301 (HB).
23. 0x0834d6ec 3,676 divergence-convicted — escaped
    frame pointer: low halfword of a frame pointer is
    stored; the FY relativizer is deliberately not
    extended to sub-word stores (HE). Blocked by a
    standing tooling-policy decision; not forced.
24. 0x0830afd2 3,514 unit-alternate — head 0x0830afbc
    is itself a GZ fragment stay.
25. 0x083520cc 3,458 unit-alternate — head 0x08351e18
    coverage-partial 17/49 (GU).
26. 0x082686a4 3,242 no-comparable (GX) — GX notes the
    standing divergence does not reproduce as one.
27. 0x083011c0 3,236 coverage-partial — 53/348 (GU).
28. 0x0830b158 3,124 unit head (multi-entry) — its
    reachable set visits the next entry and does not
    close in the two-entry span (FS: band-X work).
29. 0x0830b15a 3,122 fragment (GZ) — pair of rank 28.
30. 0x08306d98 2,996 no-comparable — input structure
    outside the seeder's derived shapes (GT ceilings).
31. 0x082f2278 2,822 coverage-partial — band chain
    114/118, zero failures (FM); 4 blocks gated on
    loop-accumulator values. Attacked in Phase 3.
32. 0x0832de36 2,794 unit-alternate (FS).
33. 0x0832de52 2,766 unit-alternate (FS).
34. 0x083520d4 2,660 no-comparable (GT).
35. 0x0832dee6 2,618 unit-alternate (FS).
36. 0x0835caa8 2,560 coverage-partial — 69/168 (HM).
37. 0x082d71fc 2,494 divergence-convicted — joint
    steering case, r0 differs (HM). Defect hunt.
38. 0x082e31bc 2,466 coverage-partial — band chain
    std PASS, 31/37 (FH). Attacked in Phase 3.
39. 0x0832dfc6 2,394 unit-alternate (FS).
40. 0x082e7a30 2,356 fragment (GZ).
41. 0x0832aafc 2,308 unit-alternate (FS).
42. 0x0832ab1c 2,276 unit-alternate (FS).
43. 0x081d7a14 2,260 coverage-partial — 28/175 (HM).
44. 0x083499f4 2,258 coverage-partial — 91/128 (HB).
    Best uncovered-fraction in the top 50 after rank 31.
45. 0x0832e054 2,252 unit-alternate (FS).
46. 0x08301ef8 2,250 non-completion convicted
    (compare-env) — HE's callees scan disassembles
    linearly and stalls at the literal pool 0x083021a4,
    missing three BL targets (HL). Blocked: named
    tooling defect in ft_formed._span_callsites.
47. 0x0832ab3c 2,244 unit-alternate (FS).
48. 0x0833522c 2,234 no-candidate (GT).
49. 0x0832ab5c 2,212 unit-alternate (FS).
50. 0x08349100 2,182 coverage-partial — 28/151 (GU).

### Attackability verdicts by class

- coverage-partial (17 in top 50): ATTACKABLE with
  existing proven mechanisms — joint steering, bespoke
  formed cases, and the dead-arm gate where a block is
  proven unreachable by a recorded entry-state
  invariant (2026-12-18 decision; FA precedent). This
  is the programme's main front. Depth varies: ranks 31,
  38, 44 are within a few blocks; ranks 13, 16, 17, 21
  are campaigns.
- unit-alternate (13): no independent work. The row
  resolves when its head converts or dissolves. Several
  heads are themselves small coverage-partial records
  (ranks 3, 5, 25) — attack the head, not the row.
- no-comparable (9): BLOCKED on entry-state discovery.
  No proven mechanism; the FA §4 hand-formed corpora
  cracked dispatchers whose originals completed under
  some case — here the original completes under none.
  The 0x082acxxx cluster is the single research item.
- no-candidate (3): BLOCKED on the generator/decode:
  rank 1 undecodable CFG, rank 7 both backends
  unsupported, rank 48 unrecorded detail (GT).
- divergence-convicted (4): NOT conversion work. Each
  goes through the defect-hunt protocol (chase to a
  real defect or a named model artefact) before any
  conversion claim. Rank 19 is the exception in shape:
  it converts, if at all, as coverage-partial under
  the declared model. Rank 23 is blocked by the
  relativizer policy decision, named above.
- fragment (3): BLOCKED. The GZ extent oracle
  (12,069 fused roots, 95.6% calibrated) already
  exhausted parent establishment for these spans.
- Dispatcher-stub trap, explicitly: none of the top 50
  are the IF §3 TBH-dispatcher keeps, and nothing in
  this tranche resurrects a declined keep. Corpus-
  relative deadness is not unreachability; the dead-arm
  gate was not applied anywhere in KS.

Wider context the top-50 view hides: 904 asm records
programme-wide sit at 1–2 uncovered blocks under some
formed-chain entry. The coverage-partial class is a
long tail of near-misses, and one of its recurring
diag strings is now root-caused (Phase 3).

## 2. Phase 2 — pipeline design for the attackable set

Per record, in order, no step skippable:

1. Extent adjudication first (GT method: reachable set
   + Ghidra extent as hypothesis). Census size is never
   trusted; the payload carries `size_correction`.
2. C conversion on the standard chain, daemon route
   only (ae2run; Python adjudication is banned — JR
   closed the last side paths; KS used Python/Unicorn
   strictly as a diagnostic, never as a verdict).
   Candidate from the proven generator backends;
   formed cases + joint steering for coverage; bespoke
   HAND cases where the seeder's shapes miss (FA §4
   precedent); dead-arm conversion only with a recorded
   per-block unreachability invariant.
3. Exact-hold gate: full coverage of reachable blocks,
   zero failures, across the record's corpora. Short of
   the hold, the record stays asm with the per-block
   diag recorded. Standings are never forced.
4. Readability rewrite (IJ pattern) on the converted
   C: role names from cited evidence only, no address
   suffixes in identifiers.
5. Rust port, v2-native from the start: idiom standard
   v2 + the IX compatibility table (chain-REFUSED
   idioms stay refused: copy_from_slice, fill,
   sort_unstable, dynamic slice indexing, unwrap,
   zero-init array literals when read, get_unchecked
   by policy); shared helpers from the shared homes
   (JD rule); unsafe only for genuinely raw memory
   behaviour, minimal, justified per block, written
   under the adopted rust-skills brief (local proven
   rules beat both skills).
6. Exact-hold gate again for the port (IR pattern:
   same chain, same corpora, byte/semantic hold as the
   record's class requires).
7. Benchmark inclusion: the record joins the next IU
   snapshot (emulator executed-instruction counts,
   labelled as emulator numbers); snapshot cadence is
   ~100 new ports or 2 IR batches, final full benchmark
   at port completion. Placement into a package is the
   separate JC2/JU route and its own maintainer gates;
   conversion alone places nothing.

Expected yield, honestly: the attackable top-50 set is
the 15 coverage-partial records that are not unit rows
or compare-env specials, plus 3 unit heads behind
ranks 3/5/25 — 85,520 census bytes on paper, but the
extent-corrected real mass is far smaller (the two
heads KS measured are 92 B and 276 B). The byte prize
of this programme is not in the top 50 at all: it is
the 2,136-record coverage-partial class (561,200
census bytes), whose records carry adjudicated spans
much closer to their census sizes. The top-50 list's
real value is diagnostic: it exposed one generator
wall, one undecodable span, one cluster, and one
solver bug (Phase 3) that each gate far more than
their own rows.

## 3. Phase 3 — first attacks (all on the daemon chain)

Four records run; zero conversions; two root causes
sharpened to named, fixable defects. Payload
`adjudication-ks.json` carries 6 restatement rows
(proof refresh only; no standing changes form).

- 0x08346a0c (head of rank 3; 92 B; GU standing 6/7,
  zero failures): standing reproduced exactly
  (17.9 s). The one uncovered block, 0x08346a4c, is
  PROVEN REACHABLE: a diagnostic Unicorn run (gate
  bytes [0x0402445c]=5, [0x040244c4]=1) enters it and
  executes exactly the candidate's arm; boundary
  values 0 and 8 also enter, 9 and gate-1-off do not.
  Root cause of the chain's failure: gen_band.derive
  keys the second gate's load as ('gld', 1) — its
  linear register provenance lets the sibling arm's
  `movs r3, #1` at 0x08346a28 overwrite r3's literal
  provenance (0x0402445c), so the load at 0x08346a46
  is keyed to phantom global 0x00000001. GU's joint
  case (glob0x40244c4=0x1, glob0x1=0x8) therefore
  poked address 0x1; both sides took the bhi arm on
  the seeded byte, the case passed, the block stayed
  uncovered. The recorded diag "a further condition
  on the path is not modelled" is this keying bug.
  Dead-arm does not apply (block reachable). Fix
  shape: derive must not key a gld site by an
  immediate-provenance register that was redefined
  between the pointer's literal load and the use
  along a sibling path. This is a follow-on tooling
  tranche, not landed blind here: 621 payload entries
  programme-wide carry the same diag string — it is
  the chain's generic fallback for this symptom, so
  621 is an upper bound on the bug's reach, not a
  count of proven instances (KS proved exactly one).
  After the fix, this record converts on the joint
  case the solver already draws.
- 0x0835f854 (head of rank 5; 276 B; HB standing
  20/23): standing reproduced exactly (20.7 s). All
  three uncovered blocks carry HB's diag, unchanged:
  gate value provenance not steerable (pbic-
  unmodelled). Named blocker stands; no existing
  mechanism attacks the pbic class.
- 0x082e31bc (rank 38; 2,466 B): formed chain —
  99 comparable, zero failures, 28/37. The FH band-
  chain standing (std PASS, 31/37) is a different
  corpus and is not superseded. Formed per-block
  diag: 0x082e365e has no path of ≤12 edges from the
  entry block (JOINT_MAX_DEPTH ceiling); the other
  eight uncovered blocks are no-operand gates (the
  record is VFP-heavy; gates derive from loop/FP
  accumulators). Two named blockers, neither with an
  existing mechanism.
- 0x082f2278 (rank 31; 2,822 B): formed chain is the
  wrong corpus for this record — 26 comparable,
  47/118. Its band-chain standing (FM: 114/118, zero
  failures) stands untouched. The remaining four
  blocks are accumulator-gated (FM), and the formed
  chain's per-block diag agrees (no-operand
  provenance). No regression; nothing forced.

Phase-3 denominator: 4 records attacked of the
top-50's 18 attackable (15 coverage-partial + 3 unit
heads); 0 converted; 2 tooling defects root-caused
(this one and, by re-confirmation, the pbic class);
the queue for the next tranche is: (a) the derive
provenance fix, then a re-run sweep of the 1–2-block
tail starting with 0x08346a0c; (b) 0x083499f4
(91/128) and 0x0825bae0 (55/104) steering campaigns;
(c) defect hunts for ranks 2, 14, 37 in that order.

## §gates

- Name scrub: 0 matches for the pattern in
  ~/workspace/.scrub-name across RESULTS-KS.md,
  adjudication-ks.json, population-ks.json,
  population-ks2.json, ks-formed-raw.json,
  ks2-formed-raw.json (pattern read from the file,
  never printed).
- Ledger: untouched by KS. Payload adjudication-ks.json
  (6 rows, all STAY restatements, proof refresh only)
  is for parent integration; confinement build is the
  parent's integration gate.
- Adjudication discipline: every verdict above comes
  from the ae2run daemon chain (gu_run / gi_formed).
  The two Unicorn scripts KS ran were diagnosis only
  (reachability of one block; site-key dump) and
  decided no standing.
- No Rust written: nothing converted, so the port
  stage had no input. The rust-skills brief applies
  from the first port tranche.
- No standings forced; no declined keeps resurrected;
  the IF §3 dispatcher-stub class was not touched.
