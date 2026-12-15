/*
 * func_0828a74c — S865 CM4 image, flash 0x0828A74C, 662 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828a74c  movs r4, #0
 *   0x0828a74e  movs r2, #0x20
 *   0x0828a750  movs r1, #0
 *   0x0828a752  add r0, sp, #0x24
 *   0x0828a754  bl #0x82665c0
 *   0x0828a758  mov r1, r4
 *   0x0828a75a  movs r2, #0x88
 *   0x0828a75c  add r0, sp, #0x48
 *   0x0828a75e  str r4, [sp, #0x44]
 *   0x0828a760  bl #0x82665c0
 *   0x0828a764  add r0, sp, #0x24
 *   0x0828a766  strd r4, r4, [sp, #0x1c]
 *   0x0828a76a  str r4, [sp, #0x18]
 *   0x0828a76c  bl #0x828bf78
 *   0x0828a770  ldr r3, [sp, #0x40]
 *   0x0828a772  str r3, [sp, #0x14]
 *   0x0828a774  ldr r3, [sp, #0x3c]
 *   0x0828a776  str r3, [sp, #0x10]
 *   0x0828a778  ldr r3, [sp, #0x38]
 *   0x0828a77a  str r3, [sp, #0xc]
 *   0x0828a77c  ldr r3, [sp, #0x34]
 *   0x0828a77e  str r3, [sp, #8]
 *   0x0828a780  ldr r3, [sp, #0x30]
 *   0x0828a782  str r3, [sp, #4]
 *   0x0828a784  add r4, sp, #0x44
 *   0x0828a786  ldr r3, [sp, #0x2c]
 *   0x0828a788  ldr r2, [pc, #0x29c]
 *   0x0828a78a  str r3, [sp]
 *   0x0828a78c  movs r1, #0x8c
 *   0x0828a78e  ldr r3, [sp, #0x28]
 *   0x0828a790  mov r0, r4
 *   0x0828a792  bl #0x83062e0
 *   0x0828a796  mov r0, r4
 *   0x0828a798  str r4, [sp, #0x1c]
 *   0x0828a79a  bl #0x81cb184
 *   0x0828a79e  add r2, sp, #0x1c
 *   0x0828a7a0  strh.w r0, [sp, #0x20]
 *   0x0828a7a4  movs r1, #0x40
 *   0x0828a7a6  mov r0, r5
 *   0x0828a7a8  bl #0x828c988
 *   0x0828a7ac  add r2, sp, #0x18
 *   0x0828a7ae  movs r1, #0x41
 *   0x0828a7b0  mov r0, r5
 *   0x0828a7b2  bl #0x828c988
 *   0x0828a7b6  b #0x828a9de
 *   0x0828a9de  mov r4, r0
 *   0x0828a9e0  b #0x828a436
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bf78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828a74c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828a74c;
L0828a74c:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000024u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = r4;
    r2 = 0x00000088u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000048u;
    *(volatile uint32_t *)((_frame + 1092)) = (uint32_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 1052)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1052)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 1048)) = (uint32_t)r4;
    r0 = ext_0828bf78(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1088));
    *(volatile uint32_t *)((_frame + 1044)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1084));
    *(volatile uint32_t *)((_frame + 1040)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1080));
    *(volatile uint32_t *)((_frame + 1036)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1076));
    *(volatile uint32_t *)((_frame + 1032)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1072));
    *(volatile uint32_t *)((_frame + 1028)) = (uint32_t)r3;
    r4 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000044u;
    r3 = *(volatile uint32_t *)((_frame + 1068));
    r2 = 0x0832D71Eu;
    *(volatile uint32_t *)((_frame + 1024)) = (uint32_t)r3;
    r1 = 0x0000008Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)((_frame + 1064));
    r0 = r4;
    r0 = ext_083062e0(r0, r1, r2, r3);
    r0 = r4;
    *(volatile uint32_t *)((_frame + 1052)) = (uint32_t)r4;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x0000001Cu;
    *(volatile uint16_t *)((_frame + 1056)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000018u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    goto L0828a9de;
L0828a9de:
    r4 = r0;
    return r0;
    return r0;
}
