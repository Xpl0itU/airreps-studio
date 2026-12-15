/*
 * func_08281af0 — S865 CM4 image, flash 0x08281AF0, 64 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08281af0  push {r4, r5, r6, lr}
 *   0x08281af2  add.w r5, r1, #0x13
 *   0x08281af6  ldr r2, [pc, #0x38]
 *   0x08281af8  movw r3, #0x14f
 *   0x08281afc  mov r1, r5
 *   0x08281afe  mov r6, r0
 *   0x08281b00  bl #0x82822e4
 *   0x08281b04  mov r4, r0
 *   0x08281b06  cbnz r0, #0x8281b26
 *   0x08281b08  cbnz r6, #0x8281b2c
 *   0x08281b0a  bl #0x82836ac
 *   0x08281b0e  cbz r0, #0x8281b2c
 *   0x08281b10  bl #0x826d85c
 *   0x08281b14  mov r0, r4
 *   0x08281b16  ldr r2, [pc, #0x18]
 *   0x08281b18  mov.w r3, #0x152
 *   0x08281b1c  mov r1, r5
 *   0x08281b1e  bl #0x82822e4
 *   0x08281b22  mov r4, r0
 *   0x08281b24  cbz r0, #0x8281b2c
 *   0x08281b26  add.w r0, r4, #0x13
 *   0x08281b2a  pop {r4, r5, r6, pc}
 *   0x08281b2c  movs r0, #0
 *   0x08281b2e  b #0x8281b2a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826d85c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082836ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08281af0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08281af0;
L08281af0:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1 + 0x00000013u;
    r2 = 0x0832D072u;
    r3 = 0x014Fu;
    r1 = r5;
    r6 = r0;
    r0 = ext_082822e4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08281b26;
L08281b08:
    if (r6 != 0) goto L08281b2c;
L08281b0a:
    r0 = ext_082836ac(r0, r1, r2, r3);
    if (r0 == 0) goto L08281b2c;
L08281b10:
    r0 = ext_0826d85c(r0, r1, r2, r3);
    r0 = r4;
    r2 = 0x0832D072u;
    r3 = 0x00000152u;
    r1 = r5;
    r0 = ext_082822e4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08281b2c;
L08281b26:
    r0 = r4 + 0x00000013u;
L08281b2a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08281b2c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08281b2a;
    return r0;
}
