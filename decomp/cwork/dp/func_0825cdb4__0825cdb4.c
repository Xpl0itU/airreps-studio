/*
 * func_0825cdb4 — S865 CM4 image, flash 0x0825CDB4, 98 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0825cdb4  push {r0, r1, r4, r5, r6, lr}
 *   0x0825cdb6  bl #0x8263b0c
 *   0x0825cdba  cbz r0, #0x825cdd6
 *   0x0825cdbc  ldr r5, [pc, #0x58]
 *   0x0825cdbe  ldrb r3, [r5]
 *   0x0825cdc0  cmp r3, #0xff
 *   0x0825cdc2  beq #0x825cdda
 *   0x0825cdc4  cbz r3, #0x825ce12
 *   0x0825cdc6  movs r0, #0
 *   0x0825cdc8  cmp r3, #2
 *   0x0825cdca  bne #0x825cdd6
 *   0x0825cdcc  bl #0x8259d58
 *   0x0825cdd0  subs r0, #0
 *   0x0825cdd2  it ne
 *   0x0825cdd4  movs r0, #1
 *   0x0825cdd6  add sp, #8
 *   0x0825cdd8  pop {r4, r5, r6, pc}
 *   0x0825cdda  movs r6, #1
 *   0x0825cddc  add r2, sp, #4
 *   0x0825cdde  mov r1, r5
 *   0x0825cde0  movw r0, #0xfb03
 *   0x0825cde4  str r6, [sp, #4]
 *   0x0825cde6  bl #0x81e63e0
 *   0x0825cdea  mov r4, r0
 *   0x0825cdec  cbnz r0, #0x825ce02
 *   0x0825cdee  ldrb r3, [r5]
 *   0x0825cdf0  ldr r1, [pc, #0x28]
 *   0x0825cdf2  ldr r0, [pc, #0x2c]
 *   0x0825cdf4  mov r2, r6
 *   0x0825cdf6  bl #0x8309260
 *   0x0825cdfa  ldrb r3, [r5]
 *   0x0825cdfc  cbz r3, #0x825ce12
 *   0x0825cdfe  mov r0, r4
 *   0x0825ce00  b #0x825cdc8
 *   0x0825ce02  ldr r0, [pc, #0x1c]
 *   0x0825ce04  ldr r1, [pc, #0x1c]
 *   0x0825ce06  strb r6, [r5]
 *   0x0825ce08  movs r2, #0
 *   0x0825ce0a  bl #0x8309260
 *   0x0825ce0e  movs r0, #0
 *   0x0825ce10  b #0x825cdd6
 *   0x0825ce12  movs r0, #1
 *   0x0825ce14  b #0x825cdd6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259d58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08263b0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0825cdb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0825cdb4;
L0825cdb4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08263b0c(r0, r1, r2, r3);
    if (r0 == 0) goto L0825cdd6;
L0825cdbc:
    r5 = 0x14207D1Du;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0825cdda;
L0825cdc4:
    if (r3 == 0) goto L0825ce12;
L0825cdc6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0825cdc8:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0825cdd6;
L0825cdcc:
    r0 = ext_08259d58(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
L0825cdd6:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0825cdda:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r1 = r5;
    r0 = 0xFB03u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r6;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0825ce02;
L0825cdee:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x060B890Cu;
    r0 = 0x08339008u;
    r2 = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    if (r3 == 0) goto L0825ce12;
L0825cdfe:
    r0 = r4;
    goto L0825cdc8;
L0825ce02:
    r0 = 0x08339008u;
    r1 = 0x060B8949u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r6;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825cdd6;
L0825ce12:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0825cdd6;
    return r0;
}
