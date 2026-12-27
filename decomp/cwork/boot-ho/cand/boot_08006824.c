/*
 * boot_08006824 — boot region, flash 0x08006824, entry of shared-body
 * unit span [0x080067E0, 0x080068B0).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08006824  orrs.w r2, r0, r1
 *   0x08006828  it eq
 *   0x0800682a  bx lr
 *   0x0800682c  mov.w r3, #0
 *   0x08006830  b #0x8006848
 *   0x08006848  movs.w ip, r1
 *   0x0800684c  ittt eq
 *   0x0800684e  mov ip, r0
 *   0x08006850  mov r1, r0
 *   0x08006852  movs r0, #0
 *   0x08006854  orr r3, r3, #0x5b000000
 *   0x08006858  it eq
 *   0x0800685a  sub.w r3, r3, #0x10000000
 *   0x0800685e  sub.w r3, r3, #0x800000
 *   0x08006862  clz r2, ip
 *   0x08006866  subs r2, #8
 *   0x08006868  sub.w r3, r3, r2, lsl #23
 *   0x0800686c  blt #0x8006890
 *   0x0800686e  lsl.w ip, r1, r2
 *   0x08006872  add r3, ip
 *   0x08006874  lsl.w ip, r0, r2
 *   0x08006878  rsb.w r2, r2, #0x20
 *   0x0800687c  cmp.w ip, #-0x80000000
 *   0x08006880  lsr.w r2, r0, r2
 *   0x08006884  adc.w r0, r3, r2
 *   0x08006888  it eq
 *   0x0800688a  bic r0, r0, #1
 *   0x0800688e  bx lr
 *   0x08006890  add.w r2, r2, #0x20
 *   0x08006894  lsl.w ip, r1, r2
 *   0x08006898  rsb.w r2, r2, #0x20
 *   0x0800689c  orrs.w r0, r0, ip, lsl #1
 *   0x080068a0  lsr.w r2, r1, r2
 *   0x080068a4  adc.w r0, r3, r2
 *   0x080068a8  it eq
 *   0x080068aa  bic.w r0, r0, ip, lsr #31
 *   0x080068ae  bx lr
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
__attribute__((section(".text.func_08006824"), used))
uint32_t boot_08006824(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08006824;
L08006824:
    r2 = (r0 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        return r0;
    }
L0800682c:
    r3 = 0x00000000u;
    goto L08006848;
L08006848:
    r12 = r1;
    _res = r12;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r12 = r0;
    }
    if (fZ) {
        r1 = r0;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    r3 = (r3 | 0x5B000000u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = r3 - 0x10000000u;
    }
    r3 = r3 - 0x00800000u;
    r2 = r12 ? (uint32_t)__builtin_clz(r12) : 32u;
    { int64_t _d = (int64_t)(r2) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000008u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r3 - sh_lsl(r2, 23u);
    if ((fN != fV)) goto L08006890;
L0800686e:
    r12 = r1 << (r2 & 0xFFu);
    r3 = r3 + r12;
    r12 = r0 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    { int64_t _d = (int64_t)(r12) - (0x80000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x80000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~0x00000001u);
    }
    return r0;
L08006890:
    r2 = r2 + 0x00000020u;
    r12 = r1 << (r2 & 0xFFu);
    r2 = 0x00000020u - r2;
    r0 = (r0 | sh_lsl(r12, 1u));
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r1 >> (r2 & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; }
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = (r0 & ~sh_lsr(r12, 31u));
    }
    return r0;
    return r0;
}
