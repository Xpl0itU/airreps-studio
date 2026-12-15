/*
 * func_08293a88 — S865 CM4 image, flash 0x08293A88, 72 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08293a88  push {r4, lr}
 *   0x08293a8a  mov r4, r0
 *   0x08293a8c  bl #0x82832d0
 *   0x08293a90  ldr r3, [pc, #0x3c]
 *   0x08293a92  ldr r3, [r3]
 *   0x08293a94  ldrb r3, [r3, #8]
 *   0x08293a96  lsls r3, r3, #0x1f
 *   0x08293a98  bmi #0x8293aa2
 *   0x08293a9a  bl #0x82832ec
 *   0x08293a9e  ldr r0, [pc, #0x34]
 *   0x08293aa0  pop {r4, pc}
 *   0x08293aa2  cbnz r4, #0x8293aac
 *   0x08293aa4  bl #0x82832ec
 *   0x08293aa8  ldr r0, [pc, #0x2c]
 *   0x08293aaa  b #0x8293aa0
 *   0x08293aac  ldrb.w r3, [r4, #0xa4]
 *   0x08293ab0  and r3, r3, #7
 *   0x08293ab4  cmp r3, #2
 *   0x08293ab6  beq #0x8293ac0
 *   0x08293ab8  bl #0x82832ec
 *   0x08293abc  ldr r0, [pc, #0x1c]
 *   0x08293abe  b #0x8293aa0
 *   0x08293ac0  add.w r0, r4, #0x48
 *   0x08293ac4  bl #0x8279f7c
 *   0x08293ac8  bl #0x82832ec
 *   0x08293acc  movs r0, #0
 *   0x08293ace  b #0x8293aa0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08279f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08293a88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08293a88;
L08293a88:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x142087A0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08293aa2;
L08293a9a:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x38000006u;
L08293aa0:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08293aa2:
    if (r4 != 0) goto L08293aac;
L08293aa4:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x38000001u;
    goto L08293aa0;
L08293aac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r3 = (r3 & 0x00000007u);
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08293ac0;
L08293ab8:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L08293aa0;
L08293ac0:
    r0 = r4 + 0x00000048u;
    r0 = ext_08279f7c(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08293aa0;
    return r0;
}
