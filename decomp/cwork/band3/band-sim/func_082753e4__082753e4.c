/*
 * func_082753e4 — S865 CM4 image, flash 0x082753E4, 152 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x082753e4  push {r4, r5, lr}
 *   0x082753e6  mov r4, r0
 *   0x082753e8  sub sp, #0x14
 *   0x082753ea  bl #0x82832d0
 *   0x082753ee  cbnz r4, #0x8275408
 *   0x082753f0  ldr r1, [pc, #0x88]
 *   0x082753f2  ldr r0, [pc, #0x8c]
 *   0x082753f4  ldr r5, [pc, #0x8c]
 *   0x082753f6  mov r3, r4
 *   0x082753f8  movs r2, #1
 *   0x082753fa  bl #0x81fc310
 *   0x082753fe  bl #0x82832ec
 *   0x08275402  mov r0, r5
 *   0x08275404  add sp, #0x14
 *   0x08275406  pop {r4, r5, pc}
 *   0x08275408  ldr r1, [pc, #0x7c]
 *   0x0827540a  ldr r0, [pc, #0x80]
 *   0x0827540c  mov r2, r4
 *   0x0827540e  bl #0x8281ef2
 *   0x08275412  cmp r0, #0
 *   0x08275414  beq #0x82753f0
 *   0x08275416  ldrb.w r3, [r4, #0x20]
 *   0x0827541a  subs r2, r3, #2
 *   0x0827541c  cmp r2, #1
 *   0x0827541e  bls #0x8275442
 *   0x08275420  ldr r0, [pc, #0x5c]
 *   0x08275422  ldr r1, [pc, #0x6c]
 *   0x08275424  str r3, [sp]
 *   0x08275426  movs r2, #2
 *   0x08275428  mov r3, r4
 *   0x0827542a  bl #0x81fc310
 *   0x0827542e  ldr r5, [pc, #0x64]
 *   0x08275430  bl #0x82832ec
 *   0x08275434  ldrb.w r3, [r4, #0x20]
 *   0x08275438  ldr r0, [pc, #0x5c]
 *   0x0827543a  cmp r3, #5
 *   0x0827543c  it ne
 *   0x0827543e  mov r5, r0
 *   0x08275440  b #0x8275402
 *   0x08275442  ldr r1, [pc, #0x58]
 *   0x08275444  ldr r0, [pc, #0x38]
 *   0x08275446  movs r2, #0
 *   0x08275448  bl #0x81fc2e4
 *   0x0827544c  movw r3, #0x804
 *   0x08275450  strh.w r3, [sp, #8]
 *   0x08275454  movs r2, #0
 *   0x08275456  movs r3, #2
 *   0x08275458  strb.w r3, [sp, #0xa]
 *   0x0827545c  mov r1, r2
 *   0x0827545e  add.w r3, r4, #0x16
 *   0x08275462  add r0, sp, #8
 *   0x08275464  str.w r3, [sp, #0xb]
 *   0x08275468  bl #0x826bfb0
 *   0x0827546c  mov r5, r0
 *   0x0827546e  cbnz r0, #0x8275476
 *   0x08275470  movs r3, #5
 *   0x08275472  strb.w r3, [r4, #0x20]
 *   0x08275476  bl #0x82832ec
 *   0x0827547a  b #0x8275402
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082753e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082753e4;
L082753e4:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r4 != 0) goto L08275408;
L082753f0:
    r1 = 0x0604BC3Au;
    r0 = 0x0830F803u;
    r5 = 0x10000004u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L08275402:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08275408:
    r1 = 0x08281EE9u;
    r0 = 0x14241688u;
    r2 = r4;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082753f0;
L08275416:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08275442;
L08275420:
    r0 = 0x0830F803u;
    r1 = 0x0604BBDCu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r5 = 0x03FFFFF9u;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = 0x03FFFFF1u;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r5 = r0;
    }
    goto L08275402;
L08275442:
    r1 = 0x0604BB9Du;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0804u;
    *(volatile uint16_t *)((_frame + 1000)) = (uint16_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
    r1 = r2;
    r3 = r4 + 0x00000016u;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000008u;
    *(volatile uint32_t *)((_frame + 1003)) = (uint32_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08275476;
L08275470:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r3;
L08275476:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08275402;
    return r0;
}
