/*
 * func_08279c4c — S865 CM4 image, flash 0x08279C4C, 58 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08279c4c  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08279c50  mov r5, r0
 *   0x08279c52  bl #0x8287b80
 *   0x08279c56  ldr.w r8, [pc, #0x38]
 *   0x08279c5a  ldr r7, [pc, #0x2c]
 *   0x08279c5c  ldr r6, [pc, #0x2c]
 *   0x08279c5e  ldrh r0, [r5, #4]
 *   0x08279c60  mov r1, r8
 *   0x08279c62  orr r0, r0, #0x14000000
 *   0x08279c66  bl #0x8282d38
 *   0x08279c6a  mov r4, r0
 *   0x08279c6c  cbz r0, #0x8279c82
 *   0x08279c6e  ldr r3, [r0, #4]
 *   0x08279c70  movs r2, #1
 *   0x08279c72  mov r0, r6
 *   0x08279c74  mov r1, r7
 *   0x08279c76  bl #0x81fc2e4
 *   0x08279c7a  ldr r0, [r4, #4]
 *   0x08279c7c  bl #0x8282b50
 *   0x08279c80  b #0x8279c5e
 *   0x08279c82  pop.w {r4, r5, r6, r7, r8, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282b50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287b80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08279c4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L08279c4c;
L08279c4c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r0 = ext_08287b80(r0, r1, r2, r3);
    r8 = 0x082798B5u;
    r7 = 0x0603D0FBu;
    r6 = 0x0830F7B7u;
L08279c5e:
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = r8;
    r0 = (r0 | 0x14000000u);
    r0 = ext_08282d38(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08279c82;
L08279c6e:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r1 = r7;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08282b50(r0, r1, r2, r3);
    goto L08279c5e;
L08279c82:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
