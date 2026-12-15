/*
 * func_081fa608 — S865 CM4 image, flash 0x081FA608, 96 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fa608  push {r0, r1, r2, r4, r5, lr}
 *   0x081fa60a  ldr r5, [pc, #0x5c]
 *   0x081fa60c  mov r0, r5
 *   0x081fa60e  bl #0x81fafec
 *   0x081fa612  mov r4, r0
 *   0x081fa614  cbnz r0, #0x81fa644
 *   0x081fa616  ldr r3, [r5, #0x20]
 *   0x081fa618  str r3, [sp]
 *   0x081fa61a  movs r2, #2
 *   0x081fa61c  ldr r3, [r5, #0x1c]
 *   0x081fa61e  ldr r1, [pc, #0x4c]
 *   0x081fa620  ldr r0, [pc, #0x4c]
 *   0x081fa622  bl #0x8309260
 *   0x081fa626  ldrd r2, r3, [r5, #0x1c]
 *   0x081fa62a  orrs r3, r2
 *   0x081fa62c  beq #0x81fa64a
 *   0x081fa62e  ldr r0, [pc, #0x44]
 *   0x081fa630  add.w r1, r5, #0x24
 *   0x081fa634  movw r2, #0x1388
 *   0x081fa638  bl #0x81fa320
 *   0x081fa63c  mov r1, r4
 *   0x081fa63e  movs r0, #1
 *   0x081fa640  bl #0x81fa0c8
 *   0x081fa644  mov r0, r4
 *   0x081fa646  add sp, #0xc
 *   0x081fa648  pop {r4, r5, pc}
 *   0x081fa64a  mov r1, r4
 *   0x081fa64c  movs r0, #1
 *   0x081fa64e  bl #0x81fa0c8
 *   0x081fa652  bl #0x81fa390
 *   0x081fa656  mov r4, r0
 *   0x081fa658  cmp r0, #0
 *   0x081fa65a  beq #0x81fa644
 *   0x081fa65c  ldr r3, [pc, #0x18]
 *   0x081fa65e  cmp r0, r3
 *   0x081fa660  beq #0x81fa644
 *   0x081fa662  bl #0x81fa404
 *   0x081fa666  b #0x81fa644
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa0c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa320(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fafec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_081fa608(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fa608;
L081fa608:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x142318B0u;
    r0 = r5;
    r0 = ext_081fafec(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L081fa644;
L081fa616:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 32));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r1 = 0x0602715Fu;
    r0 = 0x08338D4Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28)) + 4);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa64a;
L081fa62e:
    r0 = 0x0830F625u;
    r1 = r5 + 0x00000024u;
    r2 = 0x1388u;
    r0 = ext_081fa320(r0, r1, r2, r3);
    r1 = r4;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa0c8(r0, r1, r2, r3);
L081fa644:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L081fa64a:
    r1 = r4;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa0c8(r0, r1, r2, r3);
    r0 = ext_081fa390(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa644;
L081fa65c:
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fa644;
L081fa662:
    r0 = ext_081fa404(r0, r1, r2, r3);
    goto L081fa644;
    return r0;
}
