/*
 * func_0828d7dc — S865 CM4 image, flash 0x0828D7DC, 36 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828d7dc  push {r4, lr}
 *   0x0828d7de  mov r3, r0
 *   0x0828d7e0  mov r4, r0
 *   0x0828d7e2  ldr r1, [pc, #0x1c]
 *   0x0828d7e4  ldr r0, [pc, #0x1c]
 *   0x0828d7e6  movs r2, #1
 *   0x0828d7e8  bl #0x81fc310
 *   0x0828d7ec  cbz r4, #0x828d7fe
 *   0x0828d7ee  mov r1, r4
 *   0x0828d7f0  ldr r2, [pc, #0x14]
 *   0x0828d7f2  pop.w {r4, lr}
 *   0x0828d7f6  movs r3, #0x5f
 *   0x0828d7f8  movs r0, #7
 *   0x0828d7fa  b.w #0x828298c
 *   0x0828d7fe  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828d7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828d7dc;
L0828d7dc:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r4 = r0;
    r1 = 0x06036496u;
    r0 = 0x0830F7CEu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    if (r4 == 0) goto L0828d7fe;
L0828d7ee:
    r1 = r4;
    r2 = 0x0832DDF0u;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r3 = 0x0000005Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L0828d7fe:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
