/*
 * fn_08294370 — S865 CM4 image, flash 0x08294370, 104 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08294370  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08294374  sub sp, #0x68
 *   0x08294376  add r7, sp, #8
 *   0x08294378  mov r4, r0
 *   0x0829437a  mov r5, r1
 *   0x0829437c  bl #0x82832d0
 *   0x08294380  movs r2, #0x60
 *   0x08294382  movs r1, #0
 *   0x08294384  mov r0, r7
 *   0x08294386  bl #0x82665c0
 *   0x0829438a  mov r1, r4
 *   0x0829438c  ldr r2, [pc, #0x48]
 *   0x0829438e  mov r0, r7
 *   0x08294390  bl #0x8285974
 *   0x08294394  movs r4, #0
 *   0x08294396  mov r6, r0
 *   0x08294398  uxtb r3, r4
 *   0x0829439a  cmp r6, r3
 *   0x0829439c  bhi #0x82943a2
 *   0x0829439e  movs r4, #0
 *   0x082943a0  b #0x82943be
 *   0x082943a2  ldr.w r0, [r7, r4, lsl #2]
 *   0x082943a6  bl #0x8285f2c
 *   0x082943aa  cmp r0, r5
 *   0x082943ac  mov r8, r4
 *   0x082943ae  add.w r4, r4, #1
 *   0x082943b2  bne #0x8294398
 *   0x082943b4  add r3, sp, #0x68
 *   0x082943b6  add.w r8, r3, r8, lsl #2
 *   0x082943ba  ldr r4, [r8, #-0x60]
 *   0x082943be  ldr r1, [pc, #0x1c]
 *   0x082943c0  ldr r0, [pc, #0x1c]
 *   0x082943c2  str r4, [sp]
 *   0x082943c4  mov r3, r5
 *   0x082943c6  movs r2, #2
 *   0x082943c8  bl #0x81fc2e4
 *   0x082943cc  bl #0x82832ec
 *   0x082943d0  mov r0, r4
 *   0x082943d2  add sp, #0x68
 *   0x082943d4  pop.w {r4, r5, r6, r7, r8, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285f2c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08294370(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08294370;
L08294370:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000008u;
    r4 = r0;
    r5 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r2 = 0x00000060u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x082947F5u;
    r0 = r7;
    r0 = ext_08285974(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
L08294398:
    r3 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082943a2;
L0829439e:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082943be;
L082943a2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + (r4 << 2)));
    r0 = ext_08285f2c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r4;
    r4 = r4 + 0x00000001u;
    if (!fZ) goto L08294398;
L082943b4:
    r3 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000068u;
    r8 = r3 + sh_lsl(r8, 2u);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -96));
L082943be:
    r1 = 0x06029C74u;
    r0 = 0x0830F7C8u;
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r4;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
