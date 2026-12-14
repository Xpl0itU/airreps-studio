/*
 * boot_0800521e — boot region, flash 0x0800521E, 286 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800521e  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08005222  sub sp, #0x18
 *   0x08005224  mrs r7, basepri_max
 *   0x08005228  cmp r7, #0x10
 *   0x0800522a  beq #0x800523a
 *   0x0800522c  movs r3, #0x10
 *   0x0800522e  msr basepri, r3
 *   0x08005232  dmb sy
 *   0x08005236  isb sy
 *   0x0800523a  ldr r4, [pc, #0xe8]
 *   0x0800523c  ldr.w r3, [r4, #0x678]
 *   0x08005240  cmp r3, #1
 *   0x08005242  bne #0x8005250
 *   0x08005244  mov r0, r7
 *   0x08005246  bl #0x800b7b8
 *   0x0800524a  add sp, #0x18
 *   0x0800524c  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08005250  ldrb.w r1, [r4, #0x67c]
 *   0x08005254  cbnz r1, #0x8005268
 *   0x08005256  mov.w r2, #0x1aa
 *   0x0800525a  addw r0, r4, #0x4cc
 *   0x0800525e  bl #0x8008b38
 *   0x08005262  movs r3, #1
 *   0x08005264  strb.w r3, [r4, #0x67c]
 *   0x08005268  add r0, sp, #4
 *   0x0800526a  bl #0x800b818
 *   0x0800526e  ldrb.w r5, [r4, #0x5e8]
 *   0x08005272  ands r5, r5, #3
 *   0x08005276  beq #0x8005280
 *   0x08005278  ldr r0, [sp, #4]
 *   0x0800527a  bl #0x800b808
 *   0x0800527e  b #0x800527e
 *   0x08005280  movs r6, #1
 *   0x08005282  ldr r0, [sp, #4]
 *   0x08005284  strb.w r6, [r4, #0x5e8]
 *   0x08005288  bl #0x800b808
 *   0x0800528c  movs r0, #0x34
 *   0x0800528e  bl #0x800b84c
 *   0x08005292  ldr r3, [pc, #0x94]
 *   0x08005294  ldr r0, [pc, #0x94]
 *   0x08005296  str r5, [r3, #8]
 *   0x08005298  movs r2, #3
 *   0x0800529a  str r2, [r3, #0x50]
 *   0x0800529c  strb r6, [r3, #0x16]
 *   0x0800529e  bl #0x80031a0
 *   0x080052a2  movs r2, #0x84
 *   0x080052a4  mov r1, r5
 *   0x080052a6  ldr r0, [pc, #0x88]
 *   0x080052a8  bl #0x8008b38
 *   0x080052ac  mov.w r3, #0x1800
 *   0x080052b0  mov r1, sp
 *   0x080052b2  add r0, sp, #4
 *   0x080052b4  str.w r6, [r4, #0x678]
 *   0x080052b8  strh.w r3, [sp, #4]
 *   0x080052bc  bl #0x80051ec
 *   0x080052c0  ldr r3, [pc, #0x70]
 *   0x080052c2  str r3, [sp]
 *   0x080052c4  movs r6, #0x3d
 *   0x080052c6  mov.w r8, #4
 *   0x080052ca  movs r2, #0x14
 *   0x080052cc  movs r1, #0
 *   0x080052ce  add r0, sp, #4
 *   0x080052d0  bl #0x8008b38
 *   0x080052d4  movs r3, #0x6b
 *   0x080052d6  add r0, sp, #4
 *   0x080052d8  str.w sp, [sp, #8]
 *   0x080052dc  str.w r8, [sp, #0xc]
 *   0x080052e0  strb.w r3, [sp, #4]
 *   0x080052e4  bl #0x800c140
 *   0x080052e8  ands r5, r0, #0xff
 *   0x080052ec  bne #0x8005318
 *   0x080052ee  movs r0, #0xc8
 *   0x080052f0  bl #0x800b8d4
 *   0x080052f4  ldrb.w r3, [r4, #0x5e8]
 *   0x080052f8  ldr r2, [pc, #0x2c]
 *   0x080052fa  ldr r0, [pc, #0x3c]
 *   0x080052fc  str r5, [r2, #0x50]
 *   0x080052fe  and r3, r3, #0xfb
 *   0x08005302  orr r3, r3, #4
 *   0x08005306  strb r5, [r2, #0x16]
 *   0x08005308  strb.w r3, [r4, #0x5e8]
 *   0x0800530c  bl #0x80031a0
 *   0x08005310  movs r3, #1
 *   0x08005312  str.w r3, [r4, #0x678]
 *   0x08005316  b #0x8005244
 *   0x08005318  subs r6, #1
 *   0x0800531a  ands r6, r6, #0xff
 *   0x0800531e  bne #0x80052ca
 *   0x08005320  b #0x8005320
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080031a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_080051ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b84c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c140(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800521e"), used))
uint32_t boot_0800521e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800521e;
L0800521e:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = 0; /* mrs basepri_max: modelled 0 */
    { int64_t _d = (int64_t)(r7) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000010u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800523a;
L0800522c:
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* msr basepri, r3 (modelled no-op) */
    /* dmb (no observable effect in model) */
    /* isb (no observable effect in model) */
L0800523a:
    r4 = 0x04015000u;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1656));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005250;
L08005244:
    r0 = r7;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08005250:
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1660));
    if (r1 != 0) goto L08005268;
L08005256:
    r2 = 0x000001AAu;
    r0 = r4 + 0x000004CCu;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1660)) = (uint8_t)r3;
L08005268:
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r5 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512));
    r5 = (r5 & 0x00000003u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005280;
L08005278:
    r0 = *(uint32_t *)((_frame + 980));
    r0 = ext_0800b808(r0, r1, r2, r3);
L0800527e:
    goto L0800527e;
L08005280:
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(uint32_t *)((_frame + 980));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512)) = (uint8_t)r6;
    r0 = ext_0800b808(r0, r1, r2, r3);
    r0 = 0x00000034u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b84c(r0, r1, r2, r3);
    r3 = 0xA21E0000u;
    r0 = 0x00061A80u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r5;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r2;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r6;
    r0 = ext_080031a0(r0, r1, r2, r3);
    r2 = 0x00000084u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = 0x040155EAu;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = 0x00001800u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1656)) = (uint32_t)r6;
    *(uint16_t *)((_frame + 980)) = (uint16_t)r3;
    r0 = ext_080051ec(r0, r1, r2, r3);
    r3 = 0x01078000u;
    *(uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r6 = 0x0000003Du;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000004u;
L080052ca:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = 0x0000006Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    *(uint32_t *)((_frame + 984)) = (uint32_t)(uint32_t)(uintptr_t)(_frame + 976);
    *(uint32_t *)((_frame + 988)) = (uint32_t)r8;
    *(uint8_t *)((_frame + 980)) = (uint8_t)r3;
    r0 = ext_0800c140(r0, r1, r2, r3);
    r5 = (r0 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005318;
L080052ee:
    r0 = 0x000000C8u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512));
    r2 = 0xA21E0000u;
    r0 = 0x001E8480u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r2 + 80)) = (uint32_t)r5;
    r3 = (r3 & 0x000000FBu);
    r3 = (r3 | 0x00000004u);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint8_t)r5;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512)) = (uint8_t)r3;
    r0 = ext_080031a0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1656)) = (uint32_t)r3;
    goto L08005244;
L08005318:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r6 = (r6 & 0x000000FFu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L080052ca;
L08005320:
    goto L08005320;
    return r0;
}
