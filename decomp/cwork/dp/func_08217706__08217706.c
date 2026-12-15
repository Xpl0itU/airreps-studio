/*
 * func_08217706 — S865 CM4 image, flash 0x08217706, 50 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08217706  push {r4, lr}
 *   0x08217708  mov r4, r0
 *   0x0821770a  bl #0x820e51c
 *   0x0821770e  bl #0x82186b0
 *   0x08217712  ldr r1, [r0, #4]
 *   0x08217714  cbnz r1, #0x821771e
 *   0x08217716  mov r0, r1
 *   0x08217718  bl #0x82174a8
 *   0x0821771c  mov r1, r0
 *   0x0821771e  ldr r0, [r1, #0x68]
 *   0x08217720  cbnz r4, #0x8217732
 *   0x08217722  mov r2, r4
 *   0x08217724  movs r1, #0x41
 *   0x08217726  bl #0x8291c90
 *   0x0821772a  pop.w {r4, lr}
 *   0x0821772e  b.w #0x820e520
 *   0x08217732  movs r2, #0
 *   0x08217734  movs r1, #0x42
 *   0x08217736  b #0x8217726
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e51c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082174a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291c90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08217706(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08217706;
L08217706:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_0820e51c(r0, r1, r2, r3);
    r0 = ext_082186b0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    if (r1 != 0) goto L0821771e;
L08217716:
    r0 = r1;
    r0 = ext_082174a8(r0, r1, r2, r3);
    r1 = r0;
L0821771e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 104));
    if (r4 != 0) goto L08217732;
L08217722:
    r2 = r4;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08217726:
    r0 = ext_08291c90(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08217732:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000042u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08217726;
    return r0;
}
