/*
 * func_08210ae8 — S865 CM4 image, flash 0x08210AE8, 40 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08210ae8  ldr r2, [pc, #0x24]
 *   0x08210aea  push {r4, lr}
 *   0x08210aec  movs r3, #5
 *   0x08210aee  movs r4, #0
 *   0x08210af0  subs r3, #1
 *   0x08210af2  bne #0x8210b04
 *   0x08210af4  ldr r1, [pc, #0x1c]
 *   0x08210af6  ldr r0, [pc, #0x20]
 *   0x08210af8  mov r3, r4
 *   0x08210afa  movs r2, #1
 *   0x08210afc  bl #0x8309260
 *   0x08210b00  mov r0, r4
 *   0x08210b02  pop {r4, pc}
 *   0x08210b04  ldrh r1, [r2, #0x14]
 *   0x08210b06  lsls r1, r1, #0x1f
 *   0x08210b08  it mi
 *   0x08210b0a  adds r4, #1
 *   0x08210b0c  adds r2, #0xac
 *   0x08210b0e  b #0x8210af0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08210ae8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08210ae8;
L08210ae8:
    r2 = 0x14232D58u;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08210af0:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L08210b04;
L08210af4:
    r1 = 0x060752FBu;
    r0 = 0x08339484u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08210b04:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r1 = sh_lsl(r1, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r4 = r4 + 0x00000001u;
    }
    { uint64_t _s = (uint64_t)(r2) + (0x000000ACu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x000000ACu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08210af0;
    return r0;
}
