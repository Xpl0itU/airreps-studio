# RESULTS-OZ-P1L3 — Task OZ Phase 1-L3: fix shard-2's two asm-convicted defects (0x08270758, 0x08236162)

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l3/` (disx.py +
dis-08270758-full.txt, directed_08270758.py +
directed-postfix.log, values_08270758.py diagnosis,
blob_check.py + blob-after.txt, blob_full.py +
blob-full-08270758.txt, verify.py + verify-<tag>.json +
gate/fndiff logs for both geometries). Ledger and census
untouched.

## Verdict: both FIXED, full acceptance

| addr | cave (P1-J2) | pre-fix (P1-J2) | post-fix relocated gate | post-fix in-place gate | fn_diff (both geometries) | directed leg | disposition |
|---|---|---|---|---|---|---|---|
| 0x08270758 | 0x836cb90 | 58/59 comparable, 1 failure (joint@0827078c code-3 case, r0 differs), blocks 4/6, fn_diff IDENTICAL but joint_fail(a+b)=1 | 60/60 comparable, **0 failures**, blocks 6/6, **exact_hold True** | 60/60, **0 failures**, blocks 6/6, C-semantic | IDENTICAL, 190 comparable, 0 divergent, **joint_fail(a+b)=0** | 3/3 PASS both legs (code-3 arm, code-0/a0==0, code-0 live sanity) | FIXED |
| 0x08236162 | 0x836dc38 | 34/35 comparable, 1 failure (arg0=0x0, r0 differs), blocks 3/4, fn_diff IDENTICAL but joint_fail(a+b)=2 | 35/35 comparable, **0 failures**, blocks 4/4, **exact_hold True** | 35/35, **0 failures**, blocks 4/4, C-semantic | IDENTICAL, 97 comparable, 0 divergent, **joint_fail(a+b)=0** | the two joint cases (corpus a arg0=0x0, corpus b b-arg0-0) are the repro; both pass in the re-gate | FIXED |

Corpus c untestable in every run (no harvest supplied), as
in Phase 1-J2/1-L/1-L2.

## Record 1 — 0x08270758: TBB code-3 arm restored (both sources)

Stock arm at 0x0827080e–74, hand-transcribed from the
branch-aware sweep (`p1l3/dis-08270758-full.txt`; frame
offsets are stock sp offsets + 720, as in codes 1/2):

- p = word[a1+8]; h6 = halfword[p+6]; h4 = halfword[p+4];
  end = p + h6; diff = (h4 − h6) & 0xFFFF (stock: subs
  before the calls, uxth after the third call).
- byte 1 stored through the pool pointer 0x14241420
  (`strb r3, [r7]` @0x08270828), then
  `bl 0x082665c0` (frame+732, 0, 0x7C, 1) @0x0827082a and
  `bl 0x082665c0` (frame+856, 0, 0x84, r3-leftover)
  @0x08270834 — the second call's r3 is caller-saved
  leftover in stock (last architecturally set to 1 before
  the first call); both sources pass 1, named here.
- byte 0x10 at frame+984; halfword[sub+22] at frame+736;
  `bl 0x08309de0` (frame+788, sub+0x44, 0x29,
  halfword[sub+22]) @0x0827084c.
- halfword[a0+26] at frame+793; byte 6 at frame+757;
  word (frame+856 address) at frame+740;
  `bl 0x0826e820` (frame+732, p+h6, diff, 6) @0x08270868.
- flag byte cleared (0 → [0x14241420] @0x0827086e); exit
  via `b 0x082707ca` with r0 = the last callee's result.

Sub-finding fixed in the same pass: code 0 with a0 == 0
now returns 0 (stock branches to 0x08270872, `mov r0,
r4`), not the prologue callee's result.

**Census observation (flagged, census NOT edited):** the
census span (120 B) truncates this record — the TBB table
(0x08270790), the code-2 arm (0x082707d0), the code-0 arm
(0x08270802), the code-3 arm (0x0827080e–74) and the
literal pool (0x08270878–8c) all live at or above the span
end 0x082707d0; the true extent is ≥ 0x08270890 − entry =
312 B. The fix does NOT change the span the candidate
must cover: the gate and fn_diff ran at the census span
(120) exactly as in P1-J2, and the candidate sources —
not the placed span — carry the arm semantics, because
every arm body is reached only through the modelled
`ext_` callees and the frame, both of which the harness
exercises independently of the span. The span truncation
remains a census-side observation for the coordinator;
no gate was widened to pass this record.

**One extra C-side change the directed leg forced:**
with the arm restored, the C leg failed the directed
code-3 case on r0 while the Rust leg passed. Ground-truth
read-out (`values_08270758.py`, diagnosis only): stock
r0 = 0x20007edc, C r0 = 0x08270bd4, Rust r0 = 0x20007ab8
— the real 0x0826e820 returns a pointer into the
frame+732 struct, so the return value is frame-address
derived. The C twin's frame was a `static` (blob-region
absolute address, outside the stack window the runner
normalises); the Rust port's frame is a stack local
(Task JU frame-model fix). The C frame is now a stack
local too; directed leg then passes 3/3 in both legs and
the full re-gate is exact-hold. Codes 0–2 were unaffected
(their returns are constant 0, which is why the static
frame never showed before).

Sources: C twin restored at the in-tree path fn_diff
prefers, `src/app/0827/app_fn_08270758.c` (the lz cache
text plus this fix); Rust `src/rust/fn_08270758.rs`
(header understanding corrected). Post-fix blobs
(fn_diff compile path, `blob-after.txt`): C 400 B, Rust
460 B; both call 0x082665c0 ×2, 0x08309de0 and 0x0826e820
with BL on the code-3 arm.

## Record 2 — 0x08236162: compiled sibcall removed (both blobs)

Source level was CLEAN (ASM-AUDIT-P1K2 §3); the defect
was only in the compiled exit form on the a0 == 0 path.
Fix per the P1-H/P1-L form, in both sources: the frame
(the C's local array / the port's MaybeUninit storage)
is now declared and zeroed before the branch, the
`ext_082360ec(1, 0, 1, a3)` result is bound, the frame
word at +984 is volatile-reloaded after the call, and
the bound result is returned — so the frame stays live
across the call and neither compiler can sibling-call
the site. The zeroing prelude moving ahead of the branch
is unobservable: the frame address never escapes on the
a0 == 0 path in either source.

Blob verification post-fix (`blob-after.txt`, fn_diff
compile path): all four 0x082360ec call sites across the
two blobs are `bl` (C blob @0x8236182 and @0x8236198;
Rust blob @0x823618e and @0x82361d8) and there is no
`b.w` anywhere in either blob — specifically no tail
`b.w 0x082360ec` on the a0 == 0 path, where the pre-fix
C blob had `b.w 0x82360ec` @0x0823617a after frame
teardown and the Rust blob had `b.w 0x82360ec`
@0x082362ec from its frameless block. C blob 120 B, Rust
blob 134 B. Sources: C twin restored at
`src/app/0823/app_fn_08236162.c`; Rust
`src/rust/fn_08236162.rs` (adds the `read_frame_word`
helper, the 0x081dd528 pattern).

## Re-verification (fresh runs, this phase; `p1l3/verify.py`)

P1-J2 recipe (NY rs=o3, c=o2), production Blood daemon,
caves from `p1j2/account-<tag>.json`:

- 0x08270758: relocated gate 60/60 comparable, 0
  failures, blocks 6/6, exact_hold True (11.2 s);
  relocated fn_diff IDENTICAL, 190 comparable,
  joint_fail(a+b) = 0 (46.6 s); in-place gate 60/60, 0
  failures, blocks 6/6 (11.5 s); in-place fn_diff
  IDENTICAL, 190, joint 0 (48.1 s). Pre-fix: 58/59, 1
  failure, blocks 4/6, joint 1.
- 0x08236162: relocated gate 35/35, 0 failures, blocks
  4/4, exact_hold True (6.7 s); relocated fn_diff
  IDENTICAL, 97 comparable, joint_fail(a+b) = 0
  (25.1 s); in-place gate 35/35, 0 failures, blocks 4/4
  (6.9 s); in-place fn_diff IDENTICAL, 97, joint 0
  (25.4 s). Pre-fix: 34/35, 1 failure, blocks 3/4,
  joint 2.

Skipped: no re-audit of the other 58 P1-K2 records (out
of scope; P1-K2 cleared them). The one transcription
judgement call — the second 0x082665c0 call's leftover
r3, passed as 1 in both sources — is named above; no
corpus case distinguishes it, and stock itself leaves
the register to the first callee's clobber.
