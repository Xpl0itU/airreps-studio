/*
 * func_08213b1c — S865 CM4 image, flash 0x08213B1C, 180 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08213b1c  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08213b20  sub sp, #0x30
 *   0x08213b22  movs r2, #0x24
 *   0x08213b24  movs r1, #0
 *   0x08213b26  add r0, sp, #0xc
 *   0x08213b28  bl #0x82665c0
 *   0x08213b2c  ldr r5, [pc, #0xa0]
 *   0x08213b2e  movs r4, #7
 *   0x08213b30  subs r4, #1
 *   0x08213b32  bne #0x8213b58
 *   0x08213b34  movs r2, #6
 *   0x08213b36  add r1, sp, #0xc
 *   0x08213b38  mvn r0, #0x100
 *   0x08213b3c  bl #0x81ff2dc
 *   0x08213b40  ldr.w r8, [pc, #0x94]
 *   0x08213b44  ldr.w sb, [pc, #0x94]
 *   0x08213b48  mov r7, r0
 *   0x08213b4a  sub.w sl, r8, #0x8c
 *   0x08213b4e  cmp r4, r7
 *   0x08213b50  bne #0x8213b70
 *   0x08213b52  add sp, #0x30
 *   0x08213b54  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08213b58  ldr r0, [r5, #8]
 *   0x08213b5a  cbz r0, #0x8213b6c
 *   0x08213b5c  bl #0x8295e70
 *   0x08213b60  mov r1, r0
 *   0x08213b62  cbz r0, #0x8213b6c
 *   0x08213b64  movs r2, #6
 *   0x08213b66  adds r0, r5, #1
 *   0x08213b68  bl #0x820e4aa
 *   0x08213b6c  adds r5, #0x18
 *   0x08213b6e  b #0x8213b30
 *   0x08213b70  add r3, sp, #0xc
 *   0x08213b72  movs r6, #6
 *   0x08213b74  mla r6, r6, r4, r3
 *   0x08213b78  mov r0, r6
 *   0x08213b7a  bl #0x821329c
 *   0x08213b7e  mov r5, r0
 *   0x08213b80  cbnz r0, #0x8213bb6
 *   0x08213b82  bl #0x8213220
 *   0x08213b86  mov r5, r0
 *   0x08213b88  cbnz r0, #0x8213b96
 *   0x08213b8a  ldr r0, [pc, #0x48]
 *   0x08213b8c  movw r2, #0x39b
 *   0x08213b90  mov r1, sl
 *   0x08213b92  bl #0x8267e20
 *   0x08213b96  mov r1, r6
 *   0x08213b98  mov.w r0, #0x50000000
 *   0x08213b9c  bl #0x8296754
 *   0x08213ba0  str r0, [r5, #8]
 *   0x08213ba2  mov r0, r5
 *   0x08213ba4  movs r3, #1
 *   0x08213ba6  strb r3, [r0], #1
 *   0x08213baa  movs r2, #6
 *   0x08213bac  mov r1, r6
 *   0x08213bae  bl #0x820e4aa
 *   0x08213bb2  adds r4, #1
 *   0x08213bb4  b #0x8213b4e
 *   0x08213bb6  ldr r3, [r0, #0x10]
 *   0x08213bb8  cmp r3, #0
 *   0x08213bba  beq #0x8213bb2
 *   0x08213bbc  str r3, [sp]
 *   0x08213bbe  movs r2, #2
 *   0x08213bc0  mov r3, r0
 *   0x08213bc2  mov r1, r8
 *   0x08213bc4  mov r0, sb
 *   0x08213bc6  bl #0x8309260
 *   0x08213bca  movs r3, #0
 *   0x08213bcc  str r3, [r5, #0x10]
 *   0x08213bce  b #0x8213bb2
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff2dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08213220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821329c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295e70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296754(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08213b1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08213b1c;
L08213b1c:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r5 = 0x14233018u;
    r4 = 0x00000007u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08213b30:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (!fZ) goto L08213b58;
L08213b34:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = ~0x00000100u;
    r0 = ext_081ff2dc(r0, r1, r2, r3);
    r8 = 0x06076B94u;
    r9 = 0x08339484u;
    r7 = r0;
    r10 = r8 - 0x0000008Cu;
L08213b4e:
    { int64_t _d = (int64_t)(r4) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r7)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08213b70;
L08213b52:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08213b58:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    if (r0 == 0) goto L08213b6c;
L08213b5c:
    r0 = ext_08295e70(r0, r1, r2, r3);
    r1 = r0;
    if (r0 == 0) goto L08213b6c;
L08213b64:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
L08213b6c:
    { uint64_t _s = (uint64_t)(r5) + (0x00000018u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000018u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08213b30;
L08213b70:
    r3 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r6 = 0x00000006u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 * r4 + r3;
    r0 = r6;
    r0 = ext_0821329c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08213bb6;
L08213b82:
    r0 = ext_08213220(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08213b96;
L08213b8a:
    r0 = 0x06076B52u;
    r2 = 0x039Bu;
    r1 = r10;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08213b96:
    r1 = r6;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r0;
    r0 = r5;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
L08213bb2:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L08213b4e;
L08213bb6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08213bb2;
L08213bbc:
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r1 = r8;
    r0 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    goto L08213bb2;
    return r0;
}
