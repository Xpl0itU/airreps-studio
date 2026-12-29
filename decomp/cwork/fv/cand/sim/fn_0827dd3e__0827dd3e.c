/*
 * fn_0827dd3e — S865 CM4 image, flash 0x0827DD3E, 58 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0827dd3e  push {r4, r5, r6, lr}
 *   0x0827dd40  ldrb.w r6, [r0, #0x57]
 *   0x0827dd44  mov r5, r0
 *   0x0827dd46  ldr r4, [r5, #0x2c]
 *   0x0827dd48  cbnz r4, #0x827dd4c
 *   0x0827dd4a  pop {r4, r5, r6, pc}
 *   0x0827dd4c  ldrh r3, [r4, #6]
 *   0x0827dd4e  adds r2, r4, r3
 *   0x0827dd50  ldrb r3, [r4, r3]
 *   0x0827dd52  ubfx r3, r3, #1, #6
 *   0x0827dd56  cmp r6, r3
 *   0x0827dd58  bne #0x827dd4a
 *   0x0827dd5a  ldr r3, [r4]
 *   0x0827dd5c  str r3, [r5, #0x2c]
 *   0x0827dd5e  mov r1, r4
 *   0x0827dd60  mov r0, r5
 *   0x0827dd62  adds r6, #1
 *   0x0827dd64  bl #0x827d914
 *   0x0827dd68  and r6, r6, #0x3f
 *   0x0827dd6c  mov r0, r4
 *   0x0827dd6e  bl #0x826be5c
 *   0x0827dd72  strb.w r6, [r5, #0x57]
 *   0x0827dd76  b #0x827dd46
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826be5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827d914(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827dd3e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827dd3e;
L0827dd3e:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 87));
    r5 = r0;
L0827dd46:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44));
    if (r4 != 0) goto L0827dd4c;
L0827dd4a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827dd4c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r3 = (r3 >> 1) & 0x0000003Fu;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827dd4a;
L0827dd5a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = (uint32_t)r3;
    r1 = r4;
    r0 = r5;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_0827d914(r0, r1, r2, r3);
    r6 = (r6 & 0x0000003Fu);
    r0 = r4;
    r0 = ext_0826be5c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 87)) = (uint8_t)r6;
    goto L0827dd46;
    return r0;
}
