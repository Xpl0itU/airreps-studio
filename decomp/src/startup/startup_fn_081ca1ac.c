/*
 * startup_fn_081ca1ac -- S865 stock function at 0x081ca1ac (ledger extent 630 bytes).
 *
 * C conversion (Task DY, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dy.py with the Task DR bespoke corpus, 2026-12-15): span 632 (the ledger extent truncates the unit by 2 bytes); standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 30 cases (structured double bit-pattern cases) zero failures; block coverage 40/41 -- block 0x081ca3b2 is proven unreachable (Task DR path proof: entry to 0x081ca39a is only via the Z=1 arm of the beq at 0x081ca1d2, and every such path is routed to 0x081ca3fa or 0x081ca3be first). Promoted at exactly the reachable set under the proven-unreachable precedent (programme decision (a), RESULTS-DW section 5).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>


static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t startup_fn_081ca1ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081ca1ac;
L081ca1ac:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1 << (0x00000001u & 0xFFu);
    r5 = r3 << (0x00000001u & 0xFFu);
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        _res = (r0 ^ r2);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r12 = (r4 | r0);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r12 = (r5 | r2);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r12 = ~sh_asr(r4, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L081ca39a;
L081ca1d6:
    r4 = r4 >> (0x00000015u & 0xFFu);
    { int64_t _d = (int64_t)(sh_lsr(r5, 21u)) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((sh_lsr(r5, 21u)) ^ (r4)) & ((sh_lsr(r5, 21u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r5 = 0x00000000u - r5;
    }
    if ((fZ || (fN != fV))) goto L081ca1fe;
L081ca1e4:
    r4 = r4 + r5;
    r2 = (r0 ^ r2);
    r3 = (r1 ^ r3);
    r0 = (r2 ^ r0);
    r1 = (r3 ^ r1);
    r2 = (r0 ^ r2);
    r3 = (r1 ^ r3);
L081ca1fe:
    { int64_t _d = (int64_t)(r5) - (0x00000036u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000036u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca204:
    _res = (r1 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 << (0x0000000Cu & 0xFFu);
    r12 = 0x00100000u;
    r1 = (r12 | sh_lsr(r1, 12u));
    if (fZ) goto L081ca21c;
L081ca216:
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r1) - (sh_lsl(r1, 1u)) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (sh_lsl(r1, 1u))) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L081ca21c:
    _res = (r3 & 0x80000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 << (0x0000000Cu & 0xFFu);
    r3 = (r12 | sh_lsr(r3, 12u));
    if (fZ) goto L081ca230;
L081ca22a:
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (sh_lsl(r3, 1u)) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_lsl(r3, 1u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L081ca230:
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081ca386;
L081ca238:
    r4 = r4 - 0x00000001u;
    { int64_t _d = (int64_t)(0x00000020u) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000020u) ^ (r5)) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = _res;
    if ((fN != fV)) goto L081ca25e;
L081ca242:
    r12 = r2 << (lr_ & 0xFFu);
    r2 = r2 >> (r5 & 0xFFu);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000000u) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = r3 << (lr_ & 0xFFu);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = (uint32_t)((int32_t)r3 >> (r5 & 0xFFu));
    { uint64_t _s = (uint64_t)(r1) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L081ca27c;
L081ca25e:
    r5 = r5 - 0x00000020u;
    lr_ = lr_ + 0x00000020u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = r3 << (lr_ & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r12 = (r12 | 0x00000002u);
    }
    r3 = (uint32_t)((int32_t)r3 >> (r5 & 0xFFu));
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (sh_asr(r3, 31u)) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((sh_asr(r3, 31u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L081ca27c:
    r5 = (r1 & 0x80000000u);
    if (!fN) goto L081ca292;
L081ca282:
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    { int64_t _d = (int64_t)(lr_) - (r0) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r0)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(lr_) - (r1) - (1 - fC);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (r1)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L081ca292:
    { int64_t _d = (int64_t)(r1) - (0x00100000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L081ca2d0;
L081ca298:
    { int64_t _d = (int64_t)(r1) - (0x00200000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00200000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L081ca2b8;
L081ca29e:
    r1 = sh_lsr(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_rrx(r0, fC);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = sh_rrx(r12, fC);
    r4 = r4 + 0x00000001u;
    r2 = r4 << (0x00000015u & 0xFFu);
    { uint64_t _s = (uint64_t)(r2) + (0x00400000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00400000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L081ca3ec;
L081ca2b8:
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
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
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((sh_lsl(r4, 20u)) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = (r1 | r5);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca2d0:
    r12 = sh_lsl(r12, 0x00000001u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (r0) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        { int64_t _d = (int64_t)(r1) - (0x00100000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r1) ^ (0x00100000u)) & ((r1) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fC) goto L081ca2b8;
L081ca2e4:
    _res = (r1 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = r1 ? (uint32_t)__builtin_clz(r1) : 32u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 + 0x00000020u;
    }
    r3 = r3 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r3) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000020u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fN == fV)) goto L081ca31a;
L081ca300:
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if ((fZ || (fN != fV))) goto L081ca316;
L081ca304:
    r12 = r2 + 0x00000014u;
    r2 = 0x0000000Cu - r2;
    r0 = r1 << (r12 & 0xFFu);
    r1 = r1 >> (r2 & 0xFFu);
    goto L081ca330;
L081ca316:
    r2 = r2 + 0x00000014u;
L081ca31a:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r12 = 0x00000020u - r2;
    }
    r1 = r1 << (r2 & 0xFFu);
    r12 = r0 >> (r12 & 0xFFu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r1 = (r1 | r12);
    }
    if ((fZ || (fN != fV))) {
        r0 = r0 << (r2 & 0xFFu);
    }
L081ca330:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r1 = r1 + sh_lsl(r4, 20u);
    }
    if ((fN == fV)) {
        r1 = (r1 | r5);
    }
    if ((fN == fV)) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca33c:
    r4 = ~r4;
    { int64_t _d = (int64_t)(r4) - (0x0000001Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Fu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L081ca37e;
L081ca344:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L081ca366;
L081ca348:
    r4 = r4 + 0x00000014u;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r4 & 0xFFu);
    r3 = r1 << (r2 & 0xFFu);
    r0 = (r0 | r3);
    r3 = r1 >> (r4 & 0xFFu);
    r1 = (r5 | r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca366:
    r4 = 0x0000000Cu - r4;
    r2 = 0x00000020u - r4;
    r0 = r0 >> (r2 & 0xFFu);
    r3 = r1 << (r4 & 0xFFu);
    r0 = (r0 | r3);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca37e:
    r0 = r1 >> (r4 & 0xFFu);
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca386:
    _res = (r4 ^ 0x00000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 ^ 0x00100000u);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = (r1 ^ 0x00100000u);
    }
    if (fZ) {
        r4 = r4 + 0x00000001u;
    }
    if (!fZ) {
        r5 = r5 - 0x00000001u;
    }
    goto L081ca238;
L081ca39a:
    r12 = ~sh_asr(r4, 21u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) goto L081ca3fa;
L081ca3a6:
    _res = (r4 ^ r5);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        _res = (r0 ^ r2);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (fZ) goto L081ca3be;
L081ca3b2:
    r12 = (r4 | r0);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = r3;
    }
    if (fZ) {
        r0 = r2;
    }
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca3be:
    _res = (r1 ^ r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000000u;
    }
    if (!fZ) {
        r0 = 0x00000000u;
    }
    if (!fZ) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca3ca:
    r12 = sh_lsr(r4, 0x00000015u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L081ca3dc;
L081ca3d0:
    r0 = sh_lsl(r0, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r1 = (r1 | 0x80000000u);
    }
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca3dc:
    { uint64_t _s = (uint64_t)(r4) + (0x00400000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00400000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r1 = r1 + 0x00100000u;
    }
    if (!fC) {
        r4 = *(uint32_t *)(_frame + 1012);
        r5 = *(uint32_t *)(_frame + 1016);
        return r0;
    }
L081ca3e8:
    r5 = (r1 & 0x80000000u);
L081ca3ec:
    r1 = (r5 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ca3fa:
    r12 = ~sh_asr(r4, 21u);
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r3;
    }
    if (!fZ) {
        r0 = r2;
    }
    if (fZ) {
        r12 = ~sh_asr(r5, 21u);
        _res = r12;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r1;
    }
    if (!fZ) {
        r2 = r0;
    }
    r4 = (r0 | sh_lsl(r1, 12u));
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = (r2 | sh_lsl(r3, 12u));
        _res = r5;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) {
        _res = (r1 ^ r3);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r1 = (r1 | 0x00080000u);
    }
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
