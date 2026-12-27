/*
 * app_fn_081CA76C -- S865 stock function at 0x081CA76C.
 *
 * C conversion (Task HY, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HY run,
 * 2026-12-27): 46 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 13/13 (full; caller-region blocks of the
 * unit extent — the folded helper's blocks and the
 * cross-row pack tail's blocks are inside the same
 * proof as internal blocks).
 * Mechanism: Task HY: the record is the soft-float double divide of the compiler FP cluster; its proof spans four tasks. Task HT folded its special-case helper 0x081ca8da (own census row) into the unit [0x081ca6b4, 0x081ca93c) — the helper's contract is not AAPCS (adjusted exponents returned in callee-saved r4/r5, exits through the caller's frame) — but the pair runner's entry-anchored original blob refused the fold at the chain level. Task HW built the entry-offset original span (ft_formed.UNIT_LO_RECORDS, floor 0x081ca6b4), clearing the artefact FAIL; the record stood coverage-partial (35 comparable, 10/13). Task HX closed two of the three uncovered arms with derived DIRECTED_REGS cases (43 comparable, 12/13); the last block, 0x081ca8c8 (the gradual-underflow arm), exits only by the branch at 0x081ca8d2 into the shared pack tail at 0x081ca5f6 — inside the sibling row 0x081ca518's span, below the unit floor — where the runner's out-of-span completion resumed at PC := LR with LR clobbered to 0, so the three underflow cases fault-skipped (trace-convicted, RESULTS-HX §1). Task HY takes Route A, the cross-row fold: the candidate's descent floor and the original's span floor both drop to the tail head 0x081ca5f6 (tools/hy_gen.py; HT fold gates A-F re-checked, sp-delta fixed point over the widened unit), so both sides execute the tail's real blocks. The tail is compiler-shared code: both entries push {r4,r5,r6,lr} and the tail's pop {r4,r5,r6,pc} exits return through the live entry's stacked LR; the tail contains no call instruction and the declared-callees guard over the widened span is empty. The three HX underflow cases (hx-uf-min / hx-uf-edge / hx-uf-deep) become comparable and pass, and the division loop's own bhi pack arm (0x081ca894) takes the same internal path. The sibling row 0x081ca518's standing is untouched (Task GY rule: a unit proof converts only the row it adjudicates; the sibling stands on its own Task HT proof).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend, fold of the internal helper and the
 * cross-row pack tail rendered as internal blocks);
 * source of record for the proof is
 * cwork/hy-gen/sim/fn_081ca76c__081ca76c.c.
 */
#include <stdint.h>
#include <stddef.h>


static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t fn_081ca76c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    uint32_t _fold_ret = 0; (void)_fold_ret;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081ca76c;
L081ca5f6:
    if ((!fZ && (fN == fV))) goto L081ca750;
L081ca5fa:
    { uint64_t _s = (uint64_t)(r4) + (0x00000036u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000036u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r0 = 0x00000000u;
    }
    if ((fZ || (fN != fV))) {
        r1 = (r1 & 0x80000000u);
    }
    if ((fZ || (fN != fV))) {
        r4 = *(uint32_t *)(_frame + 1008);
        r5 = *(uint32_t *)(_frame + 1012);
        r6 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca608:
    r4 = 0x00000000u - r4;
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L081ca67c;
L081ca610:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L081ca64c;
L081ca614:
    r4 = r4 + 0x00000014u;
    r5 = 0x00000020u - r4;
    r3 = r0 << (r5 & 0xFFu);
    r0 = r0 >> (r4 & 0xFFu);
    r2 = r1 << (r5 & 0xFFu);
    r0 = (r0 | r2);
    r2 = (r1 & 0x80000000u);
    r1 = (r1 & ~0x80000000u);
    { uint64_t _s = (uint64_t)(r0) + (sh_lsr(r3, 31u));
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((sh_lsr(r3, 31u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r6 = r1 >> (r4 & 0xFFu);
    { uint64_t _s = (uint64_t)(r2) + (r6) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    lr_ = (lr_ | sh_lsl(r3, 1u));
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r3, 31u));
    }
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca64c:
    r4 = 0x0000000Cu - r4;
    r5 = 0x00000020u - r4;
    r3 = r0 << (r4 & 0xFFu);
    r0 = r0 >> (r5 & 0xFFu);
    r2 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r2);
    r1 = (r1 & 0x80000000u);
    { uint64_t _s = (uint64_t)(r0) + (sh_lsr(r3, 31u));
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((sh_lsr(r3, 31u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000000u) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    lr_ = (lr_ | sh_lsl(r3, 1u));
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r3, 31u));
    }
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca67c:
    r5 = 0x00000020u - r4;
    r2 = r0 << (r5 & 0xFFu);
    lr_ = (lr_ | r2);
    r3 = r0 >> (r4 & 0xFFu);
    r2 = r1 << (r5 & 0xFFu);
    r3 = (r3 | r2);
    r0 = r1 >> (r4 & 0xFFu);
    r1 = (r1 & 0x80000000u);
    r2 = r1 >> (r4 & 0xFFu);
    r0 = (r0 & ~r2);
    r0 = r0 + sh_lsr(r3, 31u);
    lr_ = (lr_ | sh_lsl(r3, 1u));
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r3, 31u));
    }
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca6b4:
    _res = (r4 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca6da;
L081ca6ba:
    r6 = (r1 & 0x80000000u);
L081ca6be:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r4 - 0x00000001u;
    }
    if (fZ) goto L081ca6be;
L081ca6ce:
    r1 = (r1 | r6);
    _res = (r5 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        switch (_fold_ret) {
        case 0x081ca78c: goto L081ca78c;
        default: return r0; }
    }
L081ca6da:
    r6 = (r3 & 0x80000000u);
L081ca6de:
    r2 = sh_lsl(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r3) + (r3) + fC;
      _res = (uint32_t)_s; }
    r3 = _res;
    _res = (r3 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = r5 - 0x00000001u;
    }
    if (fZ) goto L081ca6de;
L081ca6ee:
    r3 = (r3 | r6);
    switch (_fold_ret) {
    case 0x081ca78c: goto L081ca78c;
    default: return r0; }
L081ca710:
    r1 = (r1 ^ r3);
    r1 = (r1 & 0x80000000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca74c:
    r1 = (r1 ^ r3);
L081ca750:
    r1 = (r1 & 0x80000000u);
    r1 = (r1 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca762:
    r1 = (r1 | 0x7F000000u);
    r1 = (r1 | 0x00F80000u);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca76c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r12 = 0x000000FFu;
    r12 = (r12 | 0x00000700u);
    r4 = (r12 & sh_lsr(r1, 20u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = (r12 & sh_lsr(r3, 20u));
        _res = r5;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        _res = (r4 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        _res = (r5 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) {
        _fold_ret = 0x081ca78c;
        goto L081ca8da;
    }
L081ca78c:
    r4 = r4 - r5;
    lr_ = (r1 ^ r3);
    r5 = (r2 | sh_lsl(r3, 12u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 << (0x0000000Cu & 0xFFu);
    if (fZ) goto L081ca8b0;
L081ca7a0:
    r3 = r3 << (0x0000000Cu & 0xFFu);
    r5 = 0x10000000u;
    r3 = (r5 | sh_lsr(r3, 4u));
    r3 = (r3 | sh_lsr(r2, 24u));
    r2 = r2 << (0x00000008u & 0xFFu);
    r5 = (r5 | sh_lsr(r1, 4u));
    r5 = (r5 | sh_lsr(r0, 24u));
    r6 = r0 << (0x00000008u & 0xFFu);
    r1 = (lr_ & 0x80000000u);
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        { int64_t _d = (int64_t)(r6) - (r2);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    { uint64_t _s = (uint64_t)(r4) + (0x000000FDu) + fC;
      _res = (uint32_t)_s; }
    r4 = _res;
    r4 = r4 + 0x00000300u;
    if (fC) goto L081ca7da;
L081ca7d4:
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
L081ca7da:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; }
    r5 = _res;
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
    r0 = 0x00100000u;
    r12 = 0x00080000u;
L081ca7ee:
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r6 - r2;
    }
    if (fC) {
        r5 = lr_;
    }
    if (fC) {
        r0 = (r0 | r12);
    }
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r6 - r2;
    }
    if (fC) {
        r5 = lr_;
    }
    if (fC) {
        r0 = (r0 | sh_lsr(r12, 1u));
    }
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r6 - r2;
    }
    if (fC) {
        r5 = lr_;
    }
    if (fC) {
        r0 = (r0 | sh_lsr(r12, 2u));
    }
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    { int64_t _d = (int64_t)(r5) - (r3) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r6 - r2;
    }
    if (fC) {
        r5 = lr_;
    }
    if (fC) {
        r0 = (r0 | sh_lsr(r12, 3u));
    }
    lr_ = (r5 | r6);
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ca880;
L081ca84e:
    r5 = r5 << (0x00000004u & 0xFFu);
    r5 = (r5 | sh_lsr(r6, 28u));
    r6 = r6 << (0x00000004u & 0xFFu);
    r3 = r3 << (0x00000003u & 0xFFu);
    r3 = (r3 | sh_lsr(r2, 29u));
    r2 = r2 << (0x00000003u & 0xFFu);
    r12 = sh_lsr(r12, 0x00000004u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca7ee;
L081ca86c:
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca88a;
L081ca872:
    r1 = (r1 | r0);
    r0 = 0x00000000u;
    r12 = 0x80000000u;
    goto L081ca7ee;
L081ca880:
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = (r1 | r0);
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
L081ca88a:
    { int64_t _d = (int64_t)(r4) - (0x000000FDu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FDu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        { int64_t _d = (int64_t)(r12) - (0x00000700u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r12) ^ (0x00000700u)) & ((r12) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if ((fC && !fZ)) goto L081ca5f6;
L081ca898:
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        { int64_t _d = (int64_t)(r6) - (r2);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r12 = _res;
    }
    if (fZ) {
        r12 = sh_lsr(r0, 0x00000001u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    { uint64_t _s = (uint64_t)(r0) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (sh_lsl(r4, 20u)) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca8b0:
    lr_ = (lr_ & 0x80000000u);
    r1 = (lr_ | sh_lsr(r1, 12u));
    { uint64_t _s = (uint64_t)(r4) + (sh_lsr(r12, 1u));
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((sh_lsr(r12, 1u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        { int64_t _d = (int64_t)(r12) - (r4);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r12) ^ (r4)) & ((r12) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r5 = _res;
    }
    if ((!fZ && (fN == fV))) {
        r1 = (r1 | sh_lsl(r4, 20u));
    }
    if ((!fZ && (fN == fV))) {
        r4 = *(uint32_t *)(_frame + 1008);
        r5 = *(uint32_t *)(_frame + 1012);
        r6 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca8c8:
    r1 = (r1 | 0x00100000u);
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081ca5f6;
L081ca8da:
    r5 = (r12 & sh_lsr(r3, 20u));
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        _res = (r5 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L081ca762;
L081ca8ec:
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca908;
L081ca8f2:
    r4 = (r0 | sh_lsl(r1, 12u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca762;
L081ca8fa:
    _res = (r5 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca74c;
L081ca902:
    r0 = r2;
    r1 = r3;
    goto L081ca762;
L081ca908:
    _res = (r5 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca91c;
L081ca90e:
    r5 = (r2 | sh_lsl(r3, 12u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L081ca710;
L081ca916:
    r0 = r2;
    r1 = r3;
    goto L081ca762;
L081ca91c:
    r6 = (r0 | sh_lsl(r1, 1u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = (r2 | sh_lsl(r3, 1u));
        _res = r6;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) goto L081ca6b4;
L081ca92a:
    r4 = (r0 | sh_lsl(r1, 1u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca74c;
L081ca932:
    r5 = (r2 | sh_lsl(r3, 1u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca710;
L081ca93a:
    goto L081ca762;
    return r0;
}
