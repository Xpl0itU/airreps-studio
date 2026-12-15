/*
 * func_0827161c — S865 CM4 image, flash 0x0827161C, 92 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827161c  push {r4, lr}
 *   0x0827161e  mov r4, r0
 *   0x08271620  cbz r0, #0x8271676
 *   0x08271622  ldr r1, [r0, #0x64]
 *   0x08271624  cbz r1, #0x8271634
 *   0x08271626  ldr r2, [pc, #0x50]
 *   0x08271628  mov.w r3, #0x170
 *   0x0827162c  subs r1, #0x13
 *   0x0827162e  movs r0, #1
 *   0x08271630  bl #0x82824b0
 *   0x08271634  mov r0, r4
 *   0x08271636  bl #0x8279c4c
 *   0x0827163a  movs r1, #1
 *   0x0827163c  add.w r0, r4, #0xc
 *   0x08271640  bl #0x826bd08
 *   0x08271644  mov r0, r4
 *   0x08271646  bl #0x828170c
 *   0x0827164a  mov r0, r4
 *   0x0827164c  bl #0x8287cb0
 *   0x08271650  ldr r1, [r4, #0x68]
 *   0x08271652  cbz r1, #0x8271664
 *   0x08271654  mov.w r3, #0x17a
 *   0x08271658  ldr r2, [pc, #0x1c]
 *   0x0827165a  movs r0, #0
 *   0x0827165c  bl #0x82824b0
 *   0x08271660  movs r3, #0
 *   0x08271662  str r3, [r4, #0x68]
 *   0x08271664  mov r1, r4
 *   0x08271666  ldr r2, [pc, #0x10]
 *   0x08271668  pop.w {r4, lr}
 *   0x0827166c  movw r3, #0x17d
 *   0x08271670  movs r0, #1
 *   0x08271672  b.w #0x828298c
 *   0x08271676  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826bd08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279c4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828170c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08287cb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827161c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827161c;
L0827161c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L08271676;
L08271622:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 100));
    if (r1 == 0) goto L08271634;
L08271626:
    r2 = 0x0832C346u;
    r3 = 0x00000170u;
    { int64_t _d = (int64_t)(r1) - (0x00000013u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000013u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
L08271634:
    r0 = r4;
    r0 = ext_08279c4c(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000000Cu;
    r0 = ext_0826bd08(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0828170c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08287cb0(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    if (r1 == 0) goto L08271664;
L08271654:
    r3 = 0x0000017Au;
    r2 = 0x0832C346u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 104)) = (uint32_t)r3;
L08271664:
    r1 = r4;
    r2 = 0x0832C346u;
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r3 = 0x017Du;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L08271676:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
