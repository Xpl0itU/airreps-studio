/*
 * func_082955e0 — S865 CM4 image, flash 0x082955E0, 168 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082955e0  push {r4, r5, r6, r7, lr}
 *   0x082955e2  ldr r4, [pc, #0xa4]
 *   0x082955e4  sub sp, #0x14
 *   0x082955e6  mov r7, r0
 *   0x082955e8  mov r5, r1
 *   0x082955ea  bl #0x82832d0
 *   0x082955ee  ldrb r0, [r4, #8]
 *   0x082955f0  bl #0x82950f2
 *   0x082955f4  mov r2, r0
 *   0x082955f6  cbnz r0, #0x8295608
 *   0x082955f8  ldr r1, [pc, #0x90]
 *   0x082955fa  ldr r0, [pc, #0x94]
 *   0x082955fc  bl #0x81fc310
 *   0x08295600  bl #0x82832ec
 *   0x08295604  ldr r0, [pc, #0x8c]
 *   0x08295606  b #0x8295632
 *   0x08295608  mov r0, r5
 *   0x0829560a  bl #0x82752bc
 *   0x0829560e  cbz r0, #0x8295636
 *   0x08295610  mov r2, r0
 *   0x08295612  str r0, [sp, #0xc]
 *   0x08295614  ldr r1, [pc, #0x80]
 *   0x08295616  ldr r0, [r4]
 *   0x08295618  bl #0x8281ef2
 *   0x0829561c  ldr r3, [sp, #0xc]
 *   0x0829561e  cbz r0, #0x8295636
 *   0x08295620  ldr r1, [pc, #0x78]
 *   0x08295622  str r0, [sp]
 *   0x08295624  movs r2, #2
 *   0x08295626  ldr r0, [pc, #0x68]
 *   0x08295628  bl #0x81fc310
 *   0x0829562c  bl #0x82832ec
 *   0x08295630  movs r0, #0
 *   0x08295632  add sp, #0x14
 *   0x08295634  pop {r4, r5, r6, r7, pc}
 *   0x08295636  bl #0x82953b0
 *   0x0829563a  mov r4, r0
 *   0x0829563c  cbnz r0, #0x8295644
 *   0x0829563e  ldr r1, [pc, #0x60]
 *   0x08295640  mov r2, r0
 *   0x08295642  b #0x82955fa
 *   0x08295644  mov r0, r5
 *   0x08295646  bl #0x8275c98
 *   0x0829564a  mov r6, r0
 *   0x0829564c  cbnz r0, #0x8295660
 *   0x0829564e  mov r2, r0
 *   0x08295650  ldr r1, [pc, #0x50]
 *   0x08295652  ldr r0, [pc, #0x3c]
 *   0x08295654  bl #0x81fc310
 *   0x08295658  mov r0, r4
 *   0x0829565a  bl #0x8295454
 *   0x0829565e  b #0x8295600
 *   0x08295660  str r0, [r4, #4]
 *   0x08295662  movs r2, #1
 *   0x08295664  ldr r0, [pc, #0x20]
 *   0x08295666  mov r1, r4
 *   0x08295668  movs r5, #0
 *   0x0829566a  bl #0x8281ea4
 *   0x0829566e  ldr r0, [pc, #0x20]
 *   0x08295670  ldr r1, [pc, #0x34]
 *   0x08295672  str r4, [r7]
 *   0x08295674  mov r3, r6
 *   0x08295676  movs r2, #3
 *   0x08295678  strd r4, r5, [sp]
 *   0x0829567c  bl #0x81fc310
 *   0x08295680  bl #0x82832ec
 *   0x08295684  mov r0, r5
 *   0x08295686  b #0x8295632
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275c98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082950f2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295454(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082955e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082955e0;
L082955e0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1424193Cu;
    r7 = r0;
    r5 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r0 = ext_082950f2(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L08295608;
L082955f8:
    r1 = 0x060317ABu;
L082955fa:
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
L08295600:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L08295632;
L08295608:
    r0 = r5;
    r0 = ext_082752bc(r0, r1, r2, r3);
    if (r0 == 0) goto L08295636;
L08295610:
    r2 = r0;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r1 = 0x082950E9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 996));
    if (r0 == 0) goto L08295636;
L08295620:
    r1 = 0x0603174Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r0;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08295632:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295636:
    r0 = ext_082953b0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08295644;
L0829563e:
    r1 = 0x06031706u;
    r2 = r0;
    goto L082955fa;
L08295644:
    r0 = r5;
    r0 = ext_08275c98(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08295660;
L0829564e:
    r2 = r0;
    r1 = 0x060316BCu;
    r0 = 0x0832E2E4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08295454(r0, r1, r2, r3);
    goto L08295600;
L08295660:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x1424193Cu;
    r1 = r4;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = 0x0832E2E4u;
    r1 = 0x06031659u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r4;
    r3 = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r5;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r5;
    goto L08295632;
    return r0;
}
