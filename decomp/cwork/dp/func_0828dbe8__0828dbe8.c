/*
 * func_0828dbe8 — S865 CM4 image, flash 0x0828DBE8, 78 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828dbe8  push {r0, r1, r2, r4, r5, lr}
 *   0x0828dbea  mov r5, r0
 *   0x0828dbec  bl #0x82832d0
 *   0x0828dbf0  ldrb.w r3, [r5, #0x9c]
 *   0x0828dbf4  ldrb.w r2, [r5, #0x9d]
 *   0x0828dbf8  cmp r3, #3
 *   0x0828dbfa  bne #0x828dc00
 *   0x0828dbfc  cmp r2, #0x14
 *   0x0828dbfe  bne #0x828dc18
 *   0x0828dc00  ldr r1, [pc, #0x34]
 *   0x0828dc02  ldr r0, [pc, #0x38]
 *   0x0828dc04  str r2, [sp]
 *   0x0828dc06  movs r2, #2
 *   0x0828dc08  bl #0x81fc310
 *   0x0828dc0c  bl #0x82832ec
 *   0x0828dc10  ldr r4, [pc, #0x2c]
 *   0x0828dc12  mov r0, r4
 *   0x0828dc14  add sp, #0xc
 *   0x0828dc16  pop {r4, r5, pc}
 *   0x0828dc18  mov r0, r5
 *   0x0828dc1a  bl #0x828f65c
 *   0x0828dc1e  mov r4, r0
 *   0x0828dc20  cbz r0, #0x828dc28
 *   0x0828dc22  ldr r3, [pc, #0x20]
 *   0x0828dc24  cmp r0, r3
 *   0x0828dc26  bne #0x828dc30
 *   0x0828dc28  movs r3, #0x14
 *   0x0828dc2a  strb.w r3, [r5, #0x9d]
 *   0x0828dc2e  movs r4, #0
 *   0x0828dc30  bl #0x82832ec
 *   0x0828dc34  b #0x828dc12
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828f65c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828dbe8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828dbe8;
L0828dbe8:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 156));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 157));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828dc00;
L0828dbfc:
    { int64_t _d = (int64_t)(r2) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000014u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828dc18;
L0828dc00:
    r1 = 0x06036083u;
    r0 = 0x0830F7CEu;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L0828dc12:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828dc18:
    r0 = r5;
    r0 = ext_0828f65c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828dc28;
L0828dc22:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828dc30;
L0828dc28:
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 157)) = (uint8_t)r3;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0828dc30:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L0828dc12;
    return r0;
}
