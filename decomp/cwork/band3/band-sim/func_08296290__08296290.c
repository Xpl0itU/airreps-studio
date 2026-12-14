/*
 * func_08296290 — S865 CM4 image, flash 0x08296290, 144 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08296290  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08296294  sub sp, #0x1c
 *   0x08296296  add.w sl, sp, #0x10
 *   0x0829629a  str r0, [sp, #0xc]
 *   0x0829629c  movs r1, #2
 *   0x0829629e  mov r0, sl
 *   0x082962a0  bl #0x82757a0
 *   0x082962a4  cmp r0, #1
 *   0x082962a6  mov r8, r0
 *   0x082962a8  bls #0x82962b4
 *   0x082962aa  mov r1, r0
 *   0x082962ac  ldr r2, [sp, #0xc]
 *   0x082962ae  mov r0, sl
 *   0x082962b0  bl #0x82961ac
 *   0x082962b4  ldr r0, [pc, #0x68]
 *   0x082962b6  ldr.w sb, [pc, #0x70]
 *   0x082962ba  ldr r5, [pc, #0x64]
 *   0x082962bc  ldr.w fp, [pc, #0x6c]
 *   0x082962c0  movs r2, #0x40
 *   0x082962c2  movs r1, #0
 *   0x082962c4  bl #0x828380c
 *   0x082962c8  movs r4, #0
 *   0x082962ca  mov r7, r4
 *   0x082962cc  cmp r4, #0x10
 *   0x082962ce  bne #0x829631c
 *   0x082962d0  mov r0, r7
 *   0x082962d2  add sp, #0x1c
 *   0x082962d4  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082962d8  cbz r6, #0x82962e0
 *   0x082962da  ldrb.w r3, [sb, #0xc]
 *   0x082962de  cbz r3, #0x829630c
 *   0x082962e0  ldr.w r0, [sl, r6, lsl #2]
 *   0x082962e4  ldr.w r3, [sb]
 *   0x082962e8  adds r0, #0x23
 *   0x082962ea  blx r3
 *   0x082962ec  ldr r1, [pc, #0x34]
 *   0x082962ee  cbz r0, #0x8296300
 *   0x082962f0  ldrb r3, [r5, #1]
 *   0x082962f2  strb r4, [r5]
 *   0x082962f4  adds r3, #1
 *   0x082962f6  strb r3, [r5, #1]
 *   0x082962f8  adds r3, r5, #2
 *   0x082962fa  adds r7, #2
 *   0x082962fc  strb r0, [r3, r6]
 *   0x082962fe  add r7, r0
 *   0x08296300  str r0, [sp]
 *   0x08296302  mov r3, r4
 *   0x08296304  movs r2, #2
 *   0x08296306  mov r0, fp
 *   0x08296308  bl #0x81fc33c
 *   0x0829630c  adds r6, #1
 *   0x0829630e  cmp r6, r8
 *   0x08296310  bne #0x82962d8
 *   0x08296312  adds r4, #1
 *   0x08296314  add.w sb, sb, #0x10
 *   0x08296318  adds r5, #4
 *   0x0829631a  b #0x82962cc
 *   0x0829631c  movs r6, #0
 *   0x0829631e  b #0x829630e
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082961ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08296290(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08296290;
L08296290:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r10 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r0 = ext_082757a0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    if ((!fC || fZ)) goto L082962b4;
L082962aa:
    r1 = r0;
    r2 = *(volatile uint32_t *)((_frame + 972));
    r0 = r10;
    r0 = ext_082961ac(r0, r1, r2, r3);
L082962b4:
    r0 = 0x14241994u;
    r9 = 0x0832E3B0u;
    r5 = 0x14241994u;
    r11 = 0x0832E2E4u;
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r4;
L082962cc:
    { int64_t _d = (int64_t)(r4) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000010u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829631c;
L082962d0:
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082962d8:
    if (r6 == 0) goto L082962e0;
L082962da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 12));
    if (r3 == 0) goto L0829630c;
L082962e0:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + (r6 << 2)));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
    r1 = 0x06030F54u;
    if (r0 == 0) goto L08296300;
L082962f0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r7) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r6)) = (uint8_t)r0;
    r7 = r7 + r0;
L08296300:
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r11;
    r0 = ext_081fc33c(r0, r1, r2, r3);
L0829630c:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
L0829630e:
    { int64_t _d = (int64_t)(r6) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r8)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082962d8;
L08296312:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r9 = r9 + 0x00000010u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082962cc;
L0829631c:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829630e;
    return r0;
}
