/*
 * func_0827ca40 — S865 CM4 image, flash 0x0827CA40, 84 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827ca40  push {r4, lr}
 *   0x0827ca42  mov r4, r0
 *   0x0827ca44  ldr r0, [r0]
 *   0x0827ca46  cbnz r0, #0x827ca54
 *   0x0827ca48  ldr r2, [pc, #0x48]
 *   0x0827ca4a  movs r3, #0x81
 *   0x0827ca4c  add.w r1, r2, #0x4e
 *   0x0827ca50  bl #0x81fc7fc
 *   0x0827ca54  ldr r0, [r4]
 *   0x0827ca56  bl #0x827a170
 *   0x0827ca5a  cbnz r0, #0x827ca6c
 *   0x0827ca5c  ldr r2, [pc, #0x38]
 *   0x0827ca5e  movs r3, #0x85
 *   0x0827ca60  add.w r1, r2, #0x4e
 *   0x0827ca64  pop.w {r4, lr}
 *   0x0827ca68  b.w #0x81fc7fc
 *   0x0827ca6c  ldrb r3, [r0]
 *   0x0827ca6e  cmp r3, #2
 *   0x0827ca70  bhi #0x827ca88
 *   0x0827ca72  ldr r3, [r4]
 *   0x0827ca74  ldr r0, [r3, #0xc]
 *   0x0827ca76  cbz r0, #0x827ca82
 *   0x0827ca78  pop.w {r4, lr}
 *   0x0827ca7c  mov r0, r3
 *   0x0827ca7e  b.w #0x8279ea2
 *   0x0827ca82  ldr r2, [pc, #0x18]
 *   0x0827ca84  movs r3, #0x90
 *   0x0827ca86  b #0x827ca60
 *   0x0827ca88  ldr r2, [pc, #0x14]
 *   0x0827ca8a  movs r3, #0x93
 *   0x0827ca8c  add.w r1, r2, #0x4e
 *   0x0827ca90  movs r0, #0
 *   0x0827ca92  b #0x827ca64
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827ca40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827ca40;
L0827ca40:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r0 != 0) goto L0827ca54;
L0827ca48:
    r2 = 0x060DB687u;
    r3 = 0x00000081u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827ca54:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_0827a170(r0, r1, r2, r3);
    if (r0 != 0) goto L0827ca6c;
L0827ca5c:
    r2 = 0x060DB6FEu;
    r3 = 0x00000085u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827ca60:
    r1 = r2 + 0x0000004Eu;
L0827ca64:
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081fc7fc(r0, r1, r2, r3);
L0827ca6c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0827ca88;
L0827ca72:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    if (r0 == 0) goto L0827ca82;
L0827ca78:
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r0 = r3;
    return r0;
L0827ca82:
    r2 = 0x060DB76Fu;
    r3 = 0x00000090u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827ca60;
L0827ca88:
    r2 = 0x060DB7D9u;
    r3 = 0x00000093u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Eu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827ca64;
    return r0;
}
