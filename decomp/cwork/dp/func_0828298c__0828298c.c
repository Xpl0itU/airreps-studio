/*
 * func_0828298c — S865 CM4 image, flash 0x0828298C, 84 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828298c  push {r3, r4, r5, r6, r7, lr}
 *   0x0828298e  ldr r6, [pc, #0x50]
 *   0x08282990  ldr r7, [pc, #0x50]
 *   0x08282992  ldr r2, [r6]
 *   0x08282994  add.w r2, r2, r0, lsl #2
 *   0x08282998  mov r5, r0
 *   0x0828299a  orrs r7, r0
 *   0x0828299c  ldr r0, [r2, #0x58]
 *   0x0828299e  subs r0, #1
 *   0x082829a0  str r0, [r2, #0x58]
 *   0x082829a2  mov r4, r1
 *   0x082829a4  cbz r1, #0x82829aa
 *   0x082829a6  ldr r3, [r1]
 *   0x082829a8  cbz r3, #0x82829ba
 *   0x082829aa  ldr r2, [pc, #0x3c]
 *   0x082829ac  movw r3, #0x325
 *   0x082829b0  add.w r1, r2, #0x45
 *   0x082829b4  movs r0, #0
 *   0x082829b6  bl #0x81fc7fc
 *   0x082829ba  cmp r5, #0x22
 *   0x082829bc  str r7, [r4, #4]
 *   0x082829be  bls #0x82829d0
 *   0x082829c0  ldr r2, [pc, #0x28]
 *   0x082829c2  movw r3, #0x327
 *   0x082829c6  add.w r1, r2, #0x45
 *   0x082829ca  movs r0, #0
 *   0x082829cc  bl #0x81fc7fc
 *   0x082829d0  ldr r0, [r6]
 *   0x082829d2  mov r1, r4
 *   0x082829d4  movs r2, #0
 *   0x082829d6  pop.w {r3, r4, r5, r6, r7, lr}
 *   0x082829da  adds r0, #0x1c
 *   0x082829dc  b.w #0x8281ea4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0828298c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828298c;
L0828298c:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x142416FCu;
    r7 = 0xFFEEDD00u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = r2 + sh_lsl(r0, 2u);
    r5 = r0;
    r7 = (r7 | r0);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 88));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 88)) = (uint32_t)r0;
    r4 = r1;
    if (r1 == 0) goto L082829aa;
L082829a6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    if (r3 == 0) goto L082829ba;
L082829aa:
    r2 = 0x060DF617u;
    r3 = 0x0325u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082829ba:
    { int64_t _d = (int64_t)(r5) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000022u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r7;
    if ((!fC || fZ)) goto L082829d0;
L082829c0:
    r2 = 0x060DF68Bu;
    r3 = 0x0327u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082829d0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = r4;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    { uint64_t _s = (uint64_t)(r0) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    return r0;
    return r0;
}
