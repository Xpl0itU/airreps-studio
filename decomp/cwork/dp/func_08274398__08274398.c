/*
 * func_08274398 — S865 CM4 image, flash 0x08274398, 38 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08274398  push {r3, r4, r5, lr}
 *   0x0827439a  ldr r5, [pc, #0x24]
 *   0x0827439c  mov r4, r0
 *   0x0827439e  ldr r1, [r4]
 *   0x082743a0  cbnz r1, #0x82743ac
 *   0x082743a2  strb r1, [r4]
 *   0x082743a4  strb r1, [r4, #1]
 *   0x082743a6  strb r1, [r4, #2]
 *   0x082743a8  strb r1, [r4, #3]
 *   0x082743aa  pop {r3, r4, r5, pc}
 *   0x082743ac  ldr r3, [r1]
 *   0x082743ae  str r3, [r4]
 *   0x082743b0  mov r2, r5
 *   0x082743b2  movw r3, #0x29b
 *   0x082743b6  movs r0, #0
 *   0x082743b8  bl #0x82824b0
 *   0x082743bc  b #0x827439e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08274398(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08274398;
L08274398:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x0832C508u;
    r4 = r0;
L0827439e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r1 != 0) goto L082743ac;
L082743a2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r1;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082743ac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r2 = r5;
    r3 = 0x029Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0827439e;
    return r0;
}
