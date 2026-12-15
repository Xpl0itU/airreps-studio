/*
 * func_0826bbec — S865 CM4 image, flash 0x0826BBEC, 82 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826bbec  push {r3, r4, r5, lr}
 *   0x0826bbee  mov r1, r0
 *   0x0826bbf0  movs r2, #0
 *   0x0826bbf2  mov r4, r0
 *   0x0826bbf4  ldr r0, [pc, #0x48]
 *   0x0826bbf6  bl #0x8281ea4
 *   0x0826bbfa  bl #0x829688c
 *   0x0826bbfe  bl #0x829728c
 *   0x0826bc02  cbz r0, #0x826bc38
 *   0x0826bc04  ldr r3, [pc, #0x3c]
 *   0x0826bc06  ldr r5, [r3]
 *   0x0826bc08  adds r5, #0x24
 *   0x0826bc0a  adds r4, #0xc
 *   0x0826bc0c  ldr r1, [pc, #0x38]
 *   0x0826bc0e  mov r2, r4
 *   0x0826bc10  mov r0, r5
 *   0x0826bc12  bl #0x8281ef2
 *   0x0826bc16  cbz r0, #0x826bc28
 *   0x0826bc18  ldr r2, [pc, #0x30]
 *   0x0826bc1a  movw r3, #0x252
 *   0x0826bc1e  add.w r1, r2, #0x46
 *   0x0826bc22  movs r0, #0
 *   0x0826bc24  bl #0x81fc7fc
 *   0x0826bc28  movs r2, #0
 *   0x0826bc2a  mov r1, r4
 *   0x0826bc2c  mov r0, r5
 *   0x0826bc2e  bl #0x8281ea4
 *   0x0826bc32  bl #0x82968cc
 *   0x0826bc36  pop {r3, r4, r5, pc}
 *   0x0826bc38  ldr r3, [pc, #0x14]
 *   0x0826bc3a  ldr r5, [r3]
 *   0x0826bc3c  b #0x826bc0a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829728c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0826bbec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826bbec;
L0826bbec:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r0 = 0x14241548u;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_0829688c(r0, r1, r2, r3);
    r0 = ext_0829728c(r0, r1, r2, r3);
    if (r0 == 0) goto L0826bc38;
L0826bc04:
    r3 = 0x142416FCu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r5) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L0826bc0a:
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r1 = 0x0826B9CDu;
    r2 = r4;
    r0 = r5;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    if (r0 == 0) goto L0826bc28;
L0826bc18:
    r2 = 0x060D3B53u;
    r3 = 0x0252u;
    r1 = r2 + 0x00000046u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826bc28:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r5;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_082968cc(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826bc38:
    r3 = 0x14241898u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    goto L0826bc0a;
    return r0;
}
