/*
 * func_08267dd4 — S865 CM4 image, flash 0x08267DD4, 64 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08267dd4  push {r4, r5, r6, lr}
 *   0x08267dd6  mov r6, r0
 *   0x08267dd8  mov r5, r1
 *   0x08267dda  mov r4, r2
 *   0x08267ddc  bl #0x81e4f7a
 *   0x08267de0  cbnz r0, #0x8267dec
 *   0x08267de2  pop.w {r4, r5, r6, lr}
 *   0x08267de6  ldr r0, [pc, #0x2c]
 *   0x08267de8  b.w #0x826774c
 *   0x08267dec  mrs r3, primask
 *   0x08267df0  cpsid i
 *   0x08267df2  bl #0x81e55f2
 *   0x08267df6  ldr r2, [pc, #0x20]
 *   0x08267df8  ldr r3, [r2, #0x14]
 *   0x08267dfa  orr r3, r3, #8
 *   0x08267dfe  str r3, [r2, #0x14]
 *   0x08267e00  ldr r3, [pc, #0x18]
 *   0x08267e02  movs r2, #1
 *   0x08267e04  strd r2, r6, [r3]
 *   0x08267e08  strd r5, r4, [r3, #8]
 *   0x08267e0c  mvn r3, #0xe
 *   0x08267e10  str r2, [r3]
 *   0x08267e12  b #0x8267e12
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4f7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e55f2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08267dd4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08267dd4;
L08267dd4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r5 = r1;
    r4 = r2;
    r0 = ext_081e4f7a(r0, r1, r2, r3);
    if (r0 != 0) goto L08267dec;
L08267de2:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = 0x0832A1DEu;
    return r0;
L08267dec:
    r3 = 0; /* mrs primask: modelled 0 */
    /* cpsid (no observable effect in model) */
    r0 = ext_081e55f2(r0, r1, r2, r3);
    r2 = 0xE000ED00u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r3 = (r3 | 0x00000008u);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r3;
    r3 = 0x14240558u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3)) = r2;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4) = r6;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = r5;
    *(uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) + 4) = r4;
    r3 = ~0x0000000Eu;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
L08267e12:
    goto L08267e12;
    return r0;
}
