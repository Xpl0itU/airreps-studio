/*
 * fn_082ac332 — S865 CM4 image, flash 0x082AC332, 6884 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac332  mov r0, r4
 *   0x082ac334  pop.w {r3, r4, r5, lr}
 *   0x082ac338  b.w #0x82add34
 *   0x082add34  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x082add38  mov r7, r0
 *   0x082add3a  ldrh r4, [r0]
 *   0x082add3c  movs r1, #1
 *   0x082add3e  movw r0, #0xfdc1
 *   0x082add42  bl #0x82abdb2
 *   0x082add46  mov r5, r0
 *   0x082add48  cmp r0, #0
 *   0x082add4a  beq #0x82ade12
 *   0x082add4c  add r4, r7
 *   0x082add4e  ldrh.w r8, [r0]
 *   0x082add52  ldrh.w r0, [r4, #3]
 *   0x082add56  bl #0x82d0d34
 *   0x082add5a  mov r6, r0
 *   0x082add5c  cbnz r0, #0x82add7a
 *   0x082add5e  add r8, r5
 *   0x082add60  movs r3, #2
 *   0x082add62  strb.w r3, [r8, #5]
 *   0x082add66  mov r0, r7
 *   0x082add68  bl #0x8309150
 *   0x082add6c  mov r0, r5
 *   0x082add6e  bl #0x82abc2c
 *   0x082add72  movs r0, #0
 *   0x082add74  add sp, #8
 *   0x082add76  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082add7a  ldrb r3, [r4, #7]
 *   0x082add7c  cmp r3, #1
 *   0x082add7e  itttt eq
 *   0x082add80  movw r3, #0x1039
 *   0x082add84  ldr r2, [pc, #0x90]
 *   0x082add86  ldrh.w r1, [r4, #3]
 *   0x082add8a  strh r1, [r2, r3]
 *   0x082add8c  ldr r3, [pc, #0x8c]
 *   0x082add8e  ldr r3, [r3, #0x38]
 *   0x082add90  cmp r3, #0
 *   0x082add92  beq #0x82addfa
 *   0x082add94  ldrb r2, [r3, #5]
 *   0x082add96  and r2, r2, #0xf0
 *   0x082add9a  subs r2, #0x30
 *   0x082add9c  it ne
 *   0x082add9e  movs r2, #1
 *   0x082adda0  ldrb r0, [r4, #7]
 *   0x082adda2  ldrb r1, [r6, #4]
 *   0x082adda4  cbnz r0, #0x82addfe
 *   0x082adda6  ldr r3, [pc, #0x78]
 *   0x082adda8  ldrb r3, [r3]
 *   0x082addaa  cbz r3, #0x82addfe
 *   0x082addac  ldr.w ip, [pc, #0x7c]
 *   0x082addb0  ldrb.w ip, [ip]
 *   0x082addb4  cmp ip, r1
 *   0x082addb6  beq #0x82addfe
 *   0x082addb8  cbz r2, #0x82addfe
 *   0x082addba  ldr r1, [pc, #0x68]
 *   0x082addbc  str.w ip, [sp]
 *   0x082addc0  movs r2, #2
 *   0x082addc2  bl #0x81fd344
 *   0x082addc6  ldrb r3, [r6, #4]
 *   0x082addc8  ldr r1, [pc, #0x4c]
 *   0x082addca  ldrh.w r2, [r4, #5]
 *   0x082addce  mov.w r0, #0x1b4
 *   0x082addd2  mla r3, r0, r3, r1
 *   0x082addd6  strh.w r2, [r3, #0x71c]
 *   0x082addda  ldrb r2, [r4, #7]
 *   0x082adddc  strb.w r2, [r3, #0x71e]
 *   0x082adde0  ldrb r3, [r4, #7]
 *   0x082adde2  str r3, [sp, #4]
 *   0x082adde4  ldrh.w r3, [r4, #5]
 *   0x082adde8  str r3, [sp]
 *   0x082addea  ldrh.w r3, [r4, #3]
 *   0x082addee  ldr r1, [pc, #0x38]
 *   0x082addf0  movs r2, #3
 *   0x082addf2  movs r0, #1
 *   0x082addf4  bl #0x81fd344
 *   0x082addf8  b #0x82add66
 *   0x082addfa  movs r2, #1
 *   0x082addfc  b #0x82adda0
 *   0x082addfe  ldrh.w r3, [r4, #5]
 *   0x082ade02  adds r2, r6, #6
 *   0x082ade04  bl #0x829ba58
 *   0x082ade08  cmp r0, #0
 *   0x082ade0a  bne #0x82adde0
 *   0x082ade0c  mov r0, r5
 *   0x082ade0e  bl #0x8309150
 *   0x082ade12  movs r0, #1
 *   0x082ade14  b #0x82add74
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829ba58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082ac332(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac332;
L082ac332:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082add34;
L082add34:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = r5;
    *(uint32_t *)(_frame + 1024) = r6;
    *(uint32_t *)(_frame + 1028) = r7;
    *(uint32_t *)(_frame + 1032) = r8;
    *(uint32_t *)(_frame + 1036) = lr_;
    r7 = r0;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0xFDC1u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ade12;
L082add4c:
    r4 = r4 + r7;
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L082add7a;
L082add5e:
    r8 = r8 + r5;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 5)) = (uint8_t)r3;
L082add66:
    r0 = r7;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082add74:
    r4 = *(uint32_t *)(_frame + 1016);
    r5 = *(uint32_t *)(_frame + 1020);
    r6 = *(uint32_t *)(_frame + 1024);
    r7 = *(uint32_t *)(_frame + 1028);
    r8 = *(uint32_t *)(_frame + 1032);
    return r0;
L082add7a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x1039u;
    }
    if (fZ) {
        r2 = 0x04025B98u;
    }
    if (fZ) {
        r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r3)) = (uint16_t)r1;
    }
    r3 = 0x14242DCCu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082addfa;
L082add94:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r2 = (r2 & 0x000000F0u);
    { int64_t _d = (int64_t)(r2) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000030u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
L082adda0:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    if (r0 != 0) goto L082addfe;
L082adda6:
    r3 = 0x142423EFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    if (r3 == 0) goto L082addfe;
L082addac:
    r12 = 0x14208ADCu;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12));
    { int64_t _d = (int64_t)(r12) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r1)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082addfe;
L082addb8:
    if (r2 == 0) goto L082addfe;
L082addba:
    r1 = 0x060C5EB0u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r12;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r1 = 0x04025B98u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r0 = 0x000001B4u;
    r3 = r0 * r3 + r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1820)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1822)) = (uint8_t)r2;
L082adde0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r1 = 0x060C5EF3u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082add66;
L082addfa:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082adda0;
L082addfe:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { uint64_t _s = (uint64_t)(r6) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = ext_0829ba58(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082adde0;
L082ade0c:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
L082ade12:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082add74;
    return r0;
}
