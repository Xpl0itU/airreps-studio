/*
 * boot_080048c0 — boot region, flash 0x080048C0, entry of shared-body
 * unit span [0x080048C0, 0x0800495A).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080048c0  push {r3, r4, r5, lr}
 *   0x080048c2  cbz r0, #0x800491e
 *   0x080048c4  cbz r1, #0x800491e
 *   0x080048c6  cbz r2, #0x800491e
 *   0x080048c8  ldr r4, [pc, #0x5c]
 *   0x080048ca  ldrb.w r3, [r4, #0x449]
 *   0x080048ce  strb r3, [r0]
 *   0x080048d0  cbnz r3, #0x8004922
 *   0x080048d2  ldr.w r0, [r4, #0x44c]
 *   0x080048d6  movs r5, #0x12
 *   0x080048d8  cbnz r0, #0x80048ec
 *   0x080048da  ldr r1, [pc, #0x50]
 *   0x080048dc  movs r2, #0xa
 *   0x080048de  movs r0, #0
 *   0x080048e0  bl #0x80045e0
 *   0x080048e4  movs r0, #0xff
 *   0x080048e6  b #0x800491c
 *   0x080048e8  adds r3, #1
 *   0x080048ea  b #0x80048d8
 *   0x080048ec  mul r4, r5, r3
 *   0x080048f0  ldrb r4, [r0, r4]
 *   0x080048f2  cmp r4, #0xff
 *   0x080048f4  beq #0x80048fa
 *   0x080048f6  cmp r4, #0xa
 *   0x080048f8  bne #0x80048e8
 *   0x080048fa  cmp r0, #0
 *   0x080048fc  beq #0x80048da
 *   0x080048fe  movs r4, #0x12
 *   0x08004900  muls r3, r4, r3
 *   0x08004902  adds r4, r0, r3
 *   0x08004904  ldrb r3, [r0, r3]
 *   0x08004906  cmp r3, #0xa
 *   0x08004908  bne #0x80048da
 *   0x0800490a  cmp r4, #0
 *   0x0800490c  beq #0x80048e4
 *   0x0800490e  ldr.w r3, [r4, #5]
 *   0x08004912  str r3, [r1]
 *   0x08004914  ldr.w r3, [r4, #0xd]
 *   0x08004918  str r3, [r2]
 *   0x0800491a  movs r0, #0
 *   0x0800491c  pop {r3, r4, r5, pc}
 *   0x0800491e  movs r0, #0x14
 *   0x08004920  b #0x800491c
 *   0x08004922  movs r0, #0xfe
 *   0x08004924  b #0x800491c
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080045e0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_080048c0"), used))
uint32_t boot_080048c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080048c0;
L080048c0:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    if (r0 == 0) goto L0800491e;
L080048c4:
    if (r1 == 0) goto L0800491e;
L080048c6:
    if (r2 == 0) goto L0800491e;
L080048c8:
    r4 = 0x04015000u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1097));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    if (r3 != 0) goto L08004922;
L080048d2:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1100));
    r5 = 0x00000012u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080048d8:
    if (r0 != 0) goto L080048ec;
L080048da:
    r1 = 0x040061A3u;
    r2 = 0x0000000Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_080045e0(r0, r1, r2, r3);
L080048e4:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800491c;
L080048e8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L080048d8;
L080048ec:
    r4 = r5 * r3;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r4));
    { int64_t _d = (int64_t)(r4) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000FFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080048fa;
L080048f6:
    { int64_t _d = (int64_t)(r4) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x0000000Au)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080048e8;
L080048fa:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080048da;
L080048fe:
    r4 = 0x00000012u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3));
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080048da;
L0800490a:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080048e4;
L0800490e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800491c:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800491e:
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800491c;
L08004922:
    r0 = 0x000000FEu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800491c;
    return r0;
}
