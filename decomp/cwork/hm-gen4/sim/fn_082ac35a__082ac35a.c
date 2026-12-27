/*
 * fn_082ac35a — S865 CM4 image, flash 0x082AC35A, 7620 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac35a  mov r0, r4
 *   0x082ac35c  pop.w {r3, r4, r5, lr}
 *   0x082ac360  b.w #0x82ae0f8
 *   0x082ae0f8  push {r3, r4, r5, lr}
 *   0x082ae0fa  movs r1, #1
 *   0x082ae0fc  mov r5, r0
 *   0x082ae0fe  movw r0, #0xfdc6
 *   0x082ae102  bl #0x82abdb2
 *   0x082ae106  mov r4, r0
 *   0x082ae108  cbz r0, #0x82ae11a
 *   0x082ae10a  mov r0, r5
 *   0x082ae10c  bl #0x8309150
 *   0x082ae110  mov r0, r4
 *   0x082ae112  bl #0x82abc2c
 *   0x082ae116  movs r0, #0
 *   0x082ae118  pop {r3, r4, r5, pc}
 *   0x082ae11a  movs r0, #1
 *   0x082ae11c  b #0x82ae118
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ac35a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac35a;
L082ac35a:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082ae0f8;
L082ae0f8:
    *(uint32_t *)(_frame + 1024) = r3;
    *(uint32_t *)(_frame + 1028) = r4;
    *(uint32_t *)(_frame + 1032) = r5;
    *(uint32_t *)(_frame + 1036) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = 0xFDC6u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ae11a;
L082ae10a:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae118:
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    return r0;
L082ae11a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae118;
    return r0;
}
