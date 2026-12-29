/*
 * fn_0828f1a8 — S865 CM4 image, flash 0x0828F1A8, 80 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0828f1a8  push {r4, r5, r6, lr}
 *   0x0828f1aa  ldr r4, [pc, #0x4c]
 *   0x0828f1ac  ldr r1, [pc, #0x4c]
 *   0x0828f1ae  ldr r3, [r4, #4]
 *   0x0828f1b0  ldr r0, [pc, #0x4c]
 *   0x0828f1b2  ldr r6, [pc, #0x50]
 *   0x0828f1b4  movs r2, #1
 *   0x0828f1b6  bl #0x81fc310
 *   0x0828f1ba  ldr r0, [r4, #4]
 *   0x0828f1bc  cbnz r0, #0x828f1cc
 *   0x0828f1be  mov r1, r0
 *   0x0828f1c0  pop.w {r4, r5, r6, lr}
 *   0x0828f1c4  ldr r0, [pc, #0x30]
 *   0x0828f1c6  movs r2, #0x10
 *   0x0828f1c8  b.w #0x828380c
 *   0x0828f1cc  movs r1, #0
 *   0x0828f1ce  bl #0x8281eba
 *   0x0828f1d2  mov r5, r0
 *   0x0828f1d4  cbz r0, #0x828f1e6
 *   0x0828f1d6  mov r1, r0
 *   0x0828f1d8  movw r3, #0x66c
 *   0x0828f1dc  mov r2, r6
 *   0x0828f1de  movs r0, #6
 *   0x0828f1e0  bl #0x828298c
 *   0x0828f1e4  b #0x828f1ba
 *   0x0828f1e6  ldr r1, [r4, #4]
 *   0x0828f1e8  movw r3, #0x66e
 *   0x0828f1ec  mov r2, r6
 *   0x0828f1ee  movs r0, #6
 *   0x0828f1f0  bl #0x828298c
 *   0x0828f1f4  str r5, [r4, #4]
 *   0x0828f1f6  b #0x828f1ba
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0828f1a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828f1a8;
L0828f1a8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241904u;
    r1 = 0x06035299u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = 0x0830F7D5u;
    r6 = 0x0832DEE7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L0828f1ba:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r0 != 0) goto L0828f1cc;
L0828f1be:
    r1 = r0;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = 0x14241904u;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L0828f1cc:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281eba(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L0828f1e6;
L0828f1d6:
    r1 = r0;
    r3 = 0x066Cu;
    r2 = r6;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    goto L0828f1ba;
L0828f1e6:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = 0x066Eu;
    r2 = r6;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r5;
    goto L0828f1ba;
    return r0;
}
