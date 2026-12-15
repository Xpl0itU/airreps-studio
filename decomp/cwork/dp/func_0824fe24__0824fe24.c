/*
 * func_0824fe24 — S865 CM4 image, flash 0x0824FE24, 92 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0824fe24  push {r4, r5, lr}
 *   0x0824fe26  sub sp, #0x14
 *   0x0824fe28  mov r5, r0
 *   0x0824fe2a  bl #0x820e47c
 *   0x0824fe2e  cmp r0, #0xf
 *   0x0824fe30  bls #0x824fe64
 *   0x0824fe32  movs r1, #1
 *   0x0824fe34  movs r0, #0
 *   0x0824fe36  bl #0x820e268
 *   0x0824fe3a  uxtb r0, r0
 *   0x0824fe3c  cbz r5, #0x824fe5e
 *   0x0824fe3e  cmp r0, #0xf
 *   0x0824fe40  bne #0x824fe7c
 *   0x0824fe42  movs r3, #0x34
 *   0x0824fe44  movs r1, #0
 *   0x0824fe46  str r3, [sp]
 *   0x0824fe48  mov r0, sp
 *   0x0824fe4a  movs r3, #1
 *   0x0824fe4c  strd r1, r1, [sp, #4]
 *   0x0824fe50  str r1, [sp, #0xc]
 *   0x0824fe52  strh.w r3, [sp, #4]
 *   0x0824fe56  bl #0x8256ac0
 *   0x0824fe5a  add sp, #0x14
 *   0x0824fe5c  pop {r4, r5, pc}
 *   0x0824fe5e  cbnz r0, #0x824fe7c
 *   0x0824fe60  movs r3, #0x33
 *   0x0824fe62  b #0x824fe44
 *   0x0824fe64  movs r1, #2
 *   0x0824fe66  movs r0, #0
 *   0x0824fe68  bl #0x820e268
 *   0x0824fe6c  uxtb r4, r0
 *   0x0824fe6e  cbz r5, #0x824fe78
 *   0x0824fe70  bl #0x8225e6c
 *   0x0824fe74  cmp r0, r4
 *   0x0824fe76  b #0x824fe40
 *   0x0824fe78  cmp r4, #0
 *   0x0824fe7a  beq #0x824fe60
 *   0x0824fe7c  movs r3, #0x32
 *   0x0824fe7e  b #0x824fe44
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e268(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e47c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08225e6c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256ac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0824fe24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824fe24;
L0824fe24:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_0820e47c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824fe64;
L0824fe32:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e268(r0, r1, r2, r3);
    r0 = r0 & 0xFFu;
    if (r5 == 0) goto L0824fe5e;
L0824fe3e:
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824fe40:
    if (!fZ) goto L0824fe7c;
L0824fe42:
    r3 = 0x00000034u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824fe44:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 992);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 996)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r0 = ext_08256ac0(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824fe5e:
    if (r0 != 0) goto L0824fe7c;
L0824fe60:
    r3 = 0x00000033u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824fe44;
L0824fe64:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820e268(r0, r1, r2, r3);
    r4 = r0 & 0xFFu;
    if (r5 == 0) goto L0824fe78;
L0824fe70:
    r0 = ext_08225e6c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824fe40;
L0824fe78:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824fe60;
L0824fe7c:
    r3 = 0x00000032u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824fe44;
    return r0;
}
