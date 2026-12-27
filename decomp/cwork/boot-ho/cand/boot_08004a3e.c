/*
 * boot_08004a3e — boot region, flash 0x08004A3E, entry of shared-body
 * unit span [0x08004A3E, 0x08004A9C).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08004a3e  tst.w r0, #-0x9000000
 *   0x08004a42  mov r3, r1
 *   0x08004a44  push {r4, r5, r6, lr}
 *   0x08004a46  mov r2, r0
 *   0x08004a48  and r1, r0, #0xff000000
 *   0x08004a4c  beq #0x8004a5a
 *   0x08004a4e  movs r0, #0
 *   0x08004a50  ldr r1, [pc, #0x40]
 *   0x08004a52  bl #0x80045e0
 *   0x08004a56  movs r0, #0
 *   0x08004a58  pop {r4, r5, r6, pc}
 *   0x08004a5a  cmp.w r1, #0x8000000
 *   0x08004a5e  bne #0x8004a64
 *   0x08004a60  add.w r2, r0, #-0x8000000
 *   0x08004a64  ldr r1, [pc, #0x30]
 *   0x08004a66  ldr.w r4, [r1, #0x44c]
 *   0x08004a6a  adds r6, r3, r2
 *   0x08004a6c  mov r1, r4
 *   0x08004a6e  b #0x8004a84
 *   0x08004a70  ldr.w r5, [r1, #5]
 *   0x08004a74  cmp r5, r2
 *   0x08004a76  bhi #0x8004a82
 *   0x08004a78  ldr.w r0, [r1, #0xd]
 *   0x08004a7c  add r0, r5
 *   0x08004a7e  cmp r6, r0
 *   0x08004a80  bls #0x8004a90
 *   0x08004a82  adds r1, #0x12
 *   0x08004a84  cmp r4, #0
 *   0x08004a86  beq #0x8004a4e
 *   0x08004a88  ldrb r0, [r1]
 *   0x08004a8a  cmp r0, #0xff
 *   0x08004a8c  bne #0x8004a70
 *   0x08004a8e  b #0x8004a4e
 *   0x08004a90  movs r0, #1
 *   0x08004a92  b #0x8004a58
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08004a3e"), used))
uint32_t boot_08004a3e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004a3e;
L08004a3e:
    _res = (r0 & 0xF7000000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = r0;
    r1 = (r0 & 0xFF000000u);
    if (fZ) goto L08004a5a;
L08004a4e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x040061C2u;
    r0 = ext_080045e0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08004a58:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004a5a:
    { int64_t _d = (int64_t)(r1) - (0x08000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x08000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004a64;
L08004a60:
    r2 = r0 + 0xF8000000u;
L08004a64:
    r1 = 0x04015000u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 1100));
    { uint64_t _s = (uint64_t)(r3) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r1 = r4;
    goto L08004a84;
L08004a70:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08004a82;
L08004a78:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 13));
    r0 = r0 + r5;
    { int64_t _d = (int64_t)(r6) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r0)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08004a90;
L08004a82:
    { uint64_t _s = (uint64_t)(r1) + (0x00000012u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000012u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L08004a84:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08004a4e;
L08004a88:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r0) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000FFu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08004a70;
L08004a8e:
    goto L08004a4e;
L08004a90:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08004a58;
    return r0;
}
