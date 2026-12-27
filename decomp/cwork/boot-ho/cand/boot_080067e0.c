/*
 * boot_080067e0 — boot region, flash 0x080067E0, entry of shared-body
 * unit span [0x080067E0, 0x080068B0).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080067e0  mvns.w r2, r2, asr #24
 *   0x080067e4  itet ne
 *   0x080067e6  mov r0, r1
 *   0x080067e8  mvns.w r3, r3, asr #24
 *   0x080067ec  mov r1, r0
 *   0x080067ee  lsls r2, r0, #9
 *   0x080067f0  itte eq
 *   0x080067f2  lsls.w r3, r1, #9
 *   0x080067f6  teq.w r0, r1
 *   0x080067fa  orr r0, r0, #0x400000
 *   0x080067fe  bx lr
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
__attribute__((section(".text.func_080067e0"), used))
uint32_t boot_080067e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080067e0;
L080067e0:
    r2 = ~sh_asr(r2, 24u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = r1;
    }
    if (fZ) {
        r3 = ~sh_asr(r3, 24u);
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (!fZ) {
        r1 = r0;
    }
    r2 = sh_lsl(r0, 0x00000009u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = sh_lsl(r1, 0x00000009u);
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    if (fZ) {
        _res = (r0 ^ r1);
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!fZ) {
        r0 = (r0 | 0x00400000u);
    }
    return r0;
    return r0;
}
