/*
 * fn_082c2f50 — S865 CM4 image, flash 0x082C2F50, 42 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082c2f50  push {r3, r4, r5, lr}
 *   0x082c2f52  ldr r4, [pc, #0x28]
 *   0x082c2f54  ldrb r3, [r4, #8]
 *   0x082c2f56  cmp r3, #2
 *   0x082c2f58  mov r5, r0
 *   0x082c2f5a  bne #0x82c2f72
 *   0x082c2f5c  movs r2, #1
 *   0x082c2f5e  mov r1, r2
 *   0x082c2f60  movs r0, #0xff
 *   0x082c2f62  bl #0x829b58a
 *   0x082c2f66  cbz r0, #0x82c2f76
 *   0x082c2f68  movs r3, #3
 *   0x082c2f6a  strb r5, [r4, #3]
 *   0x082c2f6c  strb r3, [r4, #8]
 *   0x082c2f6e  movs r0, #0
 *   0x082c2f70  pop {r3, r4, r5, pc}
 *   0x082c2f72  movs r0, #2
 *   0x082c2f74  b #0x82c2f70
 *   0x082c2f76  movs r0, #1
 *   0x082c2f78  b #0x82c2f70
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b58a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082c2f50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c2f50;
L082c2f50:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14242EC8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L082c2f72;
L082c2f5c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b58a(r0, r1, r2, r3);
    if (r0 == 0) goto L082c2f76;
L082c2f68:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c2f70:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c2f72:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c2f70;
L082c2f76:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c2f70;
    return r0;
}
