/*
 * func_08275c34 — S865 CM4 image, flash 0x08275C34, 80 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08275c34  push {r4, r5, r6, lr}
 *   0x08275c36  ldr r6, [pc, #0x4c]
 *   0x08275c38  ldr.w r0, [r6, #0x1b4]
 *   0x08275c3c  cbz r0, #0x8275c42
 *   0x08275c3e  bl #0x827590c
 *   0x08275c42  ldr.w r5, [r6, #0x170]
 *   0x08275c46  mov r4, r0
 *   0x08275c48  ldr.w r3, [r6, #0x1b4]
 *   0x08275c4c  cbz r3, #0x8275c6e
 *   0x08275c4e  cbz r4, #0x8275c82
 *   0x08275c50  ldr r3, [pc, #0x34]
 *   0x08275c52  ldr r0, [pc, #0x38]
 *   0x08275c54  mov.w r2, #0x1f4
 *   0x08275c58  movs r1, #0
 *   0x08275c5a  bl #0x8282cb4
 *   0x08275c5e  pop.w {r4, r5, r6, lr}
 *   0x08275c62  mov r3, r0
 *   0x08275c64  ldr r1, [pc, #0x28]
 *   0x08275c66  ldr r0, [pc, #0x2c]
 *   0x08275c68  movs r2, #1
 *   0x08275c6a  b.w #0x81fc33c
 *   0x08275c6e  cmp r5, #0
 *   0x08275c70  beq #0x8275c4e
 *   0x08275c72  ldrb r3, [r5, #0x19]
 *   0x08275c74  cbz r3, #0x8275c7e
 *   0x08275c76  mov r0, r5
 *   0x08275c78  bl #0x827590c
 *   0x08275c7c  orrs r4, r0
 *   0x08275c7e  ldr r5, [r5]
 *   0x08275c80  b #0x8275c48
 *   0x08275c82  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827590c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08275c34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08275c34;
L08275c34:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14241518u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 436));
    if (r0 == 0) goto L08275c42;
L08275c3e:
    r0 = ext_0827590c(r0, r1, r2, r3);
L08275c42:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 368));
    r4 = r0;
L08275c48:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 436));
    if (r3 == 0) goto L08275c6e;
L08275c4e:
    if (r4 == 0) goto L08275c82;
L08275c50:
    r3 = 0x08275D15u;
    r0 = 0x1000FFFAu;
    r2 = 0x000001F4u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08282cb4(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r3 = r0;
    r1 = 0x0604BFE6u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L08275c6e:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08275c4e;
L08275c72:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25));
    if (r3 == 0) goto L08275c7e;
L08275c76:
    r0 = r5;
    r0 = ext_0827590c(r0, r1, r2, r3);
    r4 = (r4 | r0);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08275c7e:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    goto L08275c48;
L08275c82:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
