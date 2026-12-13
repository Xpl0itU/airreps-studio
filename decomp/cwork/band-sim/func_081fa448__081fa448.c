/*
 * func_081fa448 — S865 CM4 image, flash 0x081FA448, 38 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x081fa448  push {r3, r4, r5, lr}
 *   0x081fa44a  ldr r4, [pc, #0x24]
 *   0x081fa44c  ldrb r3, [r4, #6]
 *   0x081fa44e  cmp r3, #0x40
 *   0x081fa450  mov r5, r0
 *   0x081fa452  bne #0x81fa468
 *   0x081fa454  bl #0x81fa404
 *   0x081fa458  cbnz r5, #0x81fa466
 *   0x081fa45a  ldrb r3, [r4, #6]
 *   0x081fa45c  cmp r3, #0x40
 *   0x081fa45e  ite eq
 *   0x081fa460  movs r3, #0x20
 *   0x081fa462  movs r3, #0x40
 *   0x081fa464  strb r3, [r4, #6]
 *   0x081fa466  pop {r3, r4, r5, pc}
 *   0x081fa468  bl #0x81fa1a8
 *   0x081fa46c  b #0x81fa458
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa1a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fa448(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    goto L081fa448;
L081fa448:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142318B0u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (!fZ) goto L081fa468;
L081fa454:
    r0 = ext_081fa404(r0, r1, r2, r3);
L081fa458:
    if (r5 != 0) goto L081fa466;
L081fa45a:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r3 = 0x00000020u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if (!_itfZ) {
        r3 = 0x00000040u;
        _res = r3;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
L081fa466:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fa468:
    r0 = ext_081fa1a8(r0, r1, r2, r3);
    goto L081fa458;
    return r0;
}
