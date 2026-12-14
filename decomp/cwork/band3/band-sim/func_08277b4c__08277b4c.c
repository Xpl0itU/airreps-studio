/*
 * func_08277b4c — S865 CM4 image, flash 0x08277B4C, 148 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08277b4c  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x08277b4e  ldr r3, [pc, #0x90]
 *   0x08277b50  mov r6, r0
 *   0x08277b52  ldrh r2, [r3, #4]
 *   0x08277b54  ldr r0, [r3]
 *   0x08277b56  ldrb r3, [r3, #6]
 *   0x08277b58  str r0, [sp]
 *   0x08277b5a  mov r7, r1
 *   0x08277b5c  strh.w r2, [sp, #4]
 *   0x08277b60  strb.w r3, [sp, #6]
 *   0x08277b64  cbz r6, #0x8277b6c
 *   0x08277b66  subs r3, r1, #1
 *   0x08277b68  cmp r3, #0xf6
 *   0x08277b6a  bls #0x8277b7c
 *   0x08277b6c  ldr r2, [pc, #0x74]
 *   0x08277b6e  mov.w r3, #0x2bc
 *   0x08277b72  add.w r1, r2, #0x4b
 *   0x08277b76  movs r0, #0
 *   0x08277b78  bl #0x81fc7fc
 *   0x08277b7c  bl #0x82832d0
 *   0x08277b80  movs r1, #0xfc
 *   0x08277b82  movs r0, #0
 *   0x08277b84  bl #0x8281af0
 *   0x08277b88  mov r4, r0
 *   0x08277b8a  cbz r0, #0x8277bd4
 *   0x08277b8c  adds r5, r4, #4
 *   0x08277b8e  movs r2, #3
 *   0x08277b90  mov r1, sp
 *   0x08277b92  adds r0, #1
 *   0x08277b94  bl #0x8283798
 *   0x08277b98  movs r2, #0xf8
 *   0x08277b9a  movs r1, #0
 *   0x08277b9c  mov r0, r5
 *   0x08277b9e  bl #0x828380c
 *   0x08277ba2  mov r2, r7
 *   0x08277ba4  mov r1, r6
 *   0x08277ba6  mov r0, r5
 *   0x08277ba8  bl #0x8283798
 *   0x08277bac  ldr r3, [pc, #0x38]
 *   0x08277bae  movs r2, #0
 *   0x08277bb0  mov r1, r4
 *   0x08277bb2  movw r0, #0xc13
 *   0x08277bb6  bl #0x826c668
 *   0x08277bba  mov r5, r0
 *   0x08277bbc  cbz r0, #0x8277bce
 *   0x08277bbe  ldr r2, [pc, #0x2c]
 *   0x08277bc0  mov.w r3, #0x2cc
 *   0x08277bc4  sub.w r1, r4, #0x13
 *   0x08277bc8  movs r0, #0
 *   0x08277bca  bl #0x82824b0
 *   0x08277bce  bl #0x82832ec
 *   0x08277bd2  b #0x8277bda
 *   0x08277bd4  bl #0x82832ec
 *   0x08277bd8  ldr r5, [pc, #0x14]
 *   0x08277bda  mov r0, r5
 *   0x08277bdc  add sp, #0xc
 *   0x08277bde  pop {r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08277b4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08277b4c;
L08277b4c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x0830BDA4u;
    r6 = r0;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r0;
    r7 = r1;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r2;
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r3;
    if (r6 == 0) goto L08277b6c;
L08277b66:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x000000F6u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F6u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08277b7c;
L08277b6c:
    r2 = 0x060D8144u;
    r3 = 0x000002BCu;
    r1 = r2 + 0x0000004Bu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08277b7c:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x000000FCu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281af0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08277bd4;
L08277b8c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r2 = 0x000000F8u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = r7;
    r1 = r6;
    r0 = r5;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x08276C1Du;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = 0x0C13u;
    r0 = ext_0826c668(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08277bce;
L08277bbe:
    r2 = 0x0832C68Cu;
    r3 = 0x000002CCu;
    r1 = r4 - 0x00000013u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
L08277bce:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08277bda;
L08277bd4:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r5 = 0x03FFFFF2u;
L08277bda:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
