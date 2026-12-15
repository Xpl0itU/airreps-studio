/*
 * func_0821ff74 — S865 CM4 image, flash 0x0821FF74, 64 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821ff74  push {r4, lr}
 *   0x0821ff76  mov r3, r0
 *   0x0821ff78  ldr r1, [pc, #0x38]
 *   0x0821ff7a  mov r4, r0
 *   0x0821ff7c  movs r2, #1
 *   0x0821ff7e  ldr r0, [pc, #0x38]
 *   0x0821ff80  bl #0x8309260
 *   0x0821ff84  movs r0, #0
 *   0x0821ff86  bl #0x82980e0
 *   0x0821ff8a  cbz r0, #0x821ffb0
 *   0x0821ff8c  bl #0x82832d0
 *   0x0821ff90  lsls r2, r4, #0x1f
 *   0x0821ff92  ittt mi
 *   0x0821ff94  ldr r3, [pc, #0x24]
 *   0x0821ff96  movs r2, #0
 *   0x0821ff98  strb r2, [r3, #4]
 *   0x0821ff9a  lsls r3, r4, #0x1e
 *   0x0821ff9c  ittt mi
 *   0x0821ff9e  ldr r3, [pc, #0x1c]
 *   0x0821ffa0  movs r2, #0
 *   0x0821ffa2  strb r2, [r3, #0xc]
 *   0x0821ffa4  bl #0x821fc88
 *   0x0821ffa8  bl #0x82832ec
 *   0x0821ffac  movs r0, #0
 *   0x0821ffae  pop {r4, pc}
 *   0x0821ffb0  ldr r0, [pc, #0xc]
 *   0x0821ffb2  b #0x821ffae
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821fc88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082980e0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_0821ff74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821ff74;
L0821ff74:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r1 = 0x06083223u;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08338C88u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082980e0(r0, r1, r2, r3);
    if (r0 == 0) goto L0821ffb0;
L0821ff8c:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r2 = sh_lsl(r4, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = 0x14234754u;
    }
    if (fN) {
        r2 = 0x00000000u;
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    }
    r3 = sh_lsl(r4, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = 0x14234754u;
    }
    if (fN) {
        r2 = 0x00000000u;
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint8_t)r2;
    }
    r0 = ext_0821fc88(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821ffae:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821ffb0:
    r0 = 0x03FFFFF1u;
    goto L0821ffae;
    return r0;
}
