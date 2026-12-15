/*
 * func_08295124 — S865 CM4 image, flash 0x08295124, 48 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295124  push {r0, r1, r4, lr}
 *   0x08295126  ldrb r3, [r0, #0xc]
 *   0x08295128  mov r4, r1
 *   0x0829512a  cmp r3, r4
 *   0x0829512c  mov r1, r2
 *   0x0829512e  mov.w r3, #0
 *   0x08295132  beq #0x8295150
 *   0x08295134  strb r4, [r0, #0xc]
 *   0x08295136  str r0, [sp]
 *   0x08295138  mov r2, sp
 *   0x0829513a  ldr r0, [pc, #0x18]
 *   0x0829513c  strh.w r3, [sp, #5]
 *   0x08295140  strb.w r3, [sp, #7]
 *   0x08295144  strb.w r4, [sp, #4]
 *   0x08295148  bl #0x81fd558
 *   0x0829514c  add sp, #8
 *   0x0829514e  pop {r4, pc}
 *   0x08295150  mov r0, r3
 *   0x08295152  b #0x829514c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295124(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295124;
L08295124:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r4 = r1;
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r3 = 0x00000000u;
    if (fZ) goto L08295150;
L08295134:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12)) = (uint8_t)r4;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 1008);
    r0 = 0x50000006u;
    *(volatile uint16_t *)((_frame + 1013)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 1015)) = (uint8_t)r3;
    *(volatile uint8_t *)((_frame + 1012)) = (uint8_t)r4;
    r0 = ext_081fd558(r0, r1, r2, r3);
L0829514c:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295150:
    r0 = r3;
    goto L0829514c;
    return r0;
}
