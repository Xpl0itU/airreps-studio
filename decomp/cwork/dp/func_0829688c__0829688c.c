/*
 * func_0829688c — S865 CM4 image, flash 0x0829688C, 52 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0829688c  push {r4, lr}
 *   0x0829688e  bl #0x82977d4
 *   0x08296892  cbz r0, #0x82968a4
 *   0x08296894  bl #0x82977e4
 *   0x08296898  cbz r0, #0x82968a4
 *   0x0829689a  pop.w {r4, lr}
 *   0x0829689e  ldr r0, [pc, #0x20]
 *   0x082968a0  b.w #0x81fc7c0
 *   0x082968a4  ldr r4, [pc, #0x1c]
 *   0x082968a6  ldr r0, [r4]
 *   0x082968a8  cbnz r0, #0x82968b6
 *   0x082968aa  ldr r2, [pc, #0x1c]
 *   0x082968ac  movs r3, #0x80
 *   0x082968ae  add.w r1, r2, #0x4f
 *   0x082968b2  bl #0x81fc7fc
 *   0x082968b6  ldr r0, [r4]
 *   0x082968b8  pop.w {r4, lr}
 *   0x082968bc  b.w #0x81fc626
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082977d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082977e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0829688c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829688c;
L0829688c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_082977d4(r0, r1, r2, r3);
    if (r0 == 0) goto L082968a4;
L08296894:
    r0 = ext_082977e4(r0, r1, r2, r3);
    if (r0 == 0) goto L082968a4;
L0829689a:
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = 0x142419E0u;
    return r0;
L082968a4:
    r4 = 0x142419D4u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 != 0) goto L082968b6;
L082968aa:
    r2 = 0x060E331Du;
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Fu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082968b6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
