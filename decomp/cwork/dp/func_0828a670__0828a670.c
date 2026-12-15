/*
 * func_0828a670 — S865 CM4 image, flash 0x0828A670, 62 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828a670  strb.w r3, [r5, #0x3b]
 *   0x0828a674  strd r3, r3, [sp, #0x44]
 *   0x0828a678  str r3, [sp, #0x24]
 *   0x0828a67a  ldrb r3, [r7, #8]
 *   0x0828a67c  strb.w r3, [r5, #0x3a]
 *   0x0828a680  add r2, sp, #0x24
 *   0x0828a682  movs r1, #0x41
 *   0x0828a684  mov r0, r5
 *   0x0828a686  bl #0x828c988
 *   0x0828a68a  mov r0, r5
 *   0x0828a68c  bl #0x828ca04
 *   0x0828a690  cmp r0, #0xe
 *   0x0828a692  bne.w #0x828a434
 *   0x0828a696  ldr r0, [pc, #0xa8]
 *   0x0828a698  str r0, [sp, #0x44]
 *   0x0828a69a  bl #0x81cb184
 *   0x0828a69e  add r2, sp, #0x44
 *   0x0828a6a0  strh.w r0, [sp, #0x48]
 *   0x0828a6a4  movs r1, #0x40
 *   0x0828a6a6  mov r0, r5
 *   0x0828a6a8  bl #0x828c988
 *   0x0828a6ac  b #0x828a434
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828ca04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828a670(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828a670;
L0828a670:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 59)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 1092)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1092)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 1060)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 58)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000024u;
    r1 = 0x00000041u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0828ca04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Eu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) return r0;
L0828a696:
    r0 = 0x0832D717u;
    *(volatile uint32_t *)((_frame + 1092)) = (uint32_t)r0;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 1024) + 0x00000044u;
    *(volatile uint16_t *)((_frame + 1096)) = (uint16_t)r0;
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828c988(r0, r1, r2, r3);
    return r0;
    return r0;
}
