/*
 * func_08290670 — S865 CM4 image, flash 0x08290670, 696 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08290670  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08290674  ldrb.w r3, [r0, #0x2b]
 *   0x08290678  sub sp, #0x40
 *   0x0829067a  strd r0, r3, [sp]
 *   0x0829067e  mov r5, r2
 *   0x08290680  ldrb r3, [r2, #4]
 *   0x08290682  mov r4, r0
 *   0x08290684  mov r6, r1
 *   0x08290686  ldr r0, [pc, #0x2a0]
 *   0x08290688  ldr r1, [pc, #0x2a0]
 *   0x0829068a  movs r2, #3
 *   0x0829068c  bl #0x81fc310
 *   0x08290690  ldrb r1, [r5, #4]
 *   0x08290692  subs r3, r1, #1
 *   0x08290694  cmp r3, #0x32
 *   0x08290696  bhi.w #0x829091c
 *   0x0829069a  tbh [pc, r3, lsl #1]
 *   0x08290704  mov r2, r5
 *   0x08290706  mov r1, r6
 *   0x08290708  mov r0, r4
 *   0x0829070a  bl #0x828fb28
 *   0x0829070e  mov r5, r0
 *   0x08290710  b #0x8290754
 *   0x08290712  ldrb.w r3, [r4, #0x2b]
 *   0x08290716  cmp r3, #0xd
 *   0x08290718  mov.w r0, #0
 *   0x0829071c  bne #0x829076a
 *   0x0829071e  ldrb.w r3, [r4, #0x2a]
 *   0x08290722  strb.w r0, [r4, #0x2b]
 *   0x08290726  cmp r3, #3
 *   0x08290728  bne #0x829076a
 *   0x0829072a  ldrb.w r3, [r4, #0x8e]
 *   0x0829072e  cmp r3, #2
 *   0x08290730  beq #0x829076a
 *   0x08290732  add.w r0, r4, #0x30
 *   0x08290736  bl #0x828e7c0
 *   0x0829073a  add r2, sp, #0x18
 *   0x0829073c  str r0, [sp, #0x18]
 *   0x0829073e  movs r1, #6
 *   0x08290740  mov r0, r4
 *   0x08290742  bl #0x828f420
 *   0x08290746  ldr r3, [pc, #0x1e8]
 *   0x08290748  cmp r0, r3
 *   0x0829074a  mov r5, r0
 *   0x0829074c  bne #0x8290754
 *   0x0829074e  movs r3, #1
 *   0x08290750  strb.w r3, [r4, #0x29]
 *   0x08290754  mov r0, r5
 *   0x08290756  add sp, #0x40
 *   0x08290758  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0829075c  movs r3, #0
 *   0x0829075e  movs r2, #0x19
 *   0x08290760  and r1, r1, #0xf
 *   0x08290764  mov r0, r4
 *   0x08290766  bl #0x828f75c
 *   0x0829076a  movs r5, #0
 *   0x0829076c  b #0x8290754
 *   0x0829076e  ldr r3, [pc, #0x1c4]
 *   0x08290770  ldr r1, [r5, #8]
 *   0x08290772  ldr r0, [r3, #4]
 *   0x08290774  bl #0x828e73a
 *   0x08290778  mov r7, r0
 *   0x0829077a  cmp r0, #0
 *   0x0829077c  beq #0x8290800
 *   0x0829077e  ldrb r6, [r0, #4]
 *   0x08290780  cmp r6, #0
 *   0x08290782  bne #0x8290804
 *   0x08290784  ldrb.w r3, [r4, #0x2c]
 *   0x08290788  cmp.w r1, r3, lsr #4
 *   0x0829078c  beq #0x8290804
 *   0x0829078e  add.w r1, r5, #0x10
 *   0x08290792  mov r0, r1
 *   0x08290794  str r1, [sp, #0xc]
 *   0x08290796  bl #0x8290f84
 *   0x0829079a  mov r2, r6
 *   0x0829079c  ldr r1, [sp, #0xc]
 *   0x0829079e  mov r8, r0
 *   0x082907a0  ldr r0, [r7, #8]
 *   0x082907a2  bl #0x829109c
 *   0x082907a6  mov r6, r0
 *   0x082907a8  cmp.w r8, #0
 *   0x082907ac  bne #0x8290808
 *   0x082907ae  ldr r1, [sp, #0xc]
 *   0x082907b0  cbnz r0, #0x82907e4
 *   0x082907b2  movs r3, #2
 *   0x082907b4  strb.w r3, [r4, #0x29]
 *   0x082907b8  movs r2, #0x12
 *   0x082907ba  add.w r0, r4, #0x44
 *   0x082907be  bl #0x8309de0
 *   0x082907c2  ldr r3, [r5, #0xc]
 *   0x082907c4  strb.w r6, [r4, #0x38]
 *   0x082907c8  lsls r3, r3, #2
 *   0x082907ca  strb.w r3, [r4, #0x30]
 *   0x082907ce  ldr r3, [r7, #8]
 *   0x082907d0  ldrb r3, [r3, #1]
 *   0x082907d2  strb.w r3, [r4, #0x2d]
 *   0x082907d6  ldr r2, [r5, #8]
 *   0x082907d8  ldrb.w r3, [r4, #0x2c]
 *   0x082907dc  bfi r3, r2, #4, #4
 *   0x082907e0  strb.w r3, [r4, #0x2c]
 *   0x082907e4  str r6, [sp]
 *   0x082907e6  ldr r3, [r5, #8]
 *   0x082907e8  ldr r1, [pc, #0x14c]
 *   0x082907ea  ldr r0, [pc, #0x13c]
 *   0x082907ec  movs r2, #2
 *   0x082907ee  bl #0x81fc310
 *   0x082907f2  movs r3, #0
 *   0x082907f4  mov r2, r6
 *   0x082907f6  movs r1, #3
 *   0x082907f8  mov r0, r4
 *   0x082907fa  bl #0x828f75c
 *   0x082907fe  b #0x829070e
 *   0x08290800  movs r6, #0x12
 *   0x08290802  b #0x82907e4
 *   0x08290804  movs r6, #0x13
 *   0x08290806  b #0x82907e4
 *   0x08290808  mov r6, r8
 *   0x0829080a  b #0x82907e4
 *   0x0829080c  ldrb.w r3, [r4, #0x2b]
 *   0x08290810  cmp r3, #6
 *   0x08290812  bne #0x829076a
 *   0x08290814  ldr r3, [r5]
 *   0x08290816  cmp r3, #0
 *   0x08290818  bne #0x82908a4
 *   0x0829081a  mov r0, r4
 *   0x0829081c  bl #0x827a028
 *   0x08290820  add.w r6, r4, #0x60
 *   0x08290824  mov r1, r0
 *   0x08290826  movs r2, #0x19
 *   0x08290828  movs r7, #2
 *   0x0829082a  mov r0, r6
 *   0x0829082c  bl #0x827a784
 *   0x08290830  strb.w r7, [r4, #0x88]
 *   0x08290834  mov r0, r4
 *   0x08290836  bl #0x828f184
 *   0x0829083a  mov r0, r6
 *   0x0829083c  bl #0x8279ea8
 *   0x08290840  ldr r1, [pc, #0xf8]
 *   0x08290842  str r0, [sp]
 *   0x08290844  mov r5, r0
 *   0x08290846  mov r3, r6
 *   0x08290848  ldr r0, [pc, #0xdc]
 *   0x0829084a  mov r2, r7
 *   0x0829084c  bl #0x81fc310
 *   0x08290850  cbz r5, #0x8290858
 *   0x08290852  ldr r3, [pc, #0xec]
 *   0x08290854  cmp r5, r3
 *   0x08290856  bne #0x829086e
 *   0x08290858  movs r3, #0x11
 *   0x0829085a  strb.w r3, [r4, #0x2b]
 *   0x0829085e  movs r3, #3
 *   0x08290860  strb.w r3, [r4, #0x29]
 *   0x08290864  movs r3, #1
 *   0x08290866  strb.w r3, [r4, #0x89]
 *   0x0829086a  str.w r4, [r4, #0x84]
 *   0x0829086e  ldrb.w r6, [r4, #0x8e]
 *   0x08290872  cmp r6, #1
 *   0x08290874  bne.w #0x8290754
 *   0x08290878  movs r2, #0x28
 *   0x0829087a  movs r1, #0
 *   0x0829087c  add r0, sp, #0x18
 *   0x0829087e  bl #0x82665c0
 *   0x08290882  ldrb.w r3, [r4, #0x2d]
 *   0x08290886  strb.w r3, [sp, #0x10]
 *   0x0829088a  mov r0, r4
 *   0x0829088c  bl #0x827a028
 *   0x08290890  strb.w r6, [sp, #0x1c]
 *   0x08290894  str r0, [sp, #0x14]
 *   0x08290896  add r3, sp, #0x10
 *   0x08290898  add r1, sp, #0x18
 *   0x0829089a  mov r0, r4
 *   0x0829089c  str r3, [sp, #0x20]
 *   0x0829089e  bl #0x828de10
 *   0x082908a2  b #0x829070e
 *   0x082908a4  ldrb r3, [r5, #5]
 *   0x082908a6  ldr r1, [pc, #0x9c]
 *   0x082908a8  ldr r0, [pc, #0x7c]
 *   0x082908aa  movs r2, #1
 *   0x082908ac  bl #0x81fc310
 *   0x082908b0  mov r0, r4
 *   0x082908b2  bl #0x828eb08
 *   0x082908b6  b #0x829070e
 *   0x082908b8  ldr r1, [r5, #8]
 *   0x082908ba  ldrb.w r2, [r4, #0x2c]
 *   0x082908be  and r3, r1, #0xf
 *   0x082908c2  cmp.w r3, r2, lsr #4
 *   0x082908c6  bne #0x82908d2
 *   0x082908c8  ldr r3, [pc, #0x68]
 *   0x082908ca  ldr r0, [r3, #4]
 *   0x082908cc  bl #0x828e73a
 *   0x082908d0  cbnz r0, #0x82908da
 *   0x082908d2  movs r3, #0
 *   0x082908d4  movs r2, #0x12
 *   0x082908d6  movs r1, #6
 *   0x082908d8  b #0x82907f8
 *   0x082908da  movs r3, #0x26
 *   0x082908dc  strb.w r3, [r4, #0x2b]
 *   0x082908e0  ldrsb.w r3, [r4, #0x40]
 *   0x082908e4  cmp r3, #0
 *   0x082908e6  blt #0x82908f0
 *   0x082908e8  ldrb.w r3, [r4, #0x8e]
 *   0x082908ec  cmp r3, #2
 *   0x082908ee  bne #0x82908fa
 *   0x082908f0  mov r3, r4
 *   0x082908f2  movs r2, #0
 *   0x082908f4  movs r1, #6
 *   0x082908f6  mov r0, r4
 *   0x082908f8  b #0x82907fa
 *   0x082908fa  movs r2, #0x28
 *   0x082908fc  movs r1, #0
 *   0x082908fe  add r0, sp, #0x18
 *   0x08290900  bl #0x82665c0
 *   0x08290904  ldrb.w r3, [r4, #0x2d]
 *   0x08290908  strb.w r3, [sp, #0x10]
 *   0x0829090c  mov r0, r4
 *   0x0829090e  bl #0x827a028
 *   0x08290912  movs r3, #1
 *   0x08290914  str r0, [sp, #0x14]
 *   0x08290916  strb.w r3, [sp, #0x1c]
 *   0x0829091a  b #0x8290896
 *   0x0829091c  add.w r2, r5, #8
 *   0x08290920  mov r0, r4
 *   0x08290922  bl #0x828fafc
 *   0x08290926  b #0x829070e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a784(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828de10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e73a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828e7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828eb08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f420(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f75c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828fafc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828fb28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08290f84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829109c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08290670(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08290670;
L08290670:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 43));
    *(volatile uint32_t *)((_frame + 936)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
    r5 = r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r4 = r0;
    r6 = r1;
    r0 = 0x0830F7D5u;
    r1 = 0x06034A24u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000032u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000032u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829091c;
L0829069a:
    switch (r3) {
    case 0: goto L08290704;
    case 1: goto L08290704;
    case 2: goto L0829076e;
    case 3: goto L08290704;
    case 4: goto L0829091c;
    case 5: goto L082908b8;
    case 6: goto L0829091c;
    case 7: goto L0829091c;
    case 8: goto L0829091c;
    case 9: goto L08290704;
    case 10: goto L08290704;
    case 11: goto L08290704;
    case 12: goto L0829075c;
    case 13: goto L0829091c;
    case 14: goto L0829091c;
    case 15: goto L0829091c;
    case 16: goto L0829091c;
    case 17: goto L0829091c;
    case 18: goto L0829091c;
    case 19: goto L0829091c;
    case 20: goto L0829091c;
    case 21: goto L0829091c;
    case 22: goto L0829091c;
    case 23: goto L0829091c;
    case 24: goto L0829091c;
    case 25: goto L0829091c;
    case 26: goto L0829091c;
    case 27: goto L0829091c;
    case 28: goto L0829091c;
    case 29: goto L0829091c;
    case 30: goto L0829091c;
    case 31: goto L0829091c;
    case 32: goto L08290704;
    case 33: goto L0829076a;
    case 34: goto L0829091c;
    case 35: goto L08290704;
    case 36: goto L0829091c;
    case 37: goto L0829080c;
    case 38: goto L0829091c;
    case 39: goto L0829091c;
    case 40: goto L0829091c;
    case 41: goto L08290704;
    case 42: goto L08290704;
    case 43: goto L0829076a;
    case 44: goto L08290712;
    case 45: goto L0829091c;
    case 46: goto L0829091c;
    case 47: goto L0829091c;
    case 48: goto L0829091c;
    case 49: goto L0829091c;
    case 50: goto L08290704;
    default: return r0; }
L08290704:
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = ext_0828fb28(r0, r1, r2, r3);
L0829070e:
    r5 = r0;
    goto L08290754;
L08290712:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    { int64_t _d = (int64_t)(r3) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    if (!fZ) goto L0829076a;
L0829071e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829076a;
L0829072a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 142));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829076a;
L08290732:
    r0 = r4 + 0x00000030u;
    r0 = ext_0828e7c0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828f420(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L08290754;
L0829074e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
L08290754:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829075c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & 0x0000000Fu);
    r0 = r4;
    r0 = ext_0828f75c(r0, r1, r2, r3);
L0829076a:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08290754;
L0829076e:
    r3 = 0x14241904u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0828e73a(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08290800;
L0829077e:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08290804;
L08290784:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    { int64_t _d = (int64_t)(r1) - (sh_lsr(r3, 4u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (sh_lsr(r3, 4u))) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08290804;
L0829078e:
    r1 = r5 + 0x00000010u;
    r0 = r1;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r1;
    r0 = ext_08290f84(r0, r1, r2, r3);
    r2 = r6;
    r1 = *(volatile uint32_t *)((_frame + 948));
    r8 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r0 = ext_0829109c(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08290808;
L082907ae:
    r1 = *(volatile uint32_t *)((_frame + 948));
    if (r0 != 0) goto L082907e4;
L082907b2:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000044u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint8_t)r6;
    r3 = sh_lsl(r3, 0x00000002u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 45)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint8_t)r3;
L082907e4:
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r6;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x060349C2u;
    r0 = 0x0830F7D5u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082907f8:
    r0 = r4;
L082907fa:
    r0 = ext_0828f75c(r0, r1, r2, r3);
    goto L0829070e;
L08290800:
    r6 = 0x00000012u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082907e4;
L08290804:
    r6 = 0x00000013u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082907e4;
L08290808:
    r6 = r8;
    goto L082907e4;
L0829080c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829076a;
L08290814:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082908a4;
L0829081a:
    r0 = r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r6 = r4 + 0x00000060u;
    r1 = r0;
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000002u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0827a784(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 136)) = (uint8_t)r7;
    r0 = r4;
    r0 = ext_0828f184(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_08279ea8(r0, r1, r2, r3);
    r1 = 0x06034956u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r0;
    r5 = r0;
    r3 = r6;
    r0 = 0x0830F7D5u;
    r2 = r7;
    r0 = ext_081fc310(r0, r1, r2, r3);
    if (r5 == 0) goto L08290858;
L08290852:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829086e;
L08290858:
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint8_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 41)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 137)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 132)) = (uint32_t)r4;
L0829086e:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 142));
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08290754;
L08290878:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 45));
    *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r6;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
L08290896:
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = ext_0828de10(r0, r1, r2, r3);
    goto L0829070e;
L082908a4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r1 = 0x06034900u;
    r0 = 0x0830F7D5u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0828eb08(r0, r1, r2, r3);
    goto L0829070e;
L082908b8:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r1 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r3) - (sh_lsr(r2, 4u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (sh_lsr(r2, 4u))) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082908d2;
L082908c8:
    r3 = 0x14241904u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = ext_0828e73a(r0, r1, r2, r3);
    if (r0 != 0) goto L082908da;
L082908d2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082907f8;
L082908da:
    r3 = 0x00000026u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43)) = (uint8_t)r3;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 64)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082908f0;
L082908e8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 142));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082908fa;
L082908f0:
    r3 = r4;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    goto L082907fa;
L082908fa:
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 45));
    *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_0827a028(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    goto L08290896;
L0829091c:
    r2 = r5 + 0x00000008u;
    r0 = r4;
    r0 = ext_0828fafc(r0, r1, r2, r3);
    goto L0829070e;
    return r0;
}
