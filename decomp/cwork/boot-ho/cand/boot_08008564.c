/*
 * boot_08008564 — boot region, flash 0x08008564, entry of shared-body
 * unit span [0x08008564, 0x08008630).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08008564  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08008568  ldr r5, [pc, #0xb0]
 *   0x0800856a  mov sb, r3
 *   0x0800856c  ldrb.w r3, [r5, #0x33]
 *   0x08008570  sub sp, #0x40
 *   0x08008572  cmp r3, #1
 *   0x08008574  ldrb.w r6, [sp, #0x64]
 *   0x08008578  mov r8, r0
 *   0x0800857a  mov sl, r1
 *   0x0800857c  mov r7, r2
 *   0x0800857e  bne #0x800858a
 *   0x08008580  ldr r0, [sp, #0x60]
 *   0x08008582  add.w r1, r5, #0x20
 *   0x08008586  bl #0x80084f0
 *   0x0800858a  cbnz r6, #0x80085d6
 *   0x0800858c  ldr r4, [pc, #0x90]
 *   0x0800858e  ldm.w r4, {r0, r1, r2, r3}
 *   0x08008592  add.w ip, sp, #0x2c
 *   0x08008596  stm.w ip, {r0, r1, r2, r3}
 *   0x0800859a  ldrb.w r3, [r5, #0x33]
 *   0x0800859e  strd r6, r3, [sp, #0x24]
 *   0x080085a2  ldrb.w r3, [r5, #0x32]
 *   0x080085a6  str r3, [sp, #0x20]
 *   0x080085a8  ldrh r3, [r5, #0x30]
 *   0x080085aa  str r3, [sp, #0x1c]
 *   0x080085ac  subs r4, #0x1c
 *   0x080085ae  ldm r4!, {r0, r1, r2, r3}
 *   0x080085b0  mov ip, sp
 *   0x080085b2  stm.w ip!, {r0, r1, r2, r3}
 *   0x080085b6  ldm.w r4, {r0, r1, r2}
 *   0x080085ba  ldr r3, [r5]
 *   0x080085bc  stm.w ip, {r0, r1, r2}
 *   0x080085c0  mov r2, sl
 *   0x080085c2  mov r1, r7
 *   0x080085c4  mov r0, r8
 *   0x080085c6  bl #0x8008a28
 *   0x080085ca  bl #0x8008960
 *   0x080085ce  movs r0, #0
 *   0x080085d0  add sp, #0x40
 *   0x080085d2  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x080085d6  cmp r6, #1
 *   0x080085d8  bne #0x8008614
 *   0x080085da  ldr r4, [pc, #0x44]
 *   0x080085dc  ldm.w r4, {r0, r1, r2, r3}
 *   0x080085e0  add.w ip, sp, #0x2c
 *   0x080085e4  stm.w ip, {r0, r1, r2, r3}
 *   0x080085e8  ldrb.w r3, [r5, #0x33]
 *   0x080085ec  strd r6, r3, [sp, #0x24]
 *   0x080085f0  ldrb.w r3, [r5, #0x32]
 *   0x080085f4  str r3, [sp, #0x20]
 *   0x080085f6  ldrh r3, [r5, #0x30]
 *   0x080085f8  str r3, [sp, #0x1c]
 *   0x080085fa  subs r4, #0x1c
 *   0x080085fc  ldm r4!, {r0, r1, r2, r3}
 *   0x080085fe  mov r6, sp
 *   0x08008600  stm r6!, {r0, r1, r2, r3}
 *   0x08008602  ldm.w r4, {r0, r1, r2}
 *   0x08008606  stm.w r6, {r0, r1, r2}
 *   0x0800860a  mov r2, sb
 *   0x0800860c  ldr r3, [r5]
 *   0x0800860e  mov r1, r8
 *   0x08008610  mov r0, r7
 *   0x08008612  b #0x80085c6
 *   0x08008614  mov.w r0, #-1
 *   0x08008618  b #0x80085d0
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080084f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008960(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008a28(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08008564"), used))
uint32_t boot_08008564(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08008564;
L08008564:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x04021D34u;
    r9 = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 51));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint8_t *)((_frame + 1028));
    r8 = r0;
    r10 = r1;
    r7 = r2;
    if (!fZ) goto L0800858a;
L08008580:
    r0 = *(volatile uint32_t *)((_frame + 1024));
    r1 = r5 + 0x00000020u;
    r0 = ext_080084f0(r0, r1, r2, r3);
L0800858a:
    if (r6 != 0) goto L080085d6;
L0800858c:
    r4 = 0x04021D54u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 12);
    r12 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 8) = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 12) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 51));
    *(volatile uint32_t *)((_frame + 964)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 50));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Cu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 12);
    r4 += 16;
    r12 = (uint32_t)(uintptr_t)(_frame + 928);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 8) = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 12) = r3;
    r12 += 16;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 8) = r2;
    r2 = r10;
    r1 = r7;
    r0 = r8;
L080085c6:
    r0 = ext_08008a28(r0, r1, r2, r3);
    r0 = ext_08008960(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080085d0:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L080085d6:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008614;
L080085da:
    r4 = 0x04021D54u;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 12);
    r12 = (uint32_t)(uintptr_t)(_frame + 928) + 0x0000002Cu;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 8) = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r12 + 12) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 51));
    *(volatile uint32_t *)((_frame + 964)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 50));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 48));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r4) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000001Cu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8);
    r3 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 12);
    r4 += 16;
    r6 = (uint32_t)(uintptr_t)(_frame + 928);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 8) = r2;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 12) = r3;
    r6 += 16;
    r0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 0);
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r4 + 8);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 4) = r1;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r6 + 8) = r2;
    r2 = r9;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = r8;
    r0 = r7;
    goto L080085c6;
L08008614:
    r0 = 0xFFFFFFFFu;
    goto L080085d0;
    return r0;
}
