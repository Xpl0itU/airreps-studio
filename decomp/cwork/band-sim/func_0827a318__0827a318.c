/*
 * func_0827a318 — S865 CM4 image, flash 0x0827A318, 90 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827a318  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x0827a31c  mov r5, r0
 *   0x0827a31e  movs r4, #0
 *   0x0827a320  add r0, sp, #4
 *   0x0827a322  str r4, [sp, #4]
 *   0x0827a324  bl #0x81fd9d0
 *   0x0827a328  mov r1, r5
 *   0x0827a32a  mov r6, r0
 *   0x0827a32c  ldr r0, [pc, #0x44]
 *   0x0827a32e  ldr r7, [pc, #0x48]
 *   0x0827a330  bl #0x81e4e00
 *   0x0827a334  cmp r4, r6
 *   0x0827a336  blo #0x827a33c
 *   0x0827a338  movs r0, #0
 *   0x0827a33a  b #0x827a368
 *   0x0827a33c  ldr r3, [sp, #4]
 *   0x0827a33e  ldr.w r3, [r3, r4, lsl #2]
 *   0x0827a342  mov r0, r7
 *   0x0827a344  ldr r1, [r3, #4]
 *   0x0827a346  bl #0x81e4e00
 *   0x0827a34a  ldr r3, [sp, #4]
 *   0x0827a34c  ldr.w r1, [r3, r4, lsl #2]
 *   0x0827a350  ldr r3, [r1, #4]
 *   0x0827a352  cmp r3, r5
 *   0x0827a354  lsl.w r8, r4, #2
 *   0x0827a358  bne #0x827a36e
 *   0x0827a35a  ldrh r2, [r1, #2]
 *   0x0827a35c  ldr r0, [pc, #0x1c]
 *   0x0827a35e  bl #0x81e4e00
 *   0x0827a362  ldr r3, [sp, #4]
 *   0x0827a364  ldr.w r0, [r3, r8]
 *   0x0827a368  add sp, #8
 *   0x0827a36a  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0827a36e  adds r4, #1
 *   0x0827a370  b #0x827a334
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd9d0(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_0827a318(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L0827a318;
L0827a318:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    *(uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r0 = ext_081fd9d0(r0, r1, r2, r3);
    r1 = r5;
    r6 = r0;
    r0 = 0x0832C7E7u;
    r7 = 0x0832C828u;
    r0 = ext_081e4e00(r0, r1, r2, r3);
L0827a334:
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0827a33c;
L0827a338:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827a368;
L0827a33c:
    r3 = *(uint32_t *)((_frame + 996));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2)));
    r0 = r7;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r3 = *(uint32_t *)((_frame + 996));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2)));
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r4 << (0x00000002u & 0xFFu);
    if (!fZ) goto L0827a36e;
L0827a35a:
    r2 = *(uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    r0 = 0x0832C872u;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r3 = *(uint32_t *)((_frame + 996));
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + r8));
L0827a368:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827a36e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L0827a334;
    return r0;
}
