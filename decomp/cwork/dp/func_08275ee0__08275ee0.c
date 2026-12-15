/*
 * func_08275ee0 — S865 CM4 image, flash 0x08275EE0, 52 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08275ee0  push {r4, lr}
 *   0x08275ee2  ldr r4, [pc, #0x30]
 *   0x08275ee4  ldrh.w r3, [r4, #0x178]
 *   0x08275ee8  cbz r3, #0x8275ef4
 *   0x08275eea  movs r1, #3
 *   0x08275eec  add.w r0, r4, #0x174
 *   0x08275ef0  bl #0x82755bc
 *   0x08275ef4  ldrh.w r3, [r4, #0x184]
 *   0x08275ef8  cbz r3, #0x8275f02
 *   0x08275efa  ldr r0, [pc, #0x1c]
 *   0x08275efc  movs r1, #3
 *   0x08275efe  bl #0x82755bc
 *   0x08275f02  ldr.w r3, [r4, #0x170]
 *   0x08275f06  cbnz r3, #0x8275f0a
 *   0x08275f08  pop {r4, pc}
 *   0x08275f0a  ldrh r0, [r3, #0x16]
 *   0x08275f0c  movs r1, #0x16
 *   0x08275f0e  bl #0x8275d80
 *   0x08275f12  b #0x8275f02
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082755bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275d80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08275ee0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08275ee0;
L08275ee0:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241518u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 376));
    if (r3 == 0) goto L08275ef4;
L08275eea:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000174u;
    r0 = ext_082755bc(r0, r1, r2, r3);
L08275ef4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 388));
    if (r3 == 0) goto L08275f02;
L08275efa:
    r0 = 0x14241698u;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082755bc(r0, r1, r2, r3);
L08275f02:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 368));
    if (r3 != 0) goto L08275f0a;
L08275f08:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08275f0a:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    r1 = 0x00000016u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08275d80(r0, r1, r2, r3);
    goto L08275f02;
    return r0;
}
