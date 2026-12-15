/*
 * func_0827c848 — S865 CM4 image, flash 0x0827C848, 60 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827c848  push {r4, lr}
 *   0x0827c84a  mov r4, r1
 *   0x0827c84c  cbnz r0, #0x827c870
 *   0x0827c84e  ldrh r1, [r1, #8]
 *   0x0827c850  ldr r0, [r4]
 *   0x0827c852  bl #0x827a440
 *   0x0827c856  cbnz r0, #0x827c86c
 *   0x0827c858  ldr r1, [pc, #0x28]
 *   0x0827c85a  movw r2, #0x11f
 *   0x0827c85e  movs r0, #0x13
 *   0x0827c860  bl #0x82828f4
 *   0x0827c864  str r0, [r4, #4]
 *   0x0827c866  cbz r0, #0x827c86c
 *   0x0827c868  movs r0, #0
 *   0x0827c86a  b #0x827c86e
 *   0x0827c86c  ldr r0, [pc, #0x18]
 *   0x0827c86e  pop {r4, pc}
 *   0x0827c870  cmp r0, #1
 *   0x0827c872  bne #0x827c868
 *   0x0827c874  ldr r2, [pc, #0xc]
 *   0x0827c876  ldr r1, [r1]
 *   0x0827c878  mov.w r3, #0x126
 *   0x0827c87c  movs r0, #0x13
 *   0x0827c87e  bl #0x828298c
 *   0x0827c882  b #0x827c868
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827a440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827c848(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827c848;
L0827c848:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    if (r0 != 0) goto L0827c870;
L0827c84e:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_0827a440(r0, r1, r2, r3);
    if (r0 != 0) goto L0827c86c;
L0827c858:
    r1 = 0x0832C97Fu;
    r2 = 0x011Fu;
    r0 = 0x00000013u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r0;
    if (r0 == 0) goto L0827c86c;
L0827c868:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827c86e;
L0827c86c:
    r0 = 0x14000006u;
L0827c86e:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827c870:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827c868;
L0827c874:
    r2 = 0x0832C97Fu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r3 = 0x00000126u;
    r0 = 0x00000013u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    goto L0827c868;
    return r0;
}
