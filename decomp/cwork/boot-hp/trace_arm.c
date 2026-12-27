#include <stdint.h>
#include <stddef.h>
__attribute__((section(".trbuf"))) uint32_t tr_buf[1024];
uint32_t ext_08006592(uint32_t, uint32_t, uint32_t, uint32_t);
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
__attribute__((section(".text.func_08006424"), used))
uint32_t boot_08006424(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08006424;
L080062ae:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x080062aeu; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    if ((!fZ && (fN == fV))) goto L08006408;
L080062b2:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x080062b2u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
L080062c0:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x080062c0u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    r4 = 0x00000000u - r4;
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((fN == fV)) goto L08006334;
L080062c8:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x080062c8u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if ((!fZ && (fN == fV))) goto L08006304;
L080062cc:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x080062ccu; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
L08006304:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006304u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
L08006334:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006334u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
L08006408:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006408u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    r1 = (r1 & 0x80000000u);
    r1 = (r1 | 0x7F000000u);
    r1 = (r1 | 0x00F00000u);
    r0 = 0x00000000u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08006424:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006424u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
        r0 = ext_08006592(r0, r1, r2, r3);
    }
    r4 = r4 - r5;
    lr_ = (r1 ^ r3);
    r5 = (r2 | sh_lsl(r3, 12u));
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 << (0x0000000Cu & 0xFFu);
    if (fZ) goto L08006568;
L08006458:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006458u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
    if (fC) goto L08006492;
L0800648c:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x0800648cu; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    r3 = sh_lsr(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_rrx(r2, fC);
L08006492:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006492u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
L080064a6:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x080064a6u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
    if (fZ) goto L08006538;
L08006506:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006506u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
    if (!fZ) goto L080064a6;
L08006524:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006524u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08006542;
L0800652a:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x0800652au; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    r1 = (r1 | r0);
    r0 = 0x00000000u;
    r12 = 0x80000000u;
    goto L080064a6;
L08006538:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006538u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    _res = (r1 & 0x00100000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r1 = (r1 | r0);
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
L08006542:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006542u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
    if ((fC && !fZ)) goto L080062ae;
L08006550:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006550u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
L08006568:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006568u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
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
L08006580:
    { unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x08006580u; tr_buf[_ti+2] = r0; tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }
    r1 = (r1 | 0x00100000u);
    lr_ = 0x00000000u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L080062ae;
    return r0;
}
