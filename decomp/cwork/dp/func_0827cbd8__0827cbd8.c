/*
 * func_0827cbd8 — S865 CM4 image, flash 0x0827CBD8, 72 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827cbd8  push {r3, r4, r5, lr}
 *   0x0827cbda  mov r5, r0
 *   0x0827cbdc  mov r4, r1
 *   0x0827cbde  cbnz r1, #0x827cbee
 *   0x0827cbe0  ldr r2, [pc, #0x3c]
 *   0x0827cbe2  movs r3, #0x70
 *   0x0827cbe4  add.w r1, r2, #0x4e
 *   0x0827cbe8  mov r0, r4
 *   0x0827cbea  bl #0x81fc7fc
 *   0x0827cbee  ldr r0, [pc, #0x34]
 *   0x0827cbf0  mov r1, r5
 *   0x0827cbf2  bl #0x81e4e00
 *   0x0827cbf6  cmp r5, #0x40
 *   0x0827cbf8  bne #0x827cc04
 *   0x0827cbfa  mov r0, r4
 *   0x0827cbfc  bl #0x827ca40
 *   0x0827cc00  movs r0, #0
 *   0x0827cc02  pop {r3, r4, r5, pc}
 *   0x0827cc04  cmp r5, #0x20
 *   0x0827cc06  bne #0x827cc10
 *   0x0827cc08  mov r0, r4
 *   0x0827cc0a  bl #0x827caa4
 *   0x0827cc0e  b #0x827cc00
 *   0x0827cc10  ldr r2, [pc, #0x14]
 *   0x0827cc12  movs r3, #0x78
 *   0x0827cc14  add.w r1, r2, #0x4e
 *   0x0827cc18  movs r0, #0
 *   0x0827cc1a  bl #0x81fc7fc
 *   0x0827cc1e  b #0x827cc00
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827ca40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827caa4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827cbd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827cbd8;
L0827cbd8:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    if (r1 != 0) goto L0827cbee;
L0827cbe0:
    r2 = 0x060DBAE4u;
    r3 = 0x00000070u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827cbee:
    r0 = 0x0832CAC0u;
    r1 = r5;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827cc04;
L0827cbfa:
    r0 = r4;
    r0 = ext_0827ca40(r0, r1, r2, r3);
L0827cc00:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827cc04:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827cc10;
L0827cc08:
    r0 = r4;
    r0 = ext_0827caa4(r0, r1, r2, r3);
    goto L0827cc00;
L0827cc10:
    r2 = 0x060DBB5Au;
    r3 = 0x00000078u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L0827cc00;
    return r0;
}
