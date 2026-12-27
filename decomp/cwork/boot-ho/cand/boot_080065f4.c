/*
 * boot_080065f4 — boot region, flash 0x080065F4, entry of shared-body
 * unit span [0x080065F4, 0x08006834).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080065f4  lsl.w r2, r1, #1
 *   0x080065f8  subs.w r3, r2, #0x70000000
 *   0x080065fc  itt hs
 *   0x080065fe  subs.w ip, r3, #0x200000
 *   0x08006602  rsbs.w ip, ip, #0x1fc00000
 *   0x08006606  bls #0x8006624
 *   0x08006608  and ip, r1, #0x80000000
 *   0x0800660c  lsl.w r2, r0, #3
 *   0x08006610  orr.w r0, ip, r0, lsr #29
 *   0x08006614  cmp.w r2, #-0x80000000
 *   0x08006618  adc.w r0, r0, r3, lsl #2
 *   0x0800661c  it eq
 *   0x0800661e  bic r0, r0, #1
 *   0x08006622  bx lr
 *   0x08006624  tst.w r1, #0x40000000
 *   0x08006628  bne #0x800666e
 *   0x0800662a  adds.w r2, r3, #0x2e00000
 *   0x0800662e  itt lt
 *   0x08006630  and r0, r1, #0x80000000
 *   0x08006634  bx lr
 *   0x08006636  orr r1, r1, #0x100000
 *   0x0800663a  lsr.w r2, r2, #0x15
 *   0x0800663e  rsb.w r2, r2, #0x18
 *   0x08006642  rsb.w ip, r2, #0x20
 *   0x08006646  lsls.w r3, r0, ip
 *   0x0800664a  lsr.w r0, r0, r2
 *   0x0800664e  it ne
 *   0x08006650  orr r0, r0, #1
 *   0x08006654  lsl.w r3, r1, #0xb
 *   0x08006658  lsr.w r3, r3, #0xb
 *   0x0800665c  lsl.w ip, r3, ip
 *   0x08006660  orr.w r0, r0, ip
 *   0x08006664  lsr.w r3, r3, r2
 *   0x08006668  lsl.w r3, r3, #1
 *   0x0800666c  b #0x8006608
 *   0x0800666e  mvns.w r3, r2, asr #21
 *   0x08006672  bne #0x8006684
 *   0x08006674  orrs.w r3, r0, r1, lsl #12
 *   0x08006678  ittt ne
 *   0x0800667a  mov.w r0, #0x7f000000
 *   0x0800667e  orr r0, r0, #0xc00000
 *   0x08006682  bx lr
 *   0x08006684  and r0, r1, #0x80000000
 *   0x08006688  orr r0, r0, #0x7f000000
 *   0x0800668c  orr r0, r0, #0x800000
 *   0x08006690  bx lr
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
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
__attribute__((section(".text.func_080065f4"), used))
uint32_t boot_080065f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080065f4;
L080065f4:
    r2 = r1 << (0x00000001u & 0xFFu);
    { int64_t _d = (int64_t)(r2) - (0x70000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x70000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        { int64_t _d = (int64_t)(r3) - (0x00200000u);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((r3) ^ (0x00200000u)) & ((r3) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r12 = _res;
    }
    if (fC) {
        { int64_t _d = (int64_t)(0x1FC00000u) - (r12);
          _res = (uint32_t)_d; fC = (_d >= 0);
          fV = (int)((((0x1FC00000u) ^ (r12)) & ((0x1FC00000u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r12 = _res;
    }
    if ((!fC || fZ)) goto L08006624;
L08006608:
    r12 = (r1 & 0x80000000u);
    r2 = r0 << (0x00000003u & 0xFFu);
    r0 = (r12 | sh_lsr(r0, 29u));
    { int64_t _d = (int64_t)(r2) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x80000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (sh_lsl(r3, 2u)) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    return r0;
L08006624:
    _res = (r1 & 0x40000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800666e;
L0800662a:
    { uint64_t _s = (uint64_t)(r3) + (0x02E00000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x02E00000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = (r1 & 0x80000000u);
    }
    if ((fN != fV)) {
        return r0;
    }
L08006636:
    r1 = (r1 | 0x00100000u);
    r2 = r2 >> (0x00000015u & 0xFFu);
    r2 = 0x00000018u - r2;
    r12 = 0x00000020u - r2;
    r3 = sh_lsl(r0, r12);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0 >> (r2 & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = (r0 | 0x00000001u);
    }
    r3 = r1 << (0x0000000Bu & 0xFFu);
    r3 = r3 >> (0x0000000Bu & 0xFFu);
    r12 = r3 << (r12 & 0xFFu);
    r0 = (r0 | r12);
    r3 = r3 >> (r2 & 0xFFu);
    r3 = r3 << (0x00000001u & 0xFFu);
    goto L08006608;
L0800666e:
    r3 = ~sh_asr(r2, 21u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08006684;
L08006674:
    r3 = (r0 | sh_lsl(r1, 12u));
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x7F000000u;
    }
    if (!fZ) {
        r0 = (r0 | 0x00C00000u);
    }
    if (!fZ) {
        return r0;
    }
L08006684:
    r0 = (r1 & 0x80000000u);
    r0 = (r0 | 0x7F000000u);
    r0 = (r0 | 0x00800000u);
    return r0;
    return r0;
}
