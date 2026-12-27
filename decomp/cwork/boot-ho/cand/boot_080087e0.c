/*
 * boot_080087e0 — boot region, flash 0x080087E0, entry of shared-body
 * unit span [0x080087E0, 0x08008880).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080087e0  push.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x080087e4  mov r4, r0
 *   0x080087e6  ldr.w r0, [r0, #0xc8]
 *   0x080087ea  mov sb, r3
 *   0x080087ec  adds r3, r0, r2
 *   0x080087ee  cmp r3, #0x3f
 *   0x080087f0  mov r6, r1
 *   0x080087f2  mov r5, r2
 *   0x080087f4  bls #0x8008870
 *   0x080087f6  add.w r8, r4, #0x44
 *   0x080087fa  cbz r0, #0x800886c
 *   0x080087fc  rsb.w sl, r0, #0x40
 *   0x08008800  adds r0, #0x44
 *   0x08008802  mov r2, sl
 *   0x08008804  add r0, r4
 *   0x08008806  bl #0x8008b1c
 *   0x0800880a  movs r3, #0x40
 *   0x0800880c  strd r8, r3, [r4, #0xc4]
 *   0x08008810  mov r1, sb
 *   0x08008812  mov r0, r4
 *   0x08008814  bl #0x80086b4
 *   0x08008818  sub.w r0, r5, sl
 *   0x0800881c  add.w r3, r6, sl
 *   0x08008820  cmp r0, #0x3f
 *   0x08008822  and r7, r0, #0x3f
 *   0x08008826  str.w r3, [r4, #0xc4]
 *   0x0800882a  bls #0x8008846
 *   0x0800882c  bic fp, r0, #0x3f
 *   0x08008830  str.w fp, [r4, #0xc8]
 *   0x08008834  mov r0, r4
 *   0x08008836  mov r1, sb
 *   0x08008838  bl #0x80086b4
 *   0x0800883c  add.w r0, fp, sl
 *   0x08008840  add r0, r6
 *   0x08008842  str.w r0, [r4, #0xc4]
 *   0x08008846  movs r2, #0x40
 *   0x08008848  movs r1, #0
 *   0x0800884a  mov r0, r8
 *   0x0800884c  bl #0x8008b38
 *   0x08008850  ldr.w r1, [r4, #0xc4]
 *   0x08008854  mov r2, r7
 *   0x08008856  mov r0, r8
 *   0x08008858  bl #0x8008b1c
 *   0x0800885c  ldr r2, [r4, #0x40]
 *   0x0800885e  movs r0, #0
 *   0x08008860  add r2, r5
 *   0x08008862  strd r0, r7, [r4, #0xc4]
 *   0x08008866  str r2, [r4, #0x40]
 *   0x08008868  pop.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0800886c  mov sl, r0
 *   0x0800886e  b #0x8008818
 *   0x08008870  adds r0, #0x44
 *   0x08008872  add r0, r4
 *   0x08008874  bl #0x8008b1c
 *   0x08008878  ldr.w r7, [r4, #0xc8]
 *   0x0800887c  add r7, r5
 *   0x0800887e  b #0x800885c
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080086b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_080087e0"), used))
uint32_t boot_080087e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080087e0;
L080087e0:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 200));
    r9 = r3;
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r1;
    r5 = r2;
    if ((!fC || fZ)) goto L08008870;
L080087f6:
    r8 = r4 + 0x00000044u;
    if (r0 == 0) goto L0800886c;
L080087fc:
    r10 = 0x00000040u - r0;
    { uint64_t _s = (uint64_t)(r0) + (0x00000044u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000044u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = r10;
    r0 = r0 + r4;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = r8;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 196)) + 4) = r3;
    r1 = r9;
    r0 = r4;
    r0 = ext_080086b4(r0, r1, r2, r3);
L08008818:
    r0 = r5 - r10;
    r3 = r6 + r10;
    { int64_t _d = (int64_t)(r0) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000003Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (r0 & 0x0000003Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint32_t)r3;
    if ((!fC || fZ)) goto L08008846;
L0800882c:
    r11 = (r0 & ~0x0000003Fu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 200)) = (uint32_t)r11;
    r0 = r4;
    r1 = r9;
    r0 = ext_080086b4(r0, r1, r2, r3);
    r0 = r11 + r10;
    r0 = r0 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint32_t)r0;
L08008846:
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196));
    r2 = r7;
    r0 = r8;
    r0 = ext_08008b1c(r0, r1, r2, r3);
L0800885c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = r0;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 196)) + 4) = r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r2;
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800886c:
    r10 = r0;
    goto L08008818;
L08008870:
    { uint64_t _s = (uint64_t)(r0) + (0x00000044u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000044u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r4;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 200));
    r7 = r7 + r5;
    goto L0800885c;
    return r0;
}
