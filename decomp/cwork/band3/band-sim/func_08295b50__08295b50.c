/*
 * func_08295b50 — S865 CM4 image, flash 0x08295B50, 158 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08295b50  push {r4, r5, r6, r7, lr}
 *   0x08295b52  ldr r4, [pc, #0x9c]
 *   0x08295b54  ldrb r3, [r4, #8]
 *   0x08295b56  tst.w r3, #0xbf
 *   0x08295b5a  sub sp, #0x1c
 *   0x08295b5c  mov r6, r0
 *   0x08295b5e  mov r5, r1
 *   0x08295b60  beq #0x8295bb8
 *   0x08295b62  and r3, r0, #0xfd
 *   0x08295b66  cmp r3, #1
 *   0x08295b68  bne #0x8295bb8
 *   0x08295b6a  ldr r0, [r1]
 *   0x08295b6c  bl #0x82752bc
 *   0x08295b70  mov r7, r0
 *   0x08295b72  cbnz r0, #0x8295bbc
 *   0x08295b74  ldr r2, [pc, #0x7c]
 *   0x08295b76  movw r3, #0x289
 *   0x08295b7a  add.w r1, r2, #0x5e
 *   0x08295b7e  bl #0x81fc7fc
 *   0x08295b82  mov r4, r7
 *   0x08295b84  ldrh r3, [r5, #4]
 *   0x08295b86  str r3, [sp]
 *   0x08295b88  ldr r1, [pc, #0x6c]
 *   0x08295b8a  ldr r0, [pc, #0x70]
 *   0x08295b8c  str r6, [sp, #4]
 *   0x08295b8e  mov r3, r4
 *   0x08295b90  movs r2, #3
 *   0x08295b92  bl #0x81fc310
 *   0x08295b96  cbz r7, #0x8295bb8
 *   0x08295b98  cbz r4, #0x8295bb8
 *   0x08295b9a  cmp r6, #1
 *   0x08295b9c  bne #0x8295bdc
 *   0x08295b9e  ldrh r3, [r5, #4]
 *   0x08295ba0  strh r3, [r4, #0xa]
 *   0x08295ba2  ldrb r3, [r5, #8]
 *   0x08295ba4  strb.w r3, [sp, #0x14]
 *   0x08295ba8  ldr r0, [pc, #0x54]
 *   0x08295baa  ldr r3, [r5]
 *   0x08295bac  str r4, [sp, #0xc]
 *   0x08295bae  str r3, [sp, #0x10]
 *   0x08295bb0  add r2, sp, #0xc
 *   0x08295bb2  movs r1, #0
 *   0x08295bb4  bl #0x81fd558
 *   0x08295bb8  add sp, #0x1c
 *   0x08295bba  pop {r4, r5, r6, r7, pc}
 *   0x08295bbc  mov r2, r0
 *   0x08295bbe  ldr r1, [pc, #0x44]
 *   0x08295bc0  ldr r0, [r4]
 *   0x08295bc2  bl #0x8281ef2
 *   0x08295bc6  mov r4, r0
 *   0x08295bc8  cmp r0, #0
 *   0x08295bca  bne #0x8295b84
 *   0x08295bcc  ldr r2, [pc, #0x38]
 *   0x08295bce  movw r3, #0x28d
 *   0x08295bd2  add.w r1, r2, #0x5e
 *   0x08295bd6  bl #0x81fc7fc
 *   0x08295bda  b #0x8295b84
 *   0x08295bdc  cmp r6, #3
 *   0x08295bde  bne #0x8295bb8
 *   0x08295be0  movs r1, #0
 *   0x08295be2  strh r1, [r4, #0xa]
 *   0x08295be4  ldr r0, [pc, #0x24]
 *   0x08295be6  strd r4, r1, [sp, #0xc]
 *   0x08295bea  add r2, sp, #0xc
 *   0x08295bec  b #0x8295bb4
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08295b50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295b50;
L08295b50:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1424193Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    _res = (r3 & 0x000000BFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r5 = r1;
    if (fZ) goto L08295bb8;
L08295b62:
    r3 = (r0 & 0x000000FDu);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295bb8;
L08295b6a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r0 = ext_082752bc(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L08295bbc;
L08295b74:
    r2 = 0x060E3037u;
    r3 = 0x0289u;
    r1 = r2 + 0x0000005Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r4 = r7;
L08295b84:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r1 = 0x06031334u;
    r0 = 0x0832E2E4u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r6;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    if (r7 == 0) goto L08295bb8;
L08295b98:
    if (r4 == 0) goto L08295bb8;
L08295b9a:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295bdc;
L08295b9e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r3;
    r0 = 0x50000003u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08295bb4:
    r0 = ext_081fd558(r0, r1, r2, r3);
L08295bb8:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295bbc:
    r2 = r0;
    r1 = 0x082950E9u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295b84;
L08295bcc:
    r2 = 0x060E30A9u;
    r3 = 0x028Du;
    r1 = r2 + 0x0000005Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L08295b84;
L08295bdc:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295bb8;
L08295be0:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint16_t)r1;
    r0 = 0x50000004u;
    *(volatile uint32_t *)((_frame + 988)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r1;
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    goto L08295bb4;
    return r0;
}
