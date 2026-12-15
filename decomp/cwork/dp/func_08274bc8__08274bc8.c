/*
 * func_08274bc8 — S865 CM4 image, flash 0x08274BC8, 102 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08274bc8  push {r4, r5, r6, r7, lr}
 *   0x08274bca  sub sp, #0x1c
 *   0x08274bcc  mov r7, r3
 *   0x08274bce  mov r4, r0
 *   0x08274bd0  mov r5, r1
 *   0x08274bd2  mov r6, r2
 *   0x08274bd4  bl #0x82832d0
 *   0x08274bd8  ldr r1, [pc, #0x54]
 *   0x08274bda  ldr r0, [pc, #0x58]
 *   0x08274bdc  movs r2, #0
 *   0x08274bde  bl #0x81fc2e4
 *   0x08274be2  ldr r3, [pc, #0x54]
 *   0x08274be4  ldrb.w r3, [r3, #0x15c]
 *   0x08274be8  cbnz r3, #0x8274c02
 *   0x08274bea  mov r3, r7
 *   0x08274bec  mov r2, r6
 *   0x08274bee  mov r1, r5
 *   0x08274bf0  mov r0, r4
 *   0x08274bf2  bl #0x8273e1c
 *   0x08274bf6  mov r4, r0
 *   0x08274bf8  bl #0x82832ec
 *   0x08274bfc  mov r0, r4
 *   0x08274bfe  add sp, #0x1c
 *   0x08274c00  pop {r4, r5, r6, r7, pc}
 *   0x08274c02  cbz r4, #0x8274c14
 *   0x08274c04  ldrb r0, [r4]
 *   0x08274c06  cbnz r0, #0x8274c16
 *   0x08274c08  add r2, sp, #0x14
 *   0x08274c0a  movs r1, #1
 *   0x08274c0c  str r0, [sp, #0x14]
 *   0x08274c0e  bl #0x8273a44
 *   0x08274c12  b #0x8274bf6
 *   0x08274c14  movs r0, #3
 *   0x08274c16  movs r2, #0
 *   0x08274c18  movs r3, #1
 *   0x08274c1a  strd r7, r3, [sp, #8]
 *   0x08274c1e  strd r5, r6, [sp]
 *   0x08274c22  mov r3, r0
 *   0x08274c24  mov r1, r2
 *   0x08274c26  mov r0, r2
 *   0x08274c28  bl #0x8274a30
 *   0x08274c2c  b #0x8274bf6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273a44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08273e1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08274bc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08274bc8;
L08274bc8:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r3;
    r4 = r0;
    r5 = r1;
    r6 = r2;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x06048DE8u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 348));
    if (r3 != 0) goto L08274c02;
L08274bea:
    r3 = r7;
    r2 = r6;
    r1 = r5;
    r0 = r4;
    r0 = ext_08273e1c(r0, r1, r2, r3);
L08274bf6:
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08274c02:
    if (r4 == 0) goto L08274c14;
L08274c04:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 != 0) goto L08274c16;
L08274c08:
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
    r0 = ext_08273a44(r0, r1, r2, r3);
    goto L08274bf6;
L08274c14:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08274c16:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 976)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r6;
    r3 = r0;
    r1 = r2;
    r0 = r2;
    r0 = ext_08274a30(r0, r1, r2, r3);
    goto L08274bf6;
    return r0;
}
