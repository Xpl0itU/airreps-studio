/*
 * func_0820145c — S865 CM4 image, flash 0x0820145C, 218 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820145c  push {r4, r5, r6, r7, lr}
 *   0x0820145e  sub sp, #0x1c
 *   0x08201460  mov r4, r1
 *   0x08201462  mov r6, r0
 *   0x08201464  bl #0x81cb184
 *   0x08201468  movs r5, #6
 *   0x0820146a  mov r7, r0
 *   0x0820146c  movs r2, #6
 *   0x0820146e  movs r1, #0
 *   0x08201470  mov r0, r4
 *   0x08201472  bl #0x820c1fc
 *   0x08201476  ldr r0, [pc, #0xc0]
 *   0x08201478  ldr r1, [pc, #0xc0]
 *   0x0820147a  str r5, [sp]
 *   0x0820147c  movs r2, #2
 *   0x0820147e  mov r3, r7
 *   0x08201480  bl #0x8309260
 *   0x08201484  adds r0, r6, r7
 *   0x08201486  movs r2, #1
 *   0x08201488  cmp r0, r6
 *   0x0820148a  bne #0x82014d2
 *   0x0820148c  cmp r5, #0
 *   0x0820148e  beq #0x82014fa
 *   0x08201490  movs r2, #6
 *   0x08201492  movs r1, #0
 *   0x08201494  mov r0, r4
 *   0x08201496  bl #0x820c1fc
 *   0x0820149a  ldr r1, [pc, #0xa4]
 *   0x0820149c  ldr r0, [pc, #0x98]
 *   0x0820149e  mov.w r3, #-1
 *   0x082014a2  movs r2, #1
 *   0x082014a4  bl #0x8309260
 *   0x082014a8  mov.w r5, #-1
 *   0x082014ac  ldrb r3, [r4]
 *   0x082014ae  str r3, [sp, #0x10]
 *   0x082014b0  ldrb r3, [r4, #1]
 *   0x082014b2  str r3, [sp, #0xc]
 *   0x082014b4  ldrb r3, [r4, #2]
 *   0x082014b6  str r3, [sp, #8]
 *   0x082014b8  ldrb r3, [r4, #3]
 *   0x082014ba  str r3, [sp, #4]
 *   0x082014bc  ldrb r3, [r4, #4]
 *   0x082014be  str r3, [sp]
 *   0x082014c0  ldr r1, [pc, #0x80]
 *   0x082014c2  ldrb r3, [r4, #5]
 *   0x082014c4  ldr r0, [pc, #0x70]
 *   0x082014c6  movs r2, #6
 *   0x082014c8  bl #0x8309260
 *   0x082014cc  mov r0, r5
 *   0x082014ce  add sp, #0x1c
 *   0x082014d0  pop {r4, r5, r6, r7, pc}
 *   0x082014d2  ldrb r1, [r6], #1
 *   0x082014d6  sub.w r7, r1, #0x30
 *   0x082014da  uxtb r7, r7
 *   0x082014dc  cmp r7, #9
 *   0x082014de  bhi #0x82014fe
 *   0x082014e0  subs r3, r5, #1
 *   0x082014e2  rsb r1, r2, r2, lsl #4
 *   0x082014e6  ldrb.w ip, [r4, r3]
 *   0x082014ea  adds r1, #1
 *   0x082014ec  mla r7, r1, r7, ip
 *   0x082014f0  strb r7, [r4, r3]
 *   0x082014f2  cbz r2, #0x8201530
 *   0x082014f4  subs r2, #1
 *   0x082014f6  cmp r5, #0
 *   0x082014f8  bne #0x8201488
 *   0x082014fa  movs r5, #0
 *   0x082014fc  b #0x82014ac
 *   0x082014fe  sub.w r3, r1, #0x41
 *   0x08201502  cmp r3, #5
 *   0x08201504  bhi #0x820151c
 *   0x08201506  rsb r7, r2, r2, lsl #4
 *   0x0820150a  subs r3, r5, #1
 *   0x0820150c  adds r7, #1
 *   0x0820150e  subs r1, #0x37
 *   0x08201510  ldrb.w ip, [r4, r3]
 *   0x08201514  mla r1, r7, r1, ip
 *   0x08201518  strb r1, [r4, r3]
 *   0x0820151a  b #0x82014f2
 *   0x0820151c  sub.w r3, r1, #0x61
 *   0x08201520  cmp r3, #5
 *   0x08201522  bhi #0x82014f6
 *   0x08201524  rsb r7, r2, r2, lsl #4
 *   0x08201528  subs r3, r5, #1
 *   0x0820152a  adds r7, #1
 *   0x0820152c  subs r1, #0x57
 *   0x0820152e  b #0x8201510
 *   0x08201530  mov r5, r3
 *   0x08201532  movs r2, #1
 *   0x08201534  b #0x82014f6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_0820145c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820145c;
L0820145c:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r6 = r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r5 = 0x00000006u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r0 = 0x08338C50u;
    r1 = 0x060613E6u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08201488:
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082014d2;
L0820148c:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082014fa;
L08201490:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0820c1fc(r0, r1, r2, r3);
    r1 = 0x06061426u;
    r0 = 0x08338C50u;
    r3 = 0xFFFFFFFFu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = 0xFFFFFFFFu;
L082014ac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x0606145Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = 0x08338C50u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082014d2:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r6 += 1;
    r7 = r1 - 0x00000030u;
    r7 = r7 & 0xFFu;
    { int64_t _d = (int64_t)(r7) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000009u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082014fe;
L082014e0:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = sh_lsl(r2, 4u) - r2;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    { uint64_t _s = (uint64_t)(r1) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r7 = r1 * r7 + r12;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r7;
L082014f2:
    if (r2 == 0) goto L08201530;
L082014f4:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L082014f6:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08201488;
L082014fa:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082014ac;
L082014fe:
    r3 = r1 - 0x00000041u;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0820151c;
L08201506:
    r7 = sh_lsl(r2, 4u) - r2;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000037u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000037u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L08201510:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r1 = r7 * r1 + r12;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r1;
    goto L082014f2;
L0820151c:
    r3 = r1 - 0x00000061u;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082014f6;
L08201524:
    r7 = sh_lsl(r2, 4u) - r2;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000057u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000057u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    goto L08201510;
L08201530:
    r5 = r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082014f6;
    return r0;
}
