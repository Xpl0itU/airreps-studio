/*
 * fn_08298b3c — S865 CM4 image, flash 0x08298B3C, 32 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08298b3c  push {r4, lr}
 *   0x08298b3e  mov r4, lr
 *   0x08298b40  bl #0x8308fe0
 *   0x08298b44  ldrb r3, [r0]
 *   0x08298b46  ldr r2, [pc, #0x14]
 *   0x08298b48  subs r3, #0x30
 *   0x08298b4a  movs r0, #0xc
 *   0x08298b4c  mla r0, r0, r3, r2
 *   0x08298b50  bl #0x8308c80
 *   0x08298b54  cbz r0, #0x8298b5a
 *   0x08298b56  str r4, [r0, #-0x8]
 *   0x08298b5a  pop {r4, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308c80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308fe0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08298b3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = *(volatile uint32_t *)(uintptr_t)0x50000000u;
    uint32_t r5 = *(volatile uint32_t *)(uintptr_t)0x50000004u;
    uint32_t r6 = *(volatile uint32_t *)(uintptr_t)0x50000008u;
    uint32_t r7 = *(volatile uint32_t *)(uintptr_t)0x5000000cu;
    uint32_t r8 = *(volatile uint32_t *)(uintptr_t)0x50000010u;
    uint32_t r9 = *(volatile uint32_t *)(uintptr_t)0x50000014u;
    uint32_t r10 = *(volatile uint32_t *)(uintptr_t)0x50000018u;
    uint32_t r11 = *(volatile uint32_t *)(uintptr_t)0x5000001cu;
    uint32_t r12 = *(volatile uint32_t *)(uintptr_t)0x50000020u;
    uint32_t lr_ = *(volatile uint32_t *)(uintptr_t)0x50000024u, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08298b3c;
L08298b3c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = lr_;
    r0 = ext_08308fe0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x14241AB4u;
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 * r3 + r2;
    r0 = ext_08308c80(r0, r1, r2, r3);
    if (r0 == 0) goto L08298b5a;
L08298b56:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -8)) = (uint32_t)r4;
L08298b5a:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
