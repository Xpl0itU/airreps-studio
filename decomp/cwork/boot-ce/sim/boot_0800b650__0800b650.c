/*
 * boot_0800b650 — boot region, flash 0x0800B650, 52 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800b650  push {r4, r5, r6, lr}
 *   0x0800b652  mov r4, r0
 *   0x0800b654  ldrh.w r0, [r0, #0xc6]
 *   0x0800b658  ldr r6, [pc, #0x20]
 *   0x0800b65a  mov r5, r1
 *   0x0800b65c  bl #0x800b634
 *   0x0800b660  ldr r3, [pc, #0x1c]
 *   0x0800b662  str r5, [r6]
 *   0x0800b664  movs r2, #1
 *   0x0800b666  str r2, [r3, #0x10]
 *   0x0800b668  str r2, [r3, #0x14]
 *   0x0800b66a  ldrh.w r0, [r4, #0xc6]
 *   0x0800b66e  bl #0x800b5e8
 *   0x0800b672  ldr r0, [r6]
 *   0x0800b674  ubfx r0, r0, #8, #8
 *   0x0800b678  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800b650"), used))
uint32_t boot_0800b650(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800b650;
L0800b650:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r0 + 198));
    r6 = 0xA0070800u;
    r5 = r1;
    r0 = ext_0800b634(r0, r1, r2, r3);
    r3 = 0xA0070000u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r2;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r2;
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r0 = ext_0800b5e8(r0, r1, r2, r3);
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = (r0 >> 8) & 0x000000FFu;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
