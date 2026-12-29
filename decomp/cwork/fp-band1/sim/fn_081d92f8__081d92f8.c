/*
 * fn_081d92f8 — S865 CM4 image, flash 0x081D92F8, 266 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081d92f8  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x081d92fc  ldr r3, [pc, #0x104]
 *   0x081d92fe  ldrb.w r8, [r3, #0x110]
 *   0x081d9302  mov r5, r0
 *   0x081d9304  mov r6, r1
 *   0x081d9306  mov r7, r2
 *   0x081d9308  cmp.w r8, #0
 *   0x081d930c  bne #0x81d9354
 *   0x081d930e  movs r4, #1
 *   0x081d9310  mov r1, r4
 *   0x081d9312  mov r0, r4
 *   0x081d9314  strb.w r4, [r3, #0x110]
 *   0x081d9318  bl #0x81e172c
 *   0x081d931c  movs r0, #4
 *   0x081d931e  bl #0x81e5bf8
 *   0x081d9322  mov r1, r0
 *   0x081d9324  mov r0, r4
 *   0x081d9326  bl #0x81d053c
 *   0x081d932a  mov r2, r8
 *   0x081d932c  ldr r1, [pc, #0xd8]
 *   0x081d932e  ldr r0, [pc, #0xdc]
 *   0x081d9330  ldr.w r8, [pc, #0xf0]
 *   0x081d9334  ldr.w sb, [pc, #0xd4]
 *   0x081d9338  bl #0x8309260
 *   0x081d933c  add.w sl, r8, #0x3a
 *   0x081d9340  movs r0, #1
 *   0x081d9342  bl #0x8309770
 *   0x081d9346  cmp r0, #2
 *   0x081d9348  bne #0x81d938a
 *   0x081d934a  ldr r1, [pc, #0xc4]
 *   0x081d934c  ldr r0, [pc, #0xbc]
 *   0x081d934e  movs r2, #0
 *   0x081d9350  bl #0x8309260
 *   0x081d9354  orr.w r6, r6, r5, lsl #16
 *   0x081d9358  strd r6, r7, [sp, #8]
 *   0x081d935c  ldr r6, [pc, #0xb4]
 *   0x081d935e  ldr r7, [pc, #0xac]
 *   0x081d9360  movs r4, #1
 *   0x081d9362  add.w r8, r6, #0x3c
 *   0x081d9366  add r1, sp, #8
 *   0x081d9368  mov.w r0, #0x1020000
 *   0x081d936c  bl #0x8309870
 *   0x081d9370  cbnz r0, #0x81d93ca
 *   0x081d9372  ldr r3, [sp, #0xc]
 *   0x081d9374  str r3, [sp]
 *   0x081d9376  ldr r1, [pc, #0xa0]
 *   0x081d9378  ldr r3, [sp, #8]
 *   0x081d937a  ldr r0, [pc, #0x90]
 *   0x081d937c  str r4, [sp, #4]
 *   0x081d937e  movs r2, #3
 *   0x081d9380  bl #0x8309260
 *   0x081d9384  add sp, #0x10
 *   0x081d9386  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x081d938a  movs r0, #1
 *   0x081d938c  bl #0x8309770
 *   0x081d9390  cmp r0, #3
 *   0x081d9392  beq #0x81d934a
 *   0x081d9394  mov.w r2, #0x3e8
 *   0x081d9398  udiv r3, r4, r2
 *   0x081d939c  mls r3, r2, r3, r4
 *   0x081d93a0  cbnz r3, #0x81d93c2
 *   0x081d93a2  mov r3, r5
 *   0x081d93a4  movs r2, #2
 *   0x081d93a6  mov r1, r8
 *   0x081d93a8  mov r0, sb
 *   0x081d93aa  str r4, [sp]
 *   0x081d93ac  bl #0x8309260
 *   0x081d93b0  bl #0x81e0cc4
 *   0x081d93b4  cbnz r0, #0x81d93c2
 *   0x081d93b6  ldr r0, [pc, #0x64]
 *   0x081d93b8  movw r2, #0x40c
 *   0x081d93bc  mov r1, sl
 *   0x081d93be  bl #0x8267e20
 *   0x081d93c2  bl #0x81d9250
 *   0x081d93c6  adds r4, #1
 *   0x081d93c8  b #0x81d9340
 *   0x081d93ca  mov.w r2, #0x3e8
 *   0x081d93ce  udiv r3, r4, r2
 *   0x081d93d2  mls r3, r2, r3, r4
 *   0x081d93d6  cbnz r3, #0x81d93fa
 *   0x081d93d8  strd r4, r0, [sp]
 *   0x081d93dc  mov r3, r5
 *   0x081d93de  movs r2, #3
 *   0x081d93e0  mov r1, r6
 *   0x081d93e2  mov r0, r7
 *   0x081d93e4  bl #0x8309260
 *   0x081d93e8  bl #0x81e0cc4
 *   0x081d93ec  cbnz r0, #0x81d93fa
 *   0x081d93ee  ldr r0, [pc, #0x30]
 *   0x081d93f0  movw r2, #0x424
 *   0x081d93f4  mov r1, r8
 *   0x081d93f6  bl #0x8267e20
 *   0x081d93fa  bl #0x81d9250
 *   0x081d93fe  adds r4, #1
 *   0x081d9400  b #0x81d9366
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d053c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d9250(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e0cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e172c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5bf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309770(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309870(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081d92f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d92f8;
L081d92f8:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x1420A264u;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 272));
    r5 = r0;
    r6 = r1;
    r7 = r2;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d9354;
L081d930e:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 272)) = (uint8_t)r4;
    r0 = ext_081e172c(r0, r1, r2, r3);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5bf8(r0, r1, r2, r3);
    r1 = r0;
    r0 = r4;
    r0 = ext_081d053c(r0, r1, r2, r3);
    r2 = r8;
    r1 = 0x0600DA54u;
    r0 = 0x08339318u;
    r8 = 0x0600DA9Bu;
    r9 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r10 = r8 + 0x0000003Au;
L081d9340:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309770(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d938a;
L081d934a:
    r1 = 0x0600DA79u;
    r0 = 0x08339318u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081d9354:
    r6 = (r6 | sh_lsl(r5, 16u));
    *(volatile uint32_t *)((_frame + 984)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r7;
    r6 = 0x0600DB18u;
    r7 = 0x08339318u;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r6 + 0x0000003Cu;
L081d9366:
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = 0x01020000u;
    r0 = ext_08309870(r0, r1, r2, r3);
    if (r0 != 0) goto L081d93ca;
L081d9372:
    r3 = *(volatile uint32_t *)((_frame + 988));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x0600DB97u;
    r3 = *(volatile uint32_t *)((_frame + 984));
    r0 = 0x08339318u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d938a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309770(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d934a;
L081d9394:
    r2 = 0x000003E8u;
    r3 = r2 ? (r4 / r2) : 0;
    r3 = r4 - r2 * r3;
    if (r3 != 0) goto L081d93c2;
L081d93a2:
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r9;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r4;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081e0cc4(r0, r1, r2, r3);
    if (r0 != 0) goto L081d93c2;
L081d93b6:
    r0 = 0x0600DB16u;
    r2 = 0x040Cu;
    r1 = r10;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081d93c2:
    r0 = ext_081d9250(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081d9340;
L081d93ca:
    r2 = 0x000003E8u;
    r3 = r2 ? (r4 / r2) : 0;
    r3 = r4 - r2 * r3;
    if (r3 != 0) goto L081d93fa;
L081d93d8:
    *(volatile uint32_t *)((_frame + 976)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r0;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081e0cc4(r0, r1, r2, r3);
    if (r0 != 0) goto L081d93fa;
L081d93ee:
    r0 = 0x0600DB95u;
    r2 = 0x0424u;
    r1 = r8;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081d93fa:
    r0 = ext_081d9250(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081d9366;
    return r0;
}
