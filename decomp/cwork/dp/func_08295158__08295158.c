/*
 * func_08295158 — S865 CM4 image, flash 0x08295158, 522 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295158  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x0829515c  mov r6, r1
 *   0x0829515e  mov r7, r2
 *   0x08295160  mov r5, r3
 *   0x08295162  cbz r0, #0x8295194
 *   0x08295164  mov r3, r1
 *   0x08295166  ldr r0, [pc, #0x1fc]
 *   0x08295168  ldr r1, [pc, #0x1fc]
 *   0x0829516a  movs r2, #1
 *   0x0829516c  bl #0x81fc33c
 *   0x08295170  ldr r2, [pc, #0x1f8]
 *   0x08295172  movw r3, #0x385
 *   0x08295176  add.w r1, r2, #0x5e
 *   0x0829517a  movs r0, #0
 *   0x0829517c  bl #0x81fc7fc
 *   0x08295180  movs r3, #1
 *   0x08295182  ldr r1, [pc, #0x1ec]
 *   0x08295184  ldr r0, [pc, #0x1ec]
 *   0x08295186  strb.w r3, [sp, #8]
 *   0x0829518a  add r2, sp, #8
 *   0x0829518c  bl #0x81fd558
 *   0x08295190  mov r4, r0
 *   0x08295192  b #0x82951d4
 *   0x08295194  cbnz r3, #0x82951a4
 *   0x08295196  ldr r2, [pc, #0x1e0]
 *   0x08295198  movw r3, #0x38b
 *   0x0829519c  add.w r1, r2, #0x5e
 *   0x082951a0  bl #0x81fc7fc
 *   0x082951a4  mov r0, r5
 *   0x082951a6  bl #0x8281a7a
 *   0x082951aa  mov r3, r6
 *   0x082951ac  str r0, [sp]
 *   0x082951ae  ldr r1, [pc, #0x1cc]
 *   0x082951b0  mov r4, r0
 *   0x082951b2  movs r2, #2
 *   0x082951b4  ldr r0, [pc, #0x1ac]
 *   0x082951b6  bl #0x81fc33c
 *   0x082951ba  ldr r3, [pc, #0x1c4]
 *   0x082951bc  cmp r6, r3
 *   0x082951be  beq #0x829529c
 *   0x082951c0  bhi #0x82951dc
 *   0x082951c2  subw r3, r3, #0x342
 *   0x082951c6  cmp r6, r3
 *   0x082951c8  beq #0x829521c
 *   0x082951ca  addw r3, r3, #0x333
 *   0x082951ce  cmp r6, r3
 *   0x082951d0  beq.w #0x8295316
 *   0x082951d4  mov r0, r4
 *   0x082951d6  add sp, #0x10
 *   0x082951d8  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082951dc  ldr r3, [pc, #0x1a4]
 *   0x082951de  cmp r6, r3
 *   0x082951e0  bne #0x82951d4
 *   0x082951e2  ldrb r3, [r5, #5]
 *   0x082951e4  ldrb r0, [r5, #6]
 *   0x082951e6  ldrb r6, [r5, #4]
 *   0x082951e8  orr.w r0, r3, r0, lsl #8
 *   0x082951ec  bl #0x8275274
 *   0x082951f0  ldr r3, [pc, #0x194]
 *   0x082951f2  ldr r1, [pc, #0x198]
 *   0x082951f4  mov r2, r0
 *   0x082951f6  ldr r0, [r3]
 *   0x082951f8  bl #0x8281ef2
 *   0x082951fc  mov r5, r0
 *   0x082951fe  cbnz r0, #0x829520e
 *   0x08295200  ldr r2, [pc, #0x18c]
 *   0x08295202  movw r3, #0x3ff
 *   0x08295206  add.w r1, r2, #0x5e
 *   0x0829520a  bl #0x81fc7fc
 *   0x0829520e  ldr r0, [pc, #0x184]
 *   0x08295210  str r5, [sp, #8]
 *   0x08295212  strb.w r6, [sp, #0xc]
 *   0x08295216  add r2, sp, #8
 *   0x08295218  mov r1, r4
 *   0x0829521a  b #0x829518c
 *   0x0829521c  ldr r6, [pc, #0x168]
 *   0x0829521e  ldr r1, [pc, #0x16c]
 *   0x08295220  ldr r0, [r6]
 *   0x08295222  mov r2, r7
 *   0x08295224  bl #0x8281ef2
 *   0x08295228  movs r3, #0
 *   0x0829522a  mov r5, r0
 *   0x0829522c  str r3, [sp, #8]
 *   0x0829522e  cbz r4, #0x8295260
 *   0x08295230  cmp r4, #0x84
 *   0x08295232  beq #0x829525c
 *   0x08295234  ldr r3, [pc, #0x160]
 *   0x08295236  cmp r4, #0x22
 *   0x08295238  it eq
 *   0x0829523a  mov r4, r3
 *   0x0829523c  cmp r5, #0
 *   0x0829523e  beq #0x82951d4
 *   0x08295240  ldr r1, [r5, #4]
 *   0x08295242  str r4, [sp]
 *   0x08295244  movs r3, #0
 *   0x08295246  mov r2, r3
 *   0x08295248  adds r1, #0x23
 *   0x0829524a  movs r0, #0x40
 *   0x0829524c  bl #0x826e2f8
 *   0x08295250  movs r3, #0
 *   0x08295252  strb r3, [r6, #9]
 *   0x08295254  str r5, [sp, #8]
 *   0x08295256  add r2, sp, #8
 *   0x08295258  mov r1, r4
 *   0x0829525a  b #0x8295294
 *   0x0829525c  ldr r4, [pc, #0x138]
 *   0x0829525e  b #0x829523c
 *   0x08295260  bl #0x826bba8
 *   0x08295264  mov r8, r0
 *   0x08295266  cmp r0, #0
 *   0x08295268  bne #0x82951d4
 *   0x0829526a  ldrb r3, [r6, #9]
 *   0x0829526c  cmp r3, #0
 *   0x0829526e  beq #0x82951d4
 *   0x08295270  bl #0x826e178
 *   0x08295274  mov r3, r0
 *   0x08295276  cbz r0, #0x8295298
 *   0x08295278  ldr r1, [pc, #0x120]
 *   0x0829527a  ldr r0, [pc, #0xe8]
 *   0x0829527c  movs r2, #1
 *   0x0829527e  bl #0x81fc33c
 *   0x08295282  mov r1, r8
 *   0x08295284  mov r0, r7
 *   0x08295286  bl #0x8296680
 *   0x0829528a  ldr r1, [pc, #0x10c]
 *   0x0829528c  str r5, [sp, #8]
 *   0x0829528e  movs r3, #0
 *   0x08295290  strb r3, [r6, #9]
 *   0x08295292  add r2, sp, #8
 *   0x08295294  ldr r0, [pc, #0x108]
 *   0x08295296  b #0x829518c
 *   0x08295298  mov r1, r0
 *   0x0829529a  b #0x829528c
 *   0x0829529c  ldrb r0, [r5, #5]
 *   0x0829529e  ldrb r3, [r5, #4]
 *   0x082952a0  ldr.w r8, [pc, #0xe4]
 *   0x082952a4  orr.w r0, r3, r0, lsl #8
 *   0x082952a8  bl #0x8275274
 *   0x082952ac  movs r5, #0
 *   0x082952ae  mov r6, r0
 *   0x082952b0  str r5, [sp, #8]
 *   0x082952b2  cbnz r4, #0x8295304
 *   0x082952b4  cbz r0, #0x8295308
 *   0x082952b6  bl #0x826e178
 *   0x082952ba  ldr r1, [pc, #0xd0]
 *   0x082952bc  mov r7, r0
 *   0x082952be  mov r2, r6
 *   0x082952c0  ldr.w r0, [r8]
 *   0x082952c4  bl #0x8281ef2
 *   0x082952c8  mov r5, r0
 *   0x082952ca  cbz r7, #0x829530a
 *   0x082952cc  mov r3, r7
 *   0x082952ce  ldr r1, [pc, #0xcc]
 *   0x082952d0  ldr r0, [pc, #0x90]
 *   0x082952d2  ldr r7, [pc, #0xc4]
 *   0x082952d4  movs r2, #1
 *   0x082952d6  bl #0x81fc33c
 *   0x082952da  mov r1, r4
 *   0x082952dc  mov r0, r6
 *   0x082952de  bl #0x8296680
 *   0x082952e2  movs r3, #0
 *   0x082952e4  str r4, [sp]
 *   0x082952e6  mov r2, r3
 *   0x082952e8  add.w r1, r6, #0x23
 *   0x082952ec  movs r0, #0x40
 *   0x082952ee  bl #0x826e2f8
 *   0x082952f2  cmp r4, #0x84
 *   0x082952f4  beq #0x8295312
 *   0x082952f6  sub.w r0, r4, #0x22
 *   0x082952fa  ldr r4, [pc, #0x9c]
 *   0x082952fc  cmp r0, #1
 *   0x082952fe  it hi
 *   0x08295300  mov r4, r7
 *   0x08295302  b #0x829530a
 *   0x08295304  mov r7, r4
 *   0x08295306  b #0x82952e2
 *   0x08295308  mov r5, r4
 *   0x0829530a  movs r3, #0
 *   0x0829530c  strb.w r3, [r8, #9]
 *   0x08295310  b #0x8295254
 *   0x08295312  ldr r4, [pc, #0x84]
 *   0x08295314  b #0x829530a
 *   0x08295316  ldrb r6, [r5, #6]
 *   0x08295318  cmp r6, #1
 *   0x0829531a  bhi #0x829535e
 *   0x0829531c  ldrb r3, [r5, #4]
 *   0x0829531e  ldrb r0, [r5, #5]
 *   0x08295320  orr.w r0, r3, r0, lsl #8
 *   0x08295324  bl #0x8275274
 *   0x08295328  ldr r3, [pc, #0x5c]
 *   0x0829532a  ldr r1, [pc, #0x60]
 *   0x0829532c  mov r2, r0
 *   0x0829532e  ldr r0, [r3]
 *   0x08295330  bl #0x8281ef2
 *   0x08295334  cbz r0, #0x8295346
 *   0x08295336  ldrsb.w r3, [r0, #0xc]
 *   0x0829533a  ldrb r2, [r0, #0xc]
 *   0x0829533c  cmp r3, #0
 *   0x0829533e  bge #0x8295346
 *   0x08295340  eor r2, r2, #0x80
 *   0x08295344  strb r2, [r0, #0xc]
 *   0x08295346  ands r3, r6, #1
 *   0x0829534a  itt ne
 *   0x0829534c  adds r3, r6, #1
 *   0x0829534e  lsrs r3, r3, #1
 *   0x08295350  str r0, [sp, #8]
 *   0x08295352  strb.w r3, [sp, #0xc]
 *   0x08295356  ldr r0, [pc, #0x4c]
 *   0x08295358  add r2, sp, #8
 *   0x0829535a  mov r1, r4
 *   0x0829535c  b #0x829518c
 *   0x0829535e  movs r0, #0
 *   0x08295360  b #0x8295346
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bba8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e178(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e2f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296680(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08295158(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295158;
L08295158:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r7 = r2;
    r5 = r3;
    if (r0 == 0) goto L08295194;
L08295164:
    r3 = r1;
    r0 = 0x0832E2E4u;
    r1 = 0x0603114Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = 0x060E2D34u;
    r3 = 0x0385u;
    r1 = r2 + 0x0000005Eu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 992)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
L0829518c:
    r0 = ext_081fd558(r0, r1, r2, r3);
    r4 = r0;
    goto L082951d4;
L08295194:
    if (r3 != 0) goto L082951a4;
L08295196:
    r2 = 0x060E2DA7u;
    r3 = 0x038Bu;
    r1 = r2 + 0x0000005Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082951a4:
    r0 = r5;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r3 = r6;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    r1 = 0x060310FDu;
    r4 = r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0832E2E4u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = 0x0C0100FCu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829529c;
L082951c0:
    if ((fC && !fZ)) goto L082951dc;
L082951c2:
    r3 = r3 - 0x00000342u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829521c;
L082951ca:
    r3 = r3 + 0x00000333u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295316;
L082951d4:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082951dc:
    r3 = 0x0C0103FFu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082951d4;
L082951e2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = (r3 | sh_lsl(r0, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r3 = 0x1424193Cu;
    r1 = 0x082950E9u;
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0829520e;
L08295200:
    r2 = 0x060E2E0Cu;
    r3 = 0x03FFu;
    r1 = r2 + 0x0000005Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0829520e:
    r0 = 0x5000000Bu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r6;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = r4;
    goto L0829518c;
L0829521c:
    r6 = 0x1424193Cu;
    r1 = 0x082950E9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = r7;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    if (r4 == 0) goto L08295260;
L08295230:
    { int64_t _d = (int64_t)(r4) - (0x00000084u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000084u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829525c;
L08295234:
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r4) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000022u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = r3;
    }
L0829523c:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082951d4;
L08295240:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    { uint64_t _s = (uint64_t)(r1) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826e2f8(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9)) = (uint8_t)r3;
L08295254:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = r4;
    goto L08295294;
L0829525c:
    r4 = 0x03FFFFFAu;
    goto L0829523c;
L08295260:
    r0 = ext_0826bba8(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082951d4;
L0829526a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082951d4;
L08295270:
    r0 = ext_0826e178(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L08295298;
L08295278:
    r1 = 0x0603109Au;
    r0 = 0x0832E2E4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = r8;
    r0 = r7;
    r0 = ext_08296680(r0, r1, r2, r3);
    r1 = 0x03FFFFFAu;
L0829528c:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
L08295294:
    r0 = 0x50000007u;
    goto L0829518c;
L08295298:
    r1 = r0;
    goto L0829528c;
L0829529c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r8 = 0x1424193Cu;
    r0 = (r3 | sh_lsl(r0, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    if (r4 != 0) goto L08295304;
L082952b4:
    if (r0 == 0) goto L08295308;
L082952b6:
    r0 = ext_0826e178(r0, r1, r2, r3);
    r1 = 0x082950E9u;
    r7 = r0;
    r2 = r6;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r5 = r0;
    if (r7 == 0) goto L0829530a;
L082952cc:
    r3 = r7;
    r1 = 0x0603109Au;
    r0 = 0x0832E2E4u;
    r7 = 0x03FFFFFAu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = r4;
    r0 = r6;
    r0 = ext_08296680(r0, r1, r2, r3);
L082952e2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r4;
    r2 = r3;
    r1 = r6 + 0x00000023u;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0826e2f8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000084u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000084u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295312;
L082952f6:
    r0 = r4 - 0x00000022u;
    r4 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r4 = r7;
    }
    goto L0829530a;
L08295304:
    r7 = r4;
    goto L082952e2;
L08295308:
    r5 = r4;
L0829530a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 9)) = (uint8_t)r3;
    goto L08295254;
L08295312:
    r4 = 0x03FFFFFAu;
    goto L0829530a;
L08295316:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829535e;
L0829531c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r0 = (r3 | sh_lsl(r0, 8u));
    r0 = ext_08275274(r0, r1, r2, r3);
    r3 = 0x1424193Cu;
    r1 = 0x082950E9u;
    r2 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    if (r0 == 0) goto L08295346;
L08295336:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + 12)));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08295346;
L08295340:
    r2 = (r2 ^ 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r2;
L08295346:
    r3 = (r6 & 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r6 + 0x00000001u;
    }
    if (!fZ) {
        r3 = r3 >> (0x00000001u & 0xFFu);
    }
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r3;
    r0 = 0x5000000Au;
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = r4;
    goto L0829518c;
L0829535e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08295346;
    return r0;
}
