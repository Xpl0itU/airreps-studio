/*
 * func_082709d4 — S865 CM4 image, flash 0x082709D4, 52 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082709d4  push {r3, r4, r5, lr}
 *   0x082709d6  mov r5, r1
 *   0x082709d8  mov r4, r0
 *   0x082709da  cbz r0, #0x82709de
 *   0x082709dc  cbnz r1, #0x82709ec
 *   0x082709de  ldr r2, [pc, #0x28]
 *   0x082709e0  movs r3, #0x5b
 *   0x082709e2  add.w r1, r2, #0x4c
 *   0x082709e6  movs r0, #0
 *   0x082709e8  bl #0x81fc7fc
 *   0x082709ec  mov r0, r5
 *   0x082709ee  bl #0x82706c4
 *   0x082709f2  mov r1, r0
 *   0x082709f4  cbz r0, #0x8270a04
 *   0x082709f6  ldrh r3, [r0, #0x24]
 *   0x082709f8  strh r3, [r4, #0xa]
 *   0x082709fa  mov r0, r4
 *   0x082709fc  pop.w {r3, r4, r5, lr}
 *   0x08270a00  b.w #0x827c944
 *   0x08270a04  ldr r0, [pc, #4]
 *   0x08270a06  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082706c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082709d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082709d4;
L082709d4:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    if (r0 == 0) goto L082709de;
L082709dc:
    if (r1 != 0) goto L082709ec;
L082709de:
    r2 = 0x060D5338u;
    r3 = 0x0000005Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082709ec:
    r0 = r5;
    r0 = ext_082706c4(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L08270a04;
L082709f6:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r3;
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08270a04:
    r0 = 0x03FFFFF1u;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
