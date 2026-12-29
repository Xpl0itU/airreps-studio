/*
 * fn_081fd798 — S865 CM4 image, flash 0x081FD798, 44 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081fd798  push {r4, r5, r6, lr}
 *   0x081fd79a  ldr r4, [pc, #0x28]
 *   0x081fd79c  movs r0, #7
 *   0x081fd79e  ldr r5, [r4, #0x34]
 *   0x081fd7a0  bl #0x81fd598
 *   0x081fd7a4  ldrb.w r4, [r4, #0x30]
 *   0x081fd7a8  cbz r4, #0x81fd7b2
 *   0x081fd7aa  mov r3, r5
 *   0x081fd7ac  pop.w {r4, r5, r6, lr}
 *   0x081fd7b0  bx r3
 *   0x081fd7b2  ldr r1, [pc, #0x14]
 *   0x081fd7b4  movw r2, #0x167
 *   0x081fd7b8  add.w r0, r1, #0x4f
 *   0x081fd7bc  bl #0x8267e20
 *   0x081fd7c0  mov r0, r4
 *   0x081fd7c2  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fd798(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081fd798;
L081fd798:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14231E0Cu;
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r0 = ext_081fd598(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    if (r4 == 0) goto L081fd7b2;
L081fd7aa:
    r3 = r5;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fd7b2:
    r1 = 0x0605DB70u;
    r2 = 0x0167u;
    r0 = r1 + 0x0000004Fu;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
