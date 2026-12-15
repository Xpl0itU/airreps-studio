/*
 * func_0821ff1c — S865 CM4 image, flash 0x0821FF1C, 72 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821ff1c  push {r4, lr}
 *   0x0821ff1e  ldr r1, [pc, #0x44]
 *   0x0821ff20  mov r4, r0
 *   0x0821ff22  mov r3, r0
 *   0x0821ff24  movs r2, #1
 *   0x0821ff26  ldr r0, [pc, #0x40]
 *   0x0821ff28  bl #0x8309260
 *   0x0821ff2c  lsls r1, r4, #0x1e
 *   0x0821ff2e  beq #0x821ff60
 *   0x0821ff30  bl #0x82832d0
 *   0x0821ff34  ldr r3, [pc, #0x34]
 *   0x0821ff36  tst.w r4, #1
 *   0x0821ff3a  itt ne
 *   0x0821ff3c  movs r2, #2
 *   0x0821ff3e  strb r2, [r3, #4]
 *   0x0821ff40  lsls r2, r4, #0x1e
 *   0x0821ff42  itt mi
 *   0x0821ff44  movs r2, #2
 *   0x0821ff46  strb r2, [r3, #0xc]
 *   0x0821ff48  ldrb r3, [r3]
 *   0x0821ff4a  cbnz r3, #0x821ff54
 *   0x0821ff4c  bl #0x821e998
 *   0x0821ff50  bl #0x8271488
 *   0x0821ff54  bl #0x821fc88
 *   0x0821ff58  bl #0x82832ec
 *   0x0821ff5c  movs r0, #0
 *   0x0821ff5e  pop {r4, pc}
 *   0x0821ff60  ldr r0, [pc, #0xc]
 *   0x0821ff62  b #0x821ff5e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821fc88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271488(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_0821ff1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821ff1c;
L0821ff1c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x060831E6u;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C88u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = sh_lsl(r4, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L0821ff60;
L0821ff30:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x14234754u;
    _res = (r4 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000002u;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    }
    r2 = sh_lsl(r4, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r2 = 0x00000002u;
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r2;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 != 0) goto L0821ff54;
L0821ff4c:
    r0 = ext_0821e998(r0, r1, r2, r3);
    r0 = ext_08271488(r0, r1, r2, r3);
L0821ff54:
    r0 = ext_0821fc88(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821ff5e:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821ff60:
    r0 = 0x03FFFFF1u;
    goto L0821ff5e;
    return r0;
}
