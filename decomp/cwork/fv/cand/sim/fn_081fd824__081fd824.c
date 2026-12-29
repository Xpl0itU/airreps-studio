/*
 * fn_081fd824 — S865 CM4 image, flash 0x081FD824, 34 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081fd824  push {r4, r5, r6, lr}
 *   0x081fd826  ldr r5, [pc, #0x20]
 *   0x081fd828  mov r4, r0
 *   0x081fd82a  movs r0, #0xc
 *   0x081fd82c  ldr r6, [r5, #0x5c]
 *   0x081fd82e  bl #0x81fd598
 *   0x081fd832  ldrb.w r3, [r5, #0x58]
 *   0x081fd836  cbz r3, #0x81fd842
 *   0x081fd838  mov r0, r4
 *   0x081fd83a  mov r3, r6
 *   0x081fd83c  pop.w {r4, r5, r6, lr}
 *   0x081fd840  bx r3
 *   0x081fd842  ldr r0, [pc, #8]
 *   0x081fd844  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd598(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fd824(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fd824;
L081fd824:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14231E0Cu;
    r4 = r0;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 92));
    r0 = ext_081fd598(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 88));
    if (r3 == 0) goto L081fd842;
L081fd838:
    r0 = r4;
    r3 = r6;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fd842:
    r0 = 0x03FFFFF1u;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
