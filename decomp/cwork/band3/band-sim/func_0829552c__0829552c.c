/*
 * func_0829552c — S865 CM4 image, flash 0x0829552C, 148 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0829552c  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x0829552e  movs r3, #0xff
 *   0x08295530  mov r5, r0
 *   0x08295532  strb.w r3, [sp, #0xf]
 *   0x08295536  mov r6, r1
 *   0x08295538  bl #0x82832d0
 *   0x0829553c  mov r1, r5
 *   0x0829553e  movs r0, #0xd
 *   0x08295540  bl #0x8282898
 *   0x08295544  ldr r3, [pc, #0x78]
 *   0x08295546  ldrb r3, [r3, #8]
 *   0x08295548  cmp r3, #0x40
 *   0x0829554a  beq #0x8295562
 *   0x0829554c  ldr r1, [pc, #0x74]
 *   0x0829554e  movs r2, #1
 *   0x08295550  ldr r0, [pc, #0x74]
 *   0x08295552  ldr r4, [pc, #0x78]
 *   0x08295554  bl #0x81fc310
 *   0x08295558  bl #0x82832ec
 *   0x0829555c  mov r0, r4
 *   0x0829555e  add sp, #0x10
 *   0x08295560  pop {r4, r5, r6, pc}
 *   0x08295562  cbz r0, #0x829556c
 *   0x08295564  ldr r1, [pc, #0x68]
 *   0x08295566  mov r3, r5
 *   0x08295568  movs r2, #1
 *   0x0829556a  b #0x8295550
 *   0x0829556c  ldr r0, [r5, #4]
 *   0x0829556e  add.w r1, sp, #0xf
 *   0x08295572  bl #0x8277440
 *   0x08295576  mov r4, r0
 *   0x08295578  cbz r0, #0x829558c
 *   0x0829557a  ldr r1, [pc, #0x58]
 *   0x0829557c  ldr r0, [pc, #0x48]
 *   0x0829557e  mov r3, r5
 *   0x08295580  movs r2, #1
 *   0x08295582  bl #0x81fc310
 *   0x08295586  bl #0x82832ec
 *   0x0829558a  b #0x829555c
 *   0x0829558c  ldrb.w r1, [sp, #0xf]
 *   0x08295590  ldr r0, [r5, #4]
 *   0x08295592  orrs r1, r6
 *   0x08295594  bl #0x8277490
 *   0x08295598  ldrb.w r3, [sp, #0xf]
 *   0x0829559c  str r0, [sp, #4]
 *   0x0829559e  orrs r3, r6
 *   0x082955a0  mov r4, r0
 *   0x082955a2  str r3, [sp]
 *   0x082955a4  ldr r1, [pc, #0x30]
 *   0x082955a6  ldr r0, [pc, #0x20]
 *   0x082955a8  mov r3, r5
 *   0x082955aa  movs r2, #3
 *   0x082955ac  bl #0x81fc310
 *   0x082955b0  cbz r4, #0x82955b8
 *   0x082955b2  ldr r3, [pc, #0x28]
 *   0x082955b4  cmp r4, r3
 *   0x082955b6  bne #0x8295586
 *   0x082955b8  orn r6, r6, #0x7f
 *   0x082955bc  strb r6, [r5, #0xc]
 *   0x082955be  b #0x8295586
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08277490(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282898(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0829552c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829552c;
L0829552c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    *(volatile uint8_t *)((_frame + 1007)) = (uint8_t)r3;
    r6 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = r5;
    r0 = 0x0000000Du;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282898(r0, r1, r2, r3);
    r3 = 0x1424193Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295562;
L0829554c:
    r1 = 0x060318EAu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08295550:
    r0 = 0x0832E2E4u;
    r4 = 0x03FFFFF1u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L0829555c:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295562:
    if (r0 == 0) goto L0829556c;
L08295564:
    r1 = 0x060318A2u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08295550;
L0829556c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Fu;
    r0 = ext_08277440(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0829558c;
L0829557a:
    r1 = 0x06031851u;
    r0 = 0x0832E2E4u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L08295586:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L0829555c;
L0829558c:
    r1 = *(volatile uint8_t *)((_frame + 1007));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = (r1 | r6);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08277490(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 1007));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r3 = (r3 | r6);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x060317F0u;
    r0 = 0x0832E2E4u;
    r3 = r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    if (r4 == 0) goto L082955b8;
L082955b2:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295586;
L082955b8:
    r6 = (r6 | ~0x0000007Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r6;
    goto L08295586;
    return r0;
}
