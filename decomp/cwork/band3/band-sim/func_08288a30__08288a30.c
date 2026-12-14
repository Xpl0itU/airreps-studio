/*
 * func_08288a30 — S865 CM4 image, flash 0x08288A30, 204 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08288a30  push {r4, r5, r6, lr}
 *   0x08288a32  mov r6, r1
 *   0x08288a34  mov r5, r0
 *   0x08288a36  bl #0x82832d0
 *   0x08288a3a  ldr r1, [pc, #0xc0]
 *   0x08288a3c  mov r0, r6
 *   0x08288a3e  bl #0x8285900
 *   0x08288a42  cbz r0, #0x8288a56
 *   0x08288a44  ldr r1, [pc, #0xb8]
 *   0x08288a46  ldr r0, [pc, #0xbc]
 *   0x08288a48  movs r2, #0
 *   0x08288a4a  bl #0x81fc2e4
 *   0x08288a4e  bl #0x82832ec
 *   0x08288a52  ldr r0, [pc, #0xb4]
 *   0x08288a54  b #0x8288a64
 *   0x08288a56  bl #0x828bc80
 *   0x08288a5a  mov r4, r0
 *   0x08288a5c  cbnz r0, #0x8288a66
 *   0x08288a5e  bl #0x82832ec
 *   0x08288a62  ldr r0, [pc, #0xa8]
 *   0x08288a64  pop {r4, r5, r6, pc}
 *   0x08288a66  adds r0, #0x46
 *   0x08288a68  bl #0x81fd824
 *   0x08288a6c  mov r3, r0
 *   0x08288a6e  cbz r0, #0x8288a82
 *   0x08288a70  ldr r1, [pc, #0x9c]
 *   0x08288a72  ldr r0, [pc, #0x90]
 *   0x08288a74  movs r2, #1
 *   0x08288a76  bl #0x81fc2e4
 *   0x08288a7a  mov r0, r4
 *   0x08288a7c  bl #0x828bc24
 *   0x08288a80  b #0x8288a4e
 *   0x08288a82  ldr r1, [pc, #0x90]
 *   0x08288a84  ldr r0, [pc, #0x7c]
 *   0x08288a86  str r4, [r5]
 *   0x08288a88  movs r2, #1
 *   0x08288a8a  mov r3, r4
 *   0x08288a8c  bl #0x81fc2e4
 *   0x08288a90  ldr r2, [pc, #0x68]
 *   0x08288a92  mov r1, r6
 *   0x08288a94  mov r0, r4
 *   0x08288a96  bl #0x8285a08
 *   0x08288a9a  cmp r0, #0
 *   0x08288a9c  bne #0x8288a7a
 *   0x08288a9e  movs r1, #1
 *   0x08288aa0  mov r0, r4
 *   0x08288aa2  bl #0x828b300
 *   0x08288aa6  movs r1, #2
 *   0x08288aa8  mov r0, r4
 *   0x08288aaa  bl #0x828b300
 *   0x08288aae  mov r1, r6
 *   0x08288ab0  mov r0, r4
 *   0x08288ab2  bl #0x828b130
 *   0x08288ab6  ldr r3, [pc, #0x54]
 *   0x08288ab8  bic r2, r0, #8
 *   0x08288abc  cmp r2, r3
 *   0x08288abe  bne #0x8288ae2
 *   0x08288ac0  ldr r0, [pc, #0x40]
 *   0x08288ac2  ldr r1, [pc, #0x54]
 *   0x08288ac4  mov r3, r4
 *   0x08288ac6  movs r2, #1
 *   0x08288ac8  bl #0x81fc2e4
 *   0x08288acc  movs r3, #1
 *   0x08288ace  strb.w r3, [r4, #0x44]
 *   0x08288ad2  add.w r0, r4, #0x3c
 *   0x08288ad6  bl #0x8281bd8
 *   0x08288ada  bl #0x82832ec
 *   0x08288ade  movs r0, #0
 *   0x08288ae0  b #0x8288a64
 *   0x08288ae2  cmp r0, #0
 *   0x08288ae4  beq #0x8288ada
 *   0x08288ae6  ldr r3, [pc, #0x34]
 *   0x08288ae8  cmp r0, r3
 *   0x08288aea  beq #0x8288ada
 *   0x08288aec  mov r0, r4
 *   0x08288aee  bl #0x828b0ec
 *   0x08288af2  ldr r1, [pc, #0x2c]
 *   0x08288af4  mov r0, r6
 *   0x08288af6  bl #0x8283d60
 *   0x08288afa  b #0x8288a4e
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd824(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281bd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283d60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285900(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b0ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b130(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828b300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bc24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828bc80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08288a30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08288a30;
L08288a30:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r1;
    r5 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x08289FF5u;
    r0 = r6;
    r0 = ext_08285900(r0, r1, r2, r3);
    if (r0 == 0) goto L08288a56;
L08288a44:
    r1 = 0x06030E93u;
    r0 = 0x0832D44Fu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L08288a4e:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L08288a64;
L08288a56:
    r0 = ext_0828bc80(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08288a66;
L08288a5e:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x03FFFFF2u;
L08288a64:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08288a66:
    { uint64_t _s = (uint64_t)(r0) + (0x00000046u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000046u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081fd824(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L08288a82;
L08288a70:
    r1 = 0x06030E58u;
    r0 = 0x0832D44Fu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L08288a7a:
    r0 = r4;
    r0 = ext_0828bc24(r0, r1, r2, r3);
    goto L08288a4e;
L08288a82:
    r1 = 0x06030E1Du;
    r0 = 0x0832D44Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = 0x08289FF5u;
    r1 = r6;
    r0 = r4;
    r0 = ext_08285a08(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08288a7a;
L08288a9e:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828b300(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828b300(r0, r1, r2, r3);
    r1 = r6;
    r0 = r4;
    r0 = ext_0828b130(r0, r1, r2, r3);
    r3 = 0x03FFFFF2u;
    r2 = (r0 & ~0x00000008u);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08288ae2;
L08288ac0:
    r0 = 0x0832D44Fu;
    r1 = 0x06030DD4u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint8_t)r3;
    r0 = r4 + 0x0000003Cu;
    r0 = ext_08281bd8(r0, r1, r2, r3);
L08288ada:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08288a64;
L08288ae2:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08288ada;
L08288ae6:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08288ada;
L08288aec:
    r0 = r4;
    r0 = ext_0828b0ec(r0, r1, r2, r3);
    r1 = 0x08289DD1u;
    r0 = r6;
    r0 = ext_08283d60(r0, r1, r2, r3);
    goto L08288a4e;
    return r0;
}
