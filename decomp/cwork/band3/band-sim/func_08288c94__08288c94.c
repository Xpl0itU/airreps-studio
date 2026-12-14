/*
 * func_08288c94 — S865 CM4 image, flash 0x08288C94, 158 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08288c94  push {r4, r5, r6, r7, lr}
 *   0x08288c96  mov r7, r1
 *   0x08288c98  sub sp, #0x14
 *   0x08288c9a  mov r4, r2
 *   0x08288c9c  mov r5, r0
 *   0x08288c9e  cbz r0, #0x8288cdc
 *   0x08288ca0  bl #0x82832d0
 *   0x08288ca4  ldrb r3, [r5, #0x1c]
 *   0x08288ca6  movs r2, #0
 *   0x08288ca8  cmp r3, #1
 *   0x08288caa  strd r2, r2, [sp, #8]
 *   0x08288cae  bne #0x8288cc8
 *   0x08288cb0  add r2, sp, #8
 *   0x08288cb2  movs r1, #2
 *   0x08288cb4  mov r0, r5
 *   0x08288cb6  str r7, [sp, #8]
 *   0x08288cb8  strh.w r4, [sp, #0xc]
 *   0x08288cbc  bl #0x828c988
 *   0x08288cc0  mov r4, r0
 *   0x08288cc2  bl #0x82832ec
 *   0x08288cc6  b #0x8288d02
 *   0x08288cc8  ldrb.w r3, [r5, #0x58]
 *   0x08288ccc  cmp r3, #1
 *   0x08288cce  bhi #0x8288ce0
 *   0x08288cd0  ldr r1, [pc, #0x60]
 *   0x08288cd2  ldr r0, [pc, #0x64]
 *   0x08288cd4  bl #0x81fc2e4
 *   0x08288cd8  bl #0x82832ec
 *   0x08288cdc  ldr r4, [pc, #0x5c]
 *   0x08288cde  b #0x8288d02
 *   0x08288ce0  ldrb.w r3, [r5, #0x44]
 *   0x08288ce4  subs r3, #1
 *   0x08288ce6  cmp r3, #1
 *   0x08288ce8  bhi #0x8288cee
 *   0x08288cea  ldr r1, [pc, #0x54]
 *   0x08288cec  b #0x8288cd2
 *   0x08288cee  adds r0, r4, #6
 *   0x08288cf0  bl #0x827bcec
 *   0x08288cf4  adds r6, r0, #4
 *   0x08288cf6  bl #0x827bd10
 *   0x08288cfa  cbnz r0, #0x8288d08
 *   0x08288cfc  bl #0x82832ec
 *   0x08288d00  ldr r4, [pc, #0x40]
 *   0x08288d02  mov r0, r4
 *   0x08288d04  add sp, #0x14
 *   0x08288d06  pop {r4, r5, r6, r7, pc}
 *   0x08288d08  mov r2, r4
 *   0x08288d0a  mov r1, r7
 *   0x08288d0c  mov r0, r6
 *   0x08288d0e  bl #0x8309de0
 *   0x08288d12  movs r3, #0xd
 *   0x08288d14  strb r3, [r6, r4]
 *   0x08288d16  mov r2, r5
 *   0x08288d18  ldr r1, [pc, #0x2c]
 *   0x08288d1a  ldr r0, [pc, #0x30]
 *   0x08288d1c  str r6, [sp]
 *   0x08288d1e  mov r3, r4
 *   0x08288d20  bl #0x81fc270
 *   0x08288d24  adds r2, r4, #1
 *   0x08288d26  uxth r2, r2
 *   0x08288d28  mov r1, r6
 *   0x08288d2a  mov r0, r5
 *   0x08288d2c  bl #0x8285d08
 *   0x08288d30  b #0x8288cc0
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc270(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bcec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bd10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08285d08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828c988(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08288c94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08288c94;
L08288c94:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r1;
    r4 = r2;
    r5 = r0;
    if (r0 == 0) goto L08288cdc;
L08288ca0:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r2;
    if (!fZ) goto L08288cc8;
L08288cb0:
    r2 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000008u;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r7;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r4;
    r0 = ext_0828c988(r0, r1, r2, r3);
L08288cc0:
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08288d02;
L08288cc8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 88));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08288ce0;
L08288cd0:
    r1 = 0x06030504u;
L08288cd2:
    r0 = 0x0832D44Fu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L08288cdc:
    r4 = 0x03FFFFF1u;
    goto L08288d02;
L08288ce0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 68));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08288cee;
L08288cea:
    r1 = 0x06030C3Au;
    goto L08288cd2;
L08288cee:
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0827bcec(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_0827bd10(r0, r1, r2, r3);
    if (r0 != 0) goto L08288d08;
L08288cfc:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF2u;
L08288d02:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08288d08:
    r2 = r4;
    r1 = r7;
    r0 = r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r4)) = (uint8_t)r3;
    r2 = r5;
    r1 = 0x0832D420u;
    r0 = 0x0832D44Cu;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r6;
    r3 = r4;
    r0 = ext_081fc270(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    r1 = r6;
    r0 = r5;
    r0 = ext_08285d08(r0, r1, r2, r3);
    goto L08288cc0;
    return r0;
}
