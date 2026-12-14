/*
 * boot_080040a4 — boot region, flash 0x080040A4, 96 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x080040a4  push {r0, r1, r2, r4, r5, lr}
 *   0x080040a6  ldr r5, [pc, #0x58]
 *   0x080040a8  mov r3, r0
 *   0x080040aa  mov r4, r2
 *   0x080040ac  ldr.w r2, [r5, #0xe4]
 *   0x080040b0  bic r3, r3, #0x8000000
 *   0x080040b4  cmp r3, r2
 *   0x080040b6  mov r0, r1
 *   0x080040b8  bhs #0x80040f0
 *   0x080040ba  cmp r4, r2
 *   0x080040bc  bhi #0x80040f0
 *   0x080040be  adds r1, r3, r4
 *   0x080040c0  cmp r2, r1
 *   0x080040c2  blo #0x80040f0
 *   0x080040c4  ldr.w r2, [r5, #0xec]
 *   0x080040c8  ldr r1, [r2, #4]
 *   0x080040ca  add r1, r3
 *   0x080040cc  ldrb.w r3, [r5, #0x164]
 *   0x080040d0  cbnz r3, #0x80040f4
 *   0x080040d2  strd r1, r0, [sp]
 *   0x080040d6  bl #0x8003174
 *   0x080040da  ldrb.w r3, [r5, #0x164]
 *   0x080040de  ldrd r1, r0, [sp]
 *   0x080040e2  cbnz r3, #0x80040f4
 *   0x080040e4  mvn r0, #0xc
 *   0x080040e8  add sp, #0xc
 *   0x080040ea  pop.w {r4, r5, lr}
 *   0x080040ee  b #0x8003f98
 *   0x080040f0  movs r0, #2
 *   0x080040f2  b #0x80040e8
 *   0x080040f4  mov r2, r4
 *   0x080040f6  bl #0x8008b1c
 *   0x080040fa  movs r0, #0
 *   0x080040fc  add sp, #0xc
 *   0x080040fe  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003174(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_080040a4"), used))
uint32_t boot_080040a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L080040a4;
L080040a4:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x04015000u;
    r3 = r0;
    r4 = r2;
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 228));
    r3 = (r3 & ~0x08000000u);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    if (fC) goto L080040f0;
L080040ba:
    { int64_t _d = (int64_t)(r4) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r2)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080040f0;
L080040be:
    { uint64_t _s = (uint64_t)(r3) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L080040f0;
L080040c4:
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 236));
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r1 = r1 + r3;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 356));
    if (r3 != 0) goto L080040f4;
L080040d2:
    *(uint32_t *)((_frame + 1000)) = r1;
    *(uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r0;
    r0 = ext_08003174(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r5 + 356));
    r1 = *(uint32_t *)((_frame + 1000));
    r0 = *(uint32_t *)((uint8_t *)((_frame + 1000)) + 4);
    if (r3 != 0) goto L080040f4;
L080040e4:
    r0 = ~0x0000000Cu;
L080040e8:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L080040f0:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080040e8;
L080040f4:
    r2 = r4;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
