/*
 * fn_082ac36e — S865 CM4 image, flash 0x082AC36E, 7856 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac36e  mov r0, r4
 *   0x082ac370  pop.w {r3, r4, r5, lr}
 *   0x082ac374  b.w #0x82ae1e4
 *   0x082ae1e4  push {r4, r5, r6, lr}
 *   0x082ae1e6  movs r1, #1
 *   0x082ae1e8  ldrh r6, [r0]
 *   0x082ae1ea  mov r4, r0
 *   0x082ae1ec  movw r0, #0xfdcc
 *   0x082ae1f0  bl #0x82abdb2
 *   0x082ae1f4  mov r5, r0
 *   0x082ae1f6  cbz r0, #0x82ae21a
 *   0x082ae1f8  add r6, r4
 *   0x082ae1fa  ldr r2, [pc, #0x24]
 *   0x082ae1fc  ldrb r3, [r6, #3]
 *   0x082ae1fe  strb r3, [r2]
 *   0x082ae200  ldr r1, [pc, #0x20]
 *   0x082ae202  movs r2, #1
 *   0x082ae204  movs r0, #0
 *   0x082ae206  bl #0x81fd344
 *   0x082ae20a  mov r0, r4
 *   0x082ae20c  bl #0x8309150
 *   0x082ae210  mov r0, r5
 *   0x082ae212  bl #0x82abc2c
 *   0x082ae216  movs r0, #0
 *   0x082ae218  pop {r4, r5, r6, pc}
 *   0x082ae21a  movs r0, #1
 *   0x082ae21c  b #0x82ae218
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ac36e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac36e;
L082ac36e:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082ae1e4;
L082ae1e4:
    *(uint32_t *)(_frame + 1024) = r4;
    *(uint32_t *)(_frame + 1028) = r5;
    *(uint32_t *)(_frame + 1032) = r6;
    *(uint32_t *)(_frame + 1036) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r0;
    r0 = 0xFDCCu;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082ae21a;
L082ae1f8:
    r6 = r6 + r4;
    r2 = 0x14245EB5u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r1 = 0x060C612Fu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ae218:
    r4 = *(uint32_t *)(_frame + 1024);
    r5 = *(uint32_t *)(_frame + 1028);
    r6 = *(uint32_t *)(_frame + 1032);
    return r0;
L082ae21a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ae218;
    return r0;
}
