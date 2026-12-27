/*
 * fn_082ac40e — S865 CM4 image, flash 0x082AC40E, 1110 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac40e  mov r0, r4
 *   0x082ac410  pop.w {r3, r4, r5, lr}
 *   0x082ac414  b.w #0x82ac830
 *   0x082ac830  push {r3, r4, r5, lr}
 *   0x082ac832  movs r1, #1
 *   0x082ac834  mov r5, r0
 *   0x082ac836  movw r0, #0xfc09
 *   0x082ac83a  bl #0x82abdb2
 *   0x082ac83e  mov r4, r0
 *   0x082ac840  cbz r0, #0x82ac860
 *   0x082ac842  bl #0x82ac82c
 *   0x082ac846  mov r2, r0
 *   0x082ac848  cbnz r0, #0x82ac850
 *   0x082ac84a  ldr r1, [pc, #0x18]
 *   0x082ac84c  bl #0x81fd344
 *   0x082ac850  mov r0, r5
 *   0x082ac852  bl #0x8309150
 *   0x082ac856  mov r0, r4
 *   0x082ac858  bl #0x82abc2c
 *   0x082ac85c  movs r0, #0
 *   0x082ac85e  pop {r3, r4, r5, pc}
 *   0x082ac860  movs r0, #1
 *   0x082ac862  b #0x82ac85e
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ac82c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ac40e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac40e;
L082ac40e:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082ac830;
L082ac830:
    *(uint32_t *)(_frame + 1024) = r3;
    *(uint32_t *)(_frame + 1028) = r4;
    *(uint32_t *)(_frame + 1032) = r5;
    *(uint32_t *)(_frame + 1036) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0xFC09u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ac860;
L082ac842:
    r0 = ext_082ac82c(r0, r1, r2, r3);
    r2 = r0;
    if (r0 != 0) goto L082ac850;
L082ac84a:
    r1 = 0x060C5A48u;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082ac850:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac85e:
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    return r0;
L082ac860:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac85e;
    return r0;
}
