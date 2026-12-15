/*
 * func_0828dad4 — S865 CM4 image, flash 0x0828DAD4, 94 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828dad4  push {r0, r1, r2, r4, r5, lr}
 *   0x0828dad6  mov r4, r0
 *   0x0828dad8  bl #0x82832d0
 *   0x0828dadc  cbz r4, #0x828db2e
 *   0x0828dade  ldrb.w r3, [r4, #0x9d]
 *   0x0828dae2  str r3, [sp, #4]
 *   0x0828dae4  ldrb.w r3, [r4, #0x9c]
 *   0x0828dae8  str r3, [sp]
 *   0x0828daea  ldr r1, [pc, #0x48]
 *   0x0828daec  ldr r0, [pc, #0x48]
 *   0x0828daee  mov r3, r4
 *   0x0828daf0  movs r2, #3
 *   0x0828daf2  bl #0x81fc310
 *   0x0828daf6  ldrb.w r3, [r4, #0x9d]
 *   0x0828dafa  cmp r3, #0x15
 *   0x0828dafc  bne #0x828db0a
 *   0x0828dafe  bl #0x82832ec
 *   0x0828db02  ldr r5, [pc, #0x38]
 *   0x0828db04  mov r0, r5
 *   0x0828db06  add sp, #0xc
 *   0x0828db08  pop {r4, r5, pc}
 *   0x0828db0a  mov r0, r4
 *   0x0828db0c  bl #0x828f2d0
 *   0x0828db10  cbz r0, #0x828db26
 *   0x0828db12  mov r0, r4
 *   0x0828db14  bl #0x828f584
 *   0x0828db18  movs r3, #0x15
 *   0x0828db1a  mov r5, r0
 *   0x0828db1c  strb.w r3, [r4, #0x9d]
 *   0x0828db20  bl #0x82832ec
 *   0x0828db24  b #0x828db04
 *   0x0828db26  mov r0, r4
 *   0x0828db28  bl #0x828f258
 *   0x0828db2c  b #0x828db18
 *   0x0828db2e  ldr r5, [pc, #0xc]
 *   0x0828db30  b #0x828db20
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f258(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f2d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f584(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828dad4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828dad4;
L0828dad4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r4 == 0) goto L0828db2e;
L0828dade:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 157));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 156));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r1 = 0x0603619Eu;
    r0 = 0x0830F7CEu;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 157));
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828db0a;
L0828dafe:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r5 = 0x03FFFFF1u;
L0828db04:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828db0a:
    r0 = r4;
    r0 = ext_0828f2d0(r0, r1, r2, r3);
    if (r0 == 0) goto L0828db26;
L0828db12:
    r0 = r4;
    r0 = ext_0828f584(r0, r1, r2, r3);
L0828db18:
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 157)) = (uint8_t)r3;
L0828db20:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L0828db04;
L0828db26:
    r0 = r4;
    r0 = ext_0828f258(r0, r1, r2, r3);
    goto L0828db18;
L0828db2e:
    r5 = 0x03FFFFF1u;
    goto L0828db20;
    return r0;
}
