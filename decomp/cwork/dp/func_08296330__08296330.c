/*
 * func_08296330 — S865 CM4 image, flash 0x08296330, 134 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08296330  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08296334  sub sp, #0x14
 *   0x08296336  mov r4, r1
 *   0x08296338  str r0, [sp, #4]
 *   0x0829633a  movs r1, #2
 *   0x0829633c  add r0, sp, #8
 *   0x0829633e  bl #0x82757a0
 *   0x08296342  cmp r0, #1
 *   0x08296344  mov r5, r0
 *   0x08296346  bls #0x8296352
 *   0x08296348  mov r1, r0
 *   0x0829634a  ldr r2, [sp, #4]
 *   0x0829634c  add r0, sp, #8
 *   0x0829634e  bl #0x82961ac
 *   0x08296352  ldr.w sb, [pc, #0x68]
 *   0x08296356  mov r0, r4
 *   0x08296358  movs r4, #0
 *   0x0829635a  cmp r4, r5
 *   0x0829635c  bne #0x8296364
 *   0x0829635e  add sp, #0x14
 *   0x08296360  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08296364  add r3, sp, #8
 *   0x08296366  lsl.w sl, r4, #6
 *   0x0829636a  ldr.w r1, [r3, r4, lsl #2]
 *   0x0829636e  ldr r7, [pc, #0x48]
 *   0x08296370  adds r1, #0x23
 *   0x08296372  uxtb.w sl, sl
 *   0x08296376  movs r6, #0
 *   0x08296378  cmp r6, #0x10
 *   0x0829637a  bne #0x8296384
 *   0x0829637c  adds r4, #1
 *   0x0829637e  add.w sb, sb, #1
 *   0x08296382  b #0x829635a
 *   0x08296384  ldrb.w fp, [sb, r6, lsl #2]
 *   0x08296388  cmp.w fp, #0
 *   0x0829638c  beq #0x82963b0
 *   0x0829638e  cbz r4, #0x8296394
 *   0x08296390  ldrb r3, [r7, #0xc]
 *   0x08296392  cbz r3, #0x82963b0
 *   0x08296394  mov r8, r0
 *   0x08296396  orr.w r3, sl, r6
 *   0x0829639a  strb r3, [r8], #2
 *   0x0829639e  strb.w fp, [r0, #1]
 *   0x082963a2  ldr r3, [r7, #4]
 *   0x082963a4  str r1, [sp, #4]
 *   0x082963a6  mov r0, r8
 *   0x082963a8  blx r3
 *   0x082963aa  ldr r1, [sp, #4]
 *   0x082963ac  add.w r0, r8, fp
 *   0x082963b0  adds r6, #1
 *   0x082963b2  adds r7, #0x10
 *   0x082963b4  b #0x8296378
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082757a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082961ac(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08296330(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08296330;
L08296330:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_082757a0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if ((!fC || fZ)) goto L08296352;
L08296348:
    r1 = r0;
    r2 = *(volatile uint32_t *)((_frame + 972));
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_082961ac(r0, r1, r2, r3);
L08296352:
    r9 = 0x14241996u;
    r0 = r4;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829635a:
    { int64_t _d = (int64_t)(r4) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r5)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296364;
L0829635e:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08296364:
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r10 = r4 << (0x00000006u & 0xFFu);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2)));
    r7 = 0x0832E3B0u;
    { uint64_t _s = (uint64_t)(r1) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r10 = r10 & 0xFFu;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08296378:
    { int64_t _d = (int64_t)(r6) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000010u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08296384;
L0829637c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r9 = r9 + 0x00000001u;
    goto L0829635a;
L08296384:
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + (r6 << 2)));
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082963b0;
L0829638e:
    if (r4 == 0) goto L08296394;
L08296390:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    if (r3 == 0) goto L082963b0;
L08296394:
    r8 = r0;
    r3 = (r10 | r6);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8)) = (uint8_t)r3;
    r8 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1)) = (uint8_t)r11;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r1;
    r0 = r8;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 972));
    r0 = r8 + r11;
L082963b0:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000010u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000010u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08296378;
    return r0;
}
