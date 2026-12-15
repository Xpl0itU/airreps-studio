/*
 * func_081ff8a0 — S865 CM4 image, flash 0x081FF8A0, 66 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081ff8a0  push {r0, r1, r2, r4, r5, lr}
 *   0x081ff8a2  mov r4, r0
 *   0x081ff8a4  bl #0x820c25e
 *   0x081ff8a8  bl #0x8221b84
 *   0x081ff8ac  mov r3, r4
 *   0x081ff8ae  mov r5, r0
 *   0x081ff8b0  str r0, [sp]
 *   0x081ff8b2  ldr r1, [pc, #0x30]
 *   0x081ff8b4  ldr r0, [pc, #0x30]
 *   0x081ff8b6  movs r2, #2
 *   0x081ff8b8  bl #0x8309260
 *   0x081ff8bc  lsls r3, r5, #0x1c
 *   0x081ff8be  beq #0x81ff8cc
 *   0x081ff8c0  cbz r4, #0x81ff8cc
 *   0x081ff8c2  bl #0x820c262
 *   0x081ff8c6  ldr r0, [pc, #0x24]
 *   0x081ff8c8  add sp, #0xc
 *   0x081ff8ca  pop {r4, r5, pc}
 *   0x081ff8cc  movs r1, #0xff
 *   0x081ff8ce  cbz r4, #0x81ff8de
 *   0x081ff8d0  movs r0, #1
 *   0x081ff8d2  bl #0x81ff830
 *   0x081ff8d6  bl #0x820c262
 *   0x081ff8da  movs r0, #0
 *   0x081ff8dc  b #0x81ff8c8
 *   0x081ff8de  movs r0, #0
 *   0x081ff8e0  b #0x81ff8d2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c25e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c262(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081ff8a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081ff8a0;
L081ff8a0:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_0820c25e(r0, r1, r2, r3);
    r0 = ext_08221b84(r0, r1, r2, r3);
    r3 = r4;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r1 = 0x06060077u;
    r0 = 0x08338C50u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = sh_lsl(r5, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L081ff8cc;
L081ff8c0:
    if (r4 == 0) goto L081ff8cc;
L081ff8c2:
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L081ff8c8:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081ff8cc:
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r4 == 0) goto L081ff8de;
L081ff8d0:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081ff8d2:
    r0 = ext_081ff830(r0, r1, r2, r3);
    r0 = ext_0820c262(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ff8c8;
L081ff8de:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081ff8d2;
    return r0;
}
