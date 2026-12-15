/*
 * func_082512ac — S865 CM4 image, flash 0x082512AC, 432 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082512ac  push {r4, r5, r6, lr}
 *   0x082512ae  mov r5, r0
 *   0x082512b0  sub sp, #0x18
 *   0x082512b2  mov r4, r2
 *   0x082512b4  mov r6, r3
 *   0x082512b6  cmp r1, #0xe
 *   0x082512b8  bhi #0x825138c
 *   0x082512ba  tbb [pc, r1]
 *   0x082512ce  cbz r2, #0x82512da
 *   0x082512d0  cmp r2, #1
 *   0x082512d2  beq #0x825131c
 *   0x082512d4  movs r0, #1
 *   0x082512d6  add sp, #0x18
 *   0x082512d8  pop {r4, r5, r6, pc}
 *   0x082512da  ldr r1, [pc, #0x180]
 *   0x082512dc  ldr r0, [pc, #0x180]
 *   0x082512de  bl #0x8309260
 *   0x082512e2  bl #0x81f79b0
 *   0x082512e6  str r6, [r5]
 *   0x082512e8  ldrh r3, [r6]
 *   0x082512ea  strh.w r3, [sp, #0x14]
 *   0x082512ee  strb r4, [r6]
 *   0x082512f0  ldrh r3, [r6, #4]
 *   0x082512f2  strh.w r3, [sp, #0x16]
 *   0x082512f6  ldr r3, [r5]
 *   0x082512f8  strb r4, [r3, #1]
 *   0x082512fa  ldr r3, [r5]
 *   0x082512fc  add r1, sp, #0x14
 *   0x082512fe  strh r4, [r3, #4]
 *   0x08251300  mov r0, r5
 *   0x08251302  bl #0x8251208
 *   0x08251306  strd r4, r4, [sp, #8]
 *   0x0825130a  strd r4, r4, [sp]
 *   0x0825130e  movs r3, #0xf
 *   0x08251310  movs r2, #1
 *   0x08251312  movs r1, #4
 *   0x08251314  mov r0, r4
 *   0x08251316  bl #0x824079c
 *   0x0825131a  b #0x82512d4
 *   0x0825131c  movs r2, #0
 *   0x0825131e  ldr r1, [pc, #0x144]
 *   0x08251320  ldr r0, [pc, #0x13c]
 *   0x08251322  bl #0x8309260
 *   0x08251326  bl #0x81f79d0
 *   0x0825132a  ldr r0, [r5]
 *   0x0825132c  movs r5, #0
 *   0x0825132e  strh r5, [r0]
 *   0x08251330  mov r1, r4
 *   0x08251332  bl #0x82511b4
 *   0x08251336  movs r3, #0x10
 *   0x08251338  mov r2, r4
 *   0x0825133a  movs r1, #4
 *   0x0825133c  strd r5, r5, [sp, #8]
 *   0x08251340  strd r5, r5, [sp]
 *   0x08251344  mov r0, r5
 *   0x08251346  bl #0x824079c
 *   0x0825134a  strd r5, r5, [sp, #8]
 *   0x0825134e  strd r5, r5, [sp]
 *   0x08251352  movs r3, #0xf
 *   0x08251354  mov r2, r4
 *   0x08251356  movs r1, #4
 *   0x08251358  mov r0, r5
 *   0x0825135a  b #0x8251316
 *   0x0825135c  add r1, sp, #0x14
 *   0x0825135e  add.w r0, sp, #0x13
 *   0x08251362  bl #0x8251a5c
 *   0x08251366  cbz r6, #0x825137c
 *   0x08251368  ldrh r0, [r6]
 *   0x0825136a  cmp r0, #0x98
 *   0x0825136c  bne #0x825138c
 *   0x0825136e  bl #0x825113c
 *   0x08251372  mov r1, r5
 *   0x08251374  mov r0, r5
 *   0x08251376  bl #0x8240758
 *   0x0825137a  b #0x82512d4
 *   0x0825137c  ldrb.w r1, [sp, #0x14]
 *   0x08251380  ldrb.w r0, [sp, #0x13]
 *   0x08251384  bl #0x82536b0
 *   0x08251388  b #0x825136a
 *   0x0825138a  cbz r2, #0x8251390
 *   0x0825138c  movs r0, #0
 *   0x0825138e  b #0x82512d6
 *   0x08251390  mov r1, r6
 *   0x08251392  bl #0x8251208
 *   0x08251396  b #0x82512d4
 *   0x08251398  cmp r2, #0x10
 *   0x0825139a  bne #0x82513ba
 *   0x0825139c  ldr r4, [r0]
 *   0x0825139e  ldr r1, [pc, #0xc8]
 *   0x082513a0  ldr r0, [pc, #0xbc]
 *   0x082513a2  movs r2, #0
 *   0x082513a4  bl #0x8309260
 *   0x082513a8  ldrb r3, [r4]
 *   0x082513aa  cmp r3, #0
 *   0x082513ac  beq #0x825138c
 *   0x082513ae  movs r2, #4
 *   0x082513b0  movs r1, #0
 *   0x082513b2  movs r0, #5
 *   0x082513b4  bl #0x8253972
 *   0x082513b8  b #0x82512d4
 *   0x082513ba  cmp r2, #0xf
 *   0x082513bc  bne #0x82513c6
 *   0x082513be  movs r0, #0x1a
 *   0x082513c0  bl #0x82536bc
 *   0x082513c4  b #0x82512d4
 *   0x082513c6  cmp r2, #0x12
 *   0x082513c8  bne #0x825138c
 *   0x082513ca  ldr r4, [r0]
 *   0x082513cc  ldr r1, [pc, #0x9c]
 *   0x082513ce  ldrb r3, [r4, #6]
 *   0x082513d0  ldr r0, [pc, #0x8c]
 *   0x082513d2  movs r2, #1
 *   0x082513d4  bl #0x8309260
 *   0x082513d8  ldrb r3, [r4, #6]
 *   0x082513da  ldrh r2, [r4, #4]
 *   0x082513dc  adds r3, #1
 *   0x082513de  uxtb r3, r3
 *   0x082513e0  strb r3, [r4, #6]
 *   0x082513e2  cbz r2, #0x82513f6
 *   0x082513e4  asrs r2, r2, #2
 *   0x082513e6  cmp r3, r2
 *   0x082513e8  blt #0x82513fa
 *   0x082513ea  ldr r1, [pc, #0x84]
 *   0x082513ec  ldr r0, [pc, #0x70]
 *   0x082513ee  movs r2, #0
 *   0x082513f0  bl #0x8309260
 *   0x082513f4  b #0x8251372
 *   0x082513f6  movs r2, #7
 *   0x082513f8  b #0x82513e6
 *   0x082513fa  ldr r0, [r5]
 *   0x082513fc  bl #0x8251160
 *   0x08251400  b #0x82512d4
 *   0x08251402  ldr r3, [pc, #0x70]
 *   0x08251404  cmp r2, r3
 *   0x08251406  bne #0x825138c
 *   0x08251408  cmp r6, #0
 *   0x0825140a  beq #0x825138c
 *   0x0825140c  ldrh r3, [r6, #2]
 *   0x0825140e  cmp r3, #0xf
 *   0x08251410  bls #0x825138c
 *   0x08251412  ldr r1, [pc, #0x64]
 *   0x08251414  movs r2, #0
 *   0x08251416  ldr r0, [pc, #0x48]
 *   0x08251418  bl #0x8309260
 *   0x0825141c  bl #0x825113c
 *   0x08251420  mov r1, r5
 *   0x08251422  mov r0, r5
 *   0x08251424  bl #0x8240758
 *   0x08251428  b #0x825138c
 *   0x0825142a  ldr r3, [pc, #0x50]
 *   0x0825142c  cmp r2, r3
 *   0x0825142e  bne #0x825138c
 *   0x08251430  ldrb r3, [r6, #6]
 *   0x08251432  cmp r3, #0
 *   0x08251434  beq #0x825138c
 *   0x08251436  ldrb r3, [r6, #7]
 *   0x08251438  cmp r3, #0
 *   0x0825143a  bne #0x825138c
 *   0x0825143c  bl #0x8221b84
 *   0x08251440  bics r2, r0, #0x40
 *   0x08251444  beq #0x825144c
 *   0x08251446  ldr r1, [pc, #0x38]
 *   0x08251448  movs r2, #0
 *   0x0825144a  b #0x8251416
 *   0x0825144c  mov r1, r2
 *   0x0825144e  mvn r0, #0x100
 *   0x08251452  bl #0x81ff2dc
 *   0x08251456  cmp r0, #0
 *   0x08251458  beq #0x8251446
 *   0x0825145a  b #0x825138c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f79b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f79d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08240758(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824079c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825113c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251160(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082511b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251208(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08251a5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253972(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_082512ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082512ac;
L082512ac:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r2;
    r6 = r3;
    { int64_t _d = (int64_t)(r1) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Eu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0825138c;
L082512ba:
    switch (r1) {
    case 0: goto L082512ce;
    case 1: goto L08251398;
    case 2: goto L0825135c;
    case 3: goto L0825138c;
    case 4: goto L0825138c;
    case 5: goto L0825138c;
    case 6: goto L08251402;
    case 7: goto L0825142a;
    case 8: goto L0825138c;
    case 9: goto L0825138c;
    case 10: goto L0825138c;
    case 11: goto L0825138c;
    case 12: goto L0825138c;
    case 13: goto L0825138c;
    case 14: goto L0825138a;
    default: return r0; }
L082512ce:
    if (r2 == 0) goto L082512da;
L082512d0:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825131c;
L082512d4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082512d6:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082512da:
    r1 = 0x060ABFA5u;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081f79b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r6;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r4;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint16_t *)((_frame + 1006)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000014u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r4;
    r0 = r5;
    r0 = ext_08251208(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r4;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
L08251316:
    r0 = ext_0824079c(r0, r1, r2, r3);
    goto L082512d4;
L0825131c:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060ABFDBu;
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081f79d0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r5;
    r1 = r4;
    r0 = ext_082511b4(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 984)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r5;
    r0 = r5;
    r0 = ext_0824079c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 984)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r5;
    r3 = 0x0000000Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4;
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    goto L08251316;
L0825135c:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000014u;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000013u;
    r0 = ext_08251a5c(r0, r1, r2, r3);
    if (r6 == 0) goto L0825137c;
L08251368:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
L0825136a:
    { int64_t _d = (int64_t)(r0) - (0x00000098u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000098u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825138c;
L0825136e:
    r0 = ext_0825113c(r0, r1, r2, r3);
L08251372:
    r1 = r5;
    r0 = r5;
    r0 = ext_08240758(r0, r1, r2, r3);
    goto L082512d4;
L0825137c:
    r1 = *(volatile uint8_t *)((_frame + 1004));
    r0 = *(volatile uint8_t *)((_frame + 1003));
    r0 = ext_082536b0(r0, r1, r2, r3);
    goto L0825136a;
L0825138a:
    if (r2 == 0) goto L08251390;
L0825138c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082512d6;
L08251390:
    r1 = r6;
    r0 = ext_08251208(r0, r1, r2, r3);
    goto L082512d4;
L08251398:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082513ba;
L0825139c:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060AC012u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825138c;
L082513ae:
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08253972(r0, r1, r2, r3);
    goto L082512d4;
L082513ba:
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082513c6;
L082513be:
    r0 = 0x0000001Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082536bc(r0, r1, r2, r3);
    goto L082512d4;
L082513c6:
    { int64_t _d = (int64_t)(r2) - (0x00000012u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000012u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825138c;
L082513ca:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060AC06Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    if (r2 == 0) goto L082513f6;
L082513e4:
    r2 = sh_asr(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L082513e6:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082513fa;
L082513ea:
    r1 = 0x060AC0B6u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08251372;
L082513f6:
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082513e6;
L082513fa:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_08251160(r0, r1, r2, r3);
    goto L082512d4;
L08251402:
    r3 = 0xF8112000u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825138c;
L08251408:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825138c;
L0825140c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0825138c;
L08251412:
    r1 = 0x060AC0FBu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08251416:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0825113c(r0, r1, r2, r3);
    r1 = r5;
    r0 = r5;
    r0 = ext_08240758(r0, r1, r2, r3);
    goto L0825138c;
L0825142a:
    r3 = 0xF8210002u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825138c;
L08251430:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825138c;
L08251436:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825138c;
L0825143c:
    r0 = ext_08221b84(r0, r1, r2, r3);
    r2 = (r0 & ~0x00000040u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825144c;
L08251446:
    r1 = 0x060AC13Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08251416;
L0825144c:
    r1 = r2;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08251446;
L0825145a:
    goto L0825138c;
    return r0;
}
