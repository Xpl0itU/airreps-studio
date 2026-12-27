/*
 * boot_08008a28 — boot region, flash 0x08008A28, entry of shared-body
 * unit span [0x08008A28, 0x08008B38).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08008a28  sub sp, #8
 *   0x08008a2a  push {r4, r5, r6, lr}
 *   0x08008a2c  ldrb.w r4, [sp, #0x38]
 *   0x08008a30  str r3, [sp, #0x14]
 *   0x08008a32  mov r3, r4
 *   0x08008a34  ldr r6, [sp, #0x34]
 *   0x08008a36  ldrb.w r5, [sp, #0x3c]
 *   0x08008a3a  bl #0x8008970
 *   0x08008a3e  ldr r2, [pc, #0xac]
 *   0x08008a40  ldr r3, [r2]
 *   0x08008a42  cmp r6, #0x80
 *   0x08008a44  bic r3, r3, #3
 *   0x08008a48  str r3, [r2]
 *   0x08008a4a  beq #0x8008a58
 *   0x08008a4c  cmp r6, #0xc0
 *   0x08008a4e  bne #0x8008ad2
 *   0x08008a50  ldr r3, [r2]
 *   0x08008a52  orr r3, r3, #1
 *   0x08008a56  str r3, [r2]
 *   0x08008a58  ldr r3, [r2]
 *   0x08008a5a  cmp r5, #0
 *   0x08008a5c  bne #0x8008ae0
 *   0x08008a5e  bic r3, r3, #4
 *   0x08008a62  str r3, [r2]
 *   0x08008a64  ldr r3, [r2]
 *   0x08008a66  bic r3, r3, #0x658
 *   0x08008a6a  str r3, [r2]
 *   0x08008a6c  ldrb.w r3, [sp, #0x40]
 *   0x08008a70  cmp r3, #1
 *   0x08008a72  bne #0x8008a92
 *   0x08008a74  ldr r3, [r2]
 *   0x08008a76  cmp r5, #0
 *   0x08008a78  bne #0x8008ae6
 *   0x08008a7a  orr r3, r3, #0x10
 *   0x08008a7e  str r3, [r2]
 *   0x08008a80  ldr r3, [pc, #0x6c]
 *   0x08008a82  ldr r1, [sp, #0x44]
 *   0x08008a84  str r1, [r3]
 *   0x08008a86  ldr r1, [sp, #0x48]
 *   0x08008a88  str r1, [r3, #0x10]
 *   0x08008a8a  ldr r1, [sp, #0x4c]
 *   0x08008a8c  str r1, [r3, #0x20]
 *   0x08008a8e  ldr r1, [sp, #0x50]
 *   0x08008a90  str r1, [r3, #0x30]
 *   0x08008a92  cmp r4, #6
 *   0x08008a94  it eq
 *   0x08008a96  ldr r3, [r2]
 *   0x08008a98  and r4, r4, #0xfb
 *   0x08008a9c  itt eq
 *   0x08008a9e  orr r3, r3, #0x40
 *   0x08008aa2  str r3, [r2]
 *   0x08008aa4  cmp r4, #2
 *   0x08008aa6  bne #0x8008aca
 *   0x08008aa8  ldr r3, [pc, #0x48]
 *   0x08008aaa  ldr r2, [sp, #0x14]
 *   0x08008aac  str r2, [r3]
 *   0x08008aae  ldr r2, [sp, #0x18]
 *   0x08008ab0  str r2, [r3, #0x10]
 *   0x08008ab2  ldr r2, [sp, #0x1c]
 *   0x08008ab4  str r2, [r3, #0x20]
 *   0x08008ab6  ldr r2, [sp, #0x20]
 *   0x08008ab8  str r2, [r3, #0x30]
 *   0x08008aba  ldr r2, [sp, #0x24]
 *   0x08008abc  str r2, [r3, #0x40]
 *   0x08008abe  ldr r2, [sp, #0x28]
 *   0x08008ac0  str r2, [r3, #0x50]
 *   0x08008ac2  ldr r2, [sp, #0x2c]
 *   0x08008ac4  str r2, [r3, #0x60]
 *   0x08008ac6  ldr r2, [sp, #0x30]
 *   0x08008ac8  str r2, [r3, #0x70]
 *   0x08008aca  pop.w {r4, r5, r6, lr}
 *   0x08008ace  add sp, #8
 *   0x08008ad0  bx lr
 *   0x08008ad2  cmp.w r6, #0x100
 *   0x08008ad6  bne #0x8008a58
 *   0x08008ad8  ldr r3, [r2]
 *   0x08008ada  orr r3, r3, #2
 *   0x08008ade  b #0x8008a56
 *   0x08008ae0  orr r3, r3, #4
 *   0x08008ae4  b #0x8008a62
 *   0x08008ae6  orr r3, r3, #8
 *   0x08008aea  b #0x8008a7e
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08008970(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08008a28"), used))
uint32_t boot_08008a28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08008a28;
L08008a28:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = lr_;
    r4 = *(volatile uint8_t *)((_frame + 1056));
    *(volatile uint32_t *)((_frame + 1020)) = (uint32_t)r3;
    r3 = r4;
    r6 = *(volatile uint32_t *)((_frame + 1052));
    r5 = *(volatile uint8_t *)((_frame + 1060));
    r0 = ext_08008970(r0, r1, r2, r3);
    r2 = 0xA0021200u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r6) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000080u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000003u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    if (fZ) goto L08008a58;
L08008a4c:
    { int64_t _d = (int64_t)(r6) - (0x000000C0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x000000C0u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008ad2;
L08008a50:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00000001u);
L08008a56:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
L08008a58:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008ae0;
L08008a5e:
    r3 = (r3 & ~0x00000004u);
L08008a62:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 & ~0x00000658u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 1064));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008a92;
L08008a74:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008ae6;
L08008a7a:
    r3 = (r3 | 0x00000010u);
L08008a7e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = 0xA00210C0u;
    r1 = *(volatile uint32_t *)((_frame + 1068));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 1072));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 1076));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 1080));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r1;
L08008a92:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    }
    r4 = (r4 & 0x000000FBu);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000040u);
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    }
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008aca;
L08008aa8:
    r3 = 0xA0021040u;
    r2 = *(volatile uint32_t *)((_frame + 1020));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1028));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1032));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1036));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1040));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1044));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 1048));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 112)) = (uint32_t)r2;
L08008aca:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    lr_ = *(uint32_t *)(_frame + 1012);
    return r0;
L08008ad2:
    { int64_t _d = (int64_t)(r6) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000100u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008a58;
L08008ad8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00000002u);
    goto L08008a56;
L08008ae0:
    r3 = (r3 | 0x00000004u);
    goto L08008a62;
L08008ae6:
    r3 = (r3 | 0x00000008u);
    goto L08008a7e;
    return r0;
}
