/*
 * func_082772e0 — S865 CM4 image, flash 0x082772E0, 172 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082772e0  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x082772e2  mov r5, r0
 *   0x082772e4  bl #0x82832d0
 *   0x082772e8  ldrb r3, [r5]
 *   0x082772ea  ldr r1, [pc, #0xa0]
 *   0x082772ec  ldr r0, [pc, #0xa0]
 *   0x082772ee  movs r2, #1
 *   0x082772f0  bl #0x81fc2e4
 *   0x082772f4  ldrb r3, [r5]
 *   0x082772f6  str.w r5, [sp, #3]
 *   0x082772fa  add.w r1, r3, r3, lsl #2
 *   0x082772fe  add.w r1, r3, r1, lsl #1
 *   0x08277302  lsls r1, r1, #1
 *   0x08277304  adds r1, #1
 *   0x08277306  uxtb r1, r1
 *   0x08277308  strb.w r1, [sp, #2]
 *   0x0827730c  movw r6, #0xc11
 *   0x08277310  adds r1, #4
 *   0x08277312  movs r0, #0
 *   0x08277314  strh.w r6, [sp]
 *   0x08277318  bl #0x8281af0
 *   0x0827731c  mov r4, r0
 *   0x0827731e  cbz r0, #0x8277376
 *   0x08277320  movs r2, #3
 *   0x08277322  mov r1, sp
 *   0x08277324  adds r7, r4, #4
 *   0x08277326  adds r0, #1
 *   0x08277328  bl #0x8283798
 *   0x0827732c  ldrb.w r2, [sp, #2]
 *   0x08277330  movs r1, #0
 *   0x08277332  mov r0, r7
 *   0x08277334  bl #0x828380c
 *   0x08277338  mov r1, r5
 *   0x0827733a  movs r2, #1
 *   0x0827733c  mov r0, r7
 *   0x0827733e  bl #0x8283798
 *   0x08277342  ldrb.w r2, [sp, #2]
 *   0x08277346  ldr.w r1, [r5, #1]
 *   0x0827734a  subs r2, #1
 *   0x0827734c  adds r0, r4, #5
 *   0x0827734e  bl #0x8283798
 *   0x08277352  ldr r3, [pc, #0x40]
 *   0x08277354  movs r2, #0
 *   0x08277356  mov r1, r4
 *   0x08277358  mov r0, r6
 *   0x0827735a  bl #0x826c668
 *   0x0827735e  mov r5, r0
 *   0x08277360  cbz r0, #0x8277370
 *   0x08277362  ldr r2, [pc, #0x34]
 *   0x08277364  movs r3, #0xa7
 *   0x08277366  sub.w r1, r4, #0x13
 *   0x0827736a  movs r0, #0
 *   0x0827736c  bl #0x82824b0
 *   0x08277370  bl #0x82832ec
 *   0x08277374  b #0x8277386
 *   0x08277376  mov r2, r0
 *   0x08277378  ldr r1, [pc, #0x20]
 *   0x0827737a  ldr r0, [pc, #0x14]
 *   0x0827737c  ldr r5, [pc, #0x20]
 *   0x0827737e  bl #0x81fc310
 *   0x08277382  bl #0x82832ec
 *   0x08277386  mov r0, r5
 *   0x08277388  add sp, #0xc
 *   0x0827738a  pop {r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082772e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082772e0;
L082772e0:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x06047643u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r5;
    r1 = r3 + sh_lsl(r3, 2u);
    r1 = r3 + sh_lsl(r1, 1u);
    r1 = sh_lsl(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r1;
    r6 = 0x0C11u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r6;
    r0 = ext_08281af0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08277376;
L08277320:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 994));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r1 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 994));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x08276C1Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r6;
    r0 = ext_0826c668(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08277370;
L08277362:
    r2 = 0x0832C64Au;
    r3 = 0x000000A7u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 - 0x00000013u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
L08277370:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08277386;
L08277376:
    r2 = r0;
    r1 = 0x060475F9u;
    r0 = 0x0830F803u;
    r5 = 0x03FFFFF2u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L08277386:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
