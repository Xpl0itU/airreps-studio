/*
 * func_08272404 — S865 CM4 image, flash 0x08272404, 206 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08272404  push {r0, r1, r4, r5, r6, lr}
 *   0x08272406  movs r2, #1
 *   0x08272408  mov r6, r0
 *   0x0827240a  mov r4, r1
 *   0x0827240c  mov r5, r3
 *   0x0827240e  ldr r0, [pc, #0xc4]
 *   0x08272410  mov r3, r1
 *   0x08272412  ldr r1, [pc, #0xc4]
 *   0x08272414  bl #0x81fc2e4
 *   0x08272418  cbz r6, #0x827244e
 *   0x0827241a  ldr r1, [pc, #0xc0]
 *   0x0827241c  ldr r0, [pc, #0xb4]
 *   0x0827241e  mov r3, r4
 *   0x08272420  movs r2, #1
 *   0x08272422  bl #0x81fc33c
 *   0x08272426  bl #0x8283290
 *   0x0827242a  ldr r2, [pc, #0xb4]
 *   0x0827242c  mov.w r3, #0x3d0
 *   0x08272430  add.w r1, r2, #0x49
 *   0x08272434  movs r0, #0
 *   0x08272436  bl #0x81fc7fc
 *   0x0827243a  movs r3, #1
 *   0x0827243c  ldr r1, [pc, #0xa4]
 *   0x0827243e  ldr r0, [pc, #0xa8]
 *   0x08272440  strb.w r3, [sp, #4]
 *   0x08272444  add r2, sp, #4
 *   0x08272446  bl #0x8272104
 *   0x0827244a  add sp, #8
 *   0x0827244c  pop {r4, r5, r6, pc}
 *   0x0827244e  mov r0, r5
 *   0x08272450  bl #0x8281a7a
 *   0x08272454  ldr r3, [pc, #0x94]
 *   0x08272456  cmp r4, r3
 *   0x08272458  mov r5, r0
 *   0x0827245a  beq #0x82724c2
 *   0x0827245c  bhi #0x8272482
 *   0x0827245e  ldr r3, [pc, #0x90]
 *   0x08272460  cmp r4, r3
 *   0x08272462  beq #0x82724ca
 *   0x08272464  add.w r3, r3, #0x1c00
 *   0x08272468  adds r3, #7
 *   0x0827246a  cmp r4, r3
 *   0x0827246c  beq #0x8272496
 *   0x0827246e  ldr r2, [pc, #0x84]
 *   0x08272470  movs r0, #0
 *   0x08272472  movw r3, #0x3f2
 *   0x08272476  add.w r1, r2, #0x49
 *   0x0827247a  bl #0x81fc7fc
 *   0x0827247e  ldr r0, [pc, #0x64]
 *   0x08272480  b #0x827244a
 *   0x08272482  ldr r3, [pc, #0x74]
 *   0x08272484  cmp r4, r3
 *   0x08272486  beq #0x8272496
 *   0x08272488  adds r3, #0x3b
 *   0x0827248a  cmp r4, r3
 *   0x0827248c  bne #0x827246e
 *   0x0827248e  mov r1, r0
 *   0x08272490  mov r2, r6
 *   0x08272492  ldr r0, [pc, #0x68]
 *   0x08272494  b #0x8272446
 *   0x08272496  cbz r5, #0x82724ba
 *   0x08272498  ldr r4, [pc, #0x64]
 *   0x0827249a  ldr.w r1, [r4, #0x130]
 *   0x0827249e  cbz r1, #0x82724b2
 *   0x082724a0  movw r3, #0x3df
 *   0x082724a4  ldr r2, [pc, #0x5c]
 *   0x082724a6  movs r0, #0
 *   0x082724a8  bl #0x82824b0
 *   0x082724ac  movs r3, #0
 *   0x082724ae  str.w r3, [r4, #0x130]
 *   0x082724b2  movs r1, #1
 *   0x082724b4  movs r0, #0
 *   0x082724b6  bl #0x827117c
 *   0x082724ba  ldr r0, [pc, #0x4c]
 *   0x082724bc  movs r2, #0
 *   0x082724be  mov r1, r5
 *   0x082724c0  b #0x8272446
 *   0x082724c2  mov r1, r0
 *   0x082724c4  mov r2, r6
 *   0x082724c6  ldr r0, [pc, #0x44]
 *   0x082724c8  b #0x8272446
 *   0x082724ca  mov r1, r0
 *   0x082724cc  mov r2, r6
 *   0x082724ce  ldr r0, [pc, #0x40]
 *   0x082724d0  b #0x8272446
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08272404(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272404;
L08272404:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r4 = r1;
    r5 = r3;
    r0 = 0x0830F803u;
    r3 = r1;
    r1 = 0x0604A69Bu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r6 == 0) goto L0827244e;
L0827241a:
    r1 = 0x0604A656u;
    r0 = 0x0830F803u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D62B6u;
    r3 = 0x000003D0u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
L08272446:
    r0 = ext_08272104(r0, r1, r2, r3);
L0827244a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827244e:
    r0 = r5;
    r0 = ext_08281a7a(r0, r1, r2, r3);
    r3 = 0x0C00200Eu;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    if (fZ) goto L082724c2;
L0827245c:
    if ((fC && !fZ)) goto L08272482;
L0827245e:
    r3 = 0x0C000406u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082724ca;
L08272464:
    r3 = r3 + 0x00001C00u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272496;
L0827246e:
    r2 = 0x060D631Fu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x03F2u;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L0827244a;
L08272482:
    r3 = 0x0C002043u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272496;
L08272488:
    { uint64_t _s = (uint64_t)(r3) + (0x0000003Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x0000003Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827246e;
L0827248e:
    r1 = r0;
    r2 = r6;
    r0 = 0x1000003Bu;
    goto L08272446;
L08272496:
    if (r5 == 0) goto L082724ba;
L08272498:
    r4 = 0x14241518u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304));
    if (r1 == 0) goto L082724b2;
L082724a0:
    r3 = 0x03DFu;
    r2 = 0x0832C389u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 304)) = (uint32_t)r3;
L082724b2:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827117c(r0, r1, r2, r3);
L082724ba:
    r0 = 0x10000009u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    goto L08272446;
L082724c2:
    r1 = r0;
    r2 = r6;
    r0 = 0x1000000Bu;
    goto L08272446;
L082724ca:
    r1 = r0;
    r2 = r6;
    r0 = 0x1000000Cu;
    goto L08272446;
    return r0;
}
