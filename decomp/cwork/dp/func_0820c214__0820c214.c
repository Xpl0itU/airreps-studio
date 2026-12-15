/*
 * func_0820c214 — S865 CM4 image, flash 0x0820C214, 26 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820c214  push {r4}
 *   0x0820c216  cbz r0, #0x820c224
 *   0x0820c218  cbz r1, #0x820c224
 *   0x0820c21a  cbz r2, #0x820c224
 *   0x0820c21c  ldr r4, [sp], #4
 *   0x0820c220  b.w #0x83056a8
 *   0x0820c224  mov.w r0, #-1
 *   0x0820c228  ldr r4, [sp], #4
 *   0x0820c22c  bx lr
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0820c214(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820c214;
L0820c214:
    *(uint32_t *)(_frame + 1020) = r4;
    if (r0 == 0) goto L0820c224;
L0820c218:
    if (r1 == 0) goto L0820c224;
L0820c21a:
    if (r2 == 0) goto L0820c224;
L0820c21c:
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
L0820c224:
    r0 = 0xFFFFFFFFu;
    r4 = *(volatile uint32_t *)((_frame + 1020));
    return r0;
    return r0;
}
