/*
 * app_fn_081CA518 -- S865 stock function at 0x081CA518.
 *
 * C conversion (Task HT, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HT run,
 * 2026-12-27): 46 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 15/15 (full; caller-region blocks of the
 * unit extent — the folded helper's blocks are inside
 * the same proof as internal blocks).
 * Mechanism: Task HT: the record is the soft-float double multiply of the compiler FP cluster. At 0x081ca534 it calls its own special-case continuation 0x081ca6f4 (own census row) under a non-AAPCS contract: the helper returns the adjusted exponents in callee-saved r4/r5 (and normalised operands in r0-r3/r6) on its bx lr path, and exits directly through the caller's frame (pop {r4,r5,r6,pc}) on the Inf/NaN/zero paths. The formed chain's AAPCS callee abstraction cannot produce those outputs — the candidate consumed drawn r4/r5 instead (traced: ht-trace-0x081ca518.json; first state divergence is the register file immediately after the call returns). The candidate therefore folds the helper into the unit [0x081ca518, 0x081ca76c) (gen_band fold, gates A-F in ht_gen.py) and the special-operand arms the ladder cannot drive (power-of-two operand, gradual-underflow shift windows, overflow) are covered by declared directed entry-register cases (ft_formed.DIRECTED_REGS). The umlal sites in the body were exonerated by Task HQ's isolation control; FP_HARD is not involved (the family is GP callee-saved state across an abstracted call, not FP registers or the build ABI).
 * Candidate generated locally by tools/gen_band.py
 * (sim backend, fold of the internal helper rendered
 * as internal blocks); source of record for the proof
 * is cwork/ht-gen/sim/fn_081ca518__081ca518.c.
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
uint32_t fn_081ca518(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ca518;
L081ca518:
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
        _fold_ret = 0x081ca538;
        goto L081ca6f4;
    }
L081ca538:
    r4 = r4 + r5;
    r6 = (r1 ^ r3);
    r1 = (r1 & ~sh_lsl(r12, 21u));
    r3 = (r3 & ~sh_lsl(r12, 21u));
    r5 = (r0 | sh_lsl(r1, 12u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = (r2 | sh_lsl(r3, 12u));
        _res = r5;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    r1 = (r1 | 0x00100000u);
    r3 = (r3 | 0x00100000u);
    if (fZ) goto L081ca5cc;
L081ca55a:
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r2; r12 = (uint32_t)_p; lr_ = (uint32_t)(_p >> 32); }
    r5 = 0x00000000u;
    { uint64_t _p = (((uint64_t)r5 << 32) | (uint64_t)lr_) + (uint64_t)r1 * (uint64_t)r2; lr_ = (uint32_t)_p; r5 = (uint32_t)(_p >> 32); }
    r2 = (r6 & 0x80000000u);
    { uint64_t _p = (((uint64_t)r5 << 32) | (uint64_t)lr_) + (uint64_t)r0 * (uint64_t)r3; lr_ = (uint32_t)_p; r5 = (uint32_t)(_p >> 32); }
    r6 = 0x00000000u;
    { uint64_t _p = (((uint64_t)r6 << 32) | (uint64_t)r5) + (uint64_t)r1 * (uint64_t)r3; r5 = (uint32_t)_p; r6 = (uint32_t)(_p >> 32); }
    _res = (r12 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        lr_ = (lr_ | 0x00000001u);
    }
    r4 = r4 - 0x000000FFu;
    { int64_t _d = (int64_t)(r6) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000200u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000300u) - (1 - fC);
      _res = (uint32_t)_d; }
    r4 = _res;
    if (fC) goto L081ca598;
L081ca58e:
    lr_ = sh_lsl(lr_, 0x00000001u);
    _res = lr_;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r5) + (r5) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r6) + (r6) + fC;
      _res = (uint32_t)_s; }
    r6 = _res;
L081ca598:
    r1 = (r2 | sh_lsl(r6, 11u));
    r1 = (r1 | sh_lsr(r5, 21u));
    r0 = r5 << (0x0000000Bu & 0xFFu);
    r0 = (r0 | sh_lsr(lr_, 21u));
    lr_ = lr_ << (0x0000000Bu & 0xFFu);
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
L081ca5b8:
    { int64_t _d = (int64_t)(lr_) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x80000000u)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        lr_ = sh_lsr(r0, 0x00000001u);
        _res = lr_;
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
L081ca5cc:
    r6 = (r6 & 0x80000000u);
    r1 = (r6 | r1);
    r0 = (r0 | r2);
    r1 = (r1 ^ r3);
    { int64_t _d = (int64_t)(r4) - (sh_lsr(r12, 1u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (sh_lsr(r12, 1u))) & ((r4) ^ _res)) >> 31) & 1; }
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
L081ca5ec:
    r1 = (r1 | 0x00100000u);
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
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
        case 0x081ca538: goto L081ca538;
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
    case 0x081ca538: goto L081ca538;
    default: return r0; }
L081ca6f4:
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = (r12 & sh_lsr(r3, 20u));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        _res = (r5 ^ r12);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L081ca71e;
L081ca704:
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
L081ca710:
    r1 = (r1 ^ r3);
    r1 = (r1 & 0x80000000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca71e:
    r6 = (r0 | sh_lsl(r1, 1u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r2;
    }
    if (fZ) {
        r1 = r3;
    }
    if (!fZ) {
        r6 = (r2 | sh_lsl(r3, 1u));
        _res = r6;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L081ca762;
L081ca72e:
    _res = (r4 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca73a;
L081ca734:
    r6 = (r0 | sh_lsl(r1, 12u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca762;
L081ca73a:
    _res = (r5 ^ r12);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081ca74c;
L081ca740:
    r6 = (r2 | sh_lsl(r3, 12u));
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r2;
    }
    if (!fZ) {
        r1 = r3;
    }
    if (!fZ) goto L081ca762;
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
    return r0;
}
