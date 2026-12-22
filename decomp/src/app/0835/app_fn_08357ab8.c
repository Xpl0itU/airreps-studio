/*
 * app_fn_08357ab8 -- S865 stock function at 0x08357AB8.
 *
 * C conversion (Task GC, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GC run, 2026-12-22): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 3/3 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08357ab8__08357ab8.c.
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
uint32_t fn_08357ab8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08357ab8;
L08357ab8:
    *(uint32_t *)(_frame + 1020) = r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r0 = 0x00000006u;
    }
    if ((fC && !fZ)) {
        r3 = r0 ? (r2 / r0) : 0;
    }
    if ((fC && !fZ)) {
        r3 = r2 - r0 * r3;
    }
    if ((fC && !fZ)) {
        r3 = r3 + r0;
    }
    r0 = 0x14245648u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = r2 & 0xFFu;
    }
    if ((fC && !fZ)) {
        r3 = (r3 & 0x000000FFu);
    }
    r4 = 0x00000034u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4 * r3 + r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint16_t)r2;
    r2 = 0xB0010000u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1028));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1030));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 49)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1032));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint32_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 414));
    r2 = r2 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19)) = (uint8_t)r2;
    r3 = sh_lsl(r2, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08357b14;
L08357b06:
    r1 = 0x083310ABu;
    r0 = 0x0832E881u;
    r4 = *(volatile uint32_t *)((_frame + 1020));
    r2 = 0x000000B6u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L08357b14:
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}
