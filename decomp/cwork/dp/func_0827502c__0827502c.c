/*
 * func_0827502c — S865 CM4 image, flash 0x0827502C, 44 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827502c  push {r4, lr}
 *   0x0827502e  mov r4, r0
 *   0x08275030  cbz r0, #0x8275056
 *   0x08275032  mov r1, r0
 *   0x08275034  ldr r0, [pc, #0x20]
 *   0x08275036  bl #0x8281a08
 *   0x0827503a  mov r1, r4
 *   0x0827503c  movs r0, #2
 *   0x0827503e  ldr r2, [pc, #0x1c]
 *   0x08275040  movw r3, #0x183
 *   0x08275044  bl #0x828298c
 *   0x08275048  add.w r0, r4, #8
 *   0x0827504c  movs r1, #2
 *   0x0827504e  pop.w {r4, lr}
 *   0x08275052  b.w #0x826bd08
 *   0x08275056  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827502c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827502c;
L0827502c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L08275056;
L08275032:
    r1 = r0;
    r0 = 0x14241688u;
    r0 = ext_08281a08(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832C5BFu;
    r3 = 0x0183u;
    r0 = ext_0828298c(r0, r1, r2, r3);
    r0 = r4 + 0x00000008u;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08275056:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
