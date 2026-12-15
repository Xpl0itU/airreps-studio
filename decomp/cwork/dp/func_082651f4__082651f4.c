/*
 * func_082651f4 — S865 CM4 image, flash 0x082651F4, 224 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082651f4  push {r4, r5, r6, lr}
 *   0x082651f6  sub sp, #0x40
 *   0x082651f8  movs r1, #0
 *   0x082651fa  movs r2, #0x1b
 *   0x082651fc  add r0, sp, #0x24
 *   0x082651fe  str r1, [sp, #0x20]
 *   0x08265200  movs r4, #0x1f
 *   0x08265202  bl #0x82665c0
 *   0x08265206  add r2, sp, #0x1c
 *   0x08265208  add r1, sp, #0x20
 *   0x0826520a  movw r0, #0xf203
 *   0x0826520e  str r4, [sp, #0x1c]
 *   0x08265210  bl #0x81e63e0
 *   0x08265214  cbnz r0, #0x826521a
 *   0x08265216  strb.w r0, [sp, #0x3e]
 *   0x0826521a  str r4, [sp, #0x1c]
 *   0x0826521c  cbz r0, #0x826525c
 *   0x0826521e  add r2, sp, #0x1c
 *   0x08265220  add r1, sp, #0x20
 *   0x08265222  movw r0, #0xf202
 *   0x08265226  bl #0x81e63e0
 *   0x0826522a  cmp r0, #0
 *   0x0826522c  beq #0x82652c8
 *   0x0826522e  bl #0x8221b84
 *   0x08265232  cmp r0, #0x20
 *   0x08265234  bne #0x82652ce
 *   0x08265236  bl #0x8221a30
 *   0x0826523a  ldrb r2, [r0]
 *   0x0826523c  ldrb r3, [r0, #5]
 *   0x0826523e  str r2, [sp, #0x10]
 *   0x08265240  ldrb r2, [r0, #1]
 *   0x08265242  str r2, [sp, #0xc]
 *   0x08265244  ldrb r2, [r0, #2]
 *   0x08265246  str r2, [sp, #8]
 *   0x08265248  ldrb r2, [r0, #3]
 *   0x0826524a  str r2, [sp, #4]
 *   0x0826524c  ldrb r2, [r0, #4]
 *   0x0826524e  str r2, [sp]
 *   0x08265250  movs r1, #0x1f
 *   0x08265252  ldr r2, [pc, #0x80]
 *   0x08265254  add r0, sp, #0x20
 *   0x08265256  bl #0x83062e0
 *   0x0826525a  b #0x8265270
 *   0x0826525c  add r0, sp, #0x20
 *   0x0826525e  bl #0x81cb184
 *   0x08265262  cmp r0, #0
 *   0x08265264  beq #0x826521e
 *   0x08265266  add r0, sp, #0x20
 *   0x08265268  bl #0x81cb184
 *   0x0826526c  cmp r0, #0
 *   0x0826526e  beq #0x826522e
 *   0x08265270  add r0, sp, #0x20
 *   0x08265272  bl #0x81cb184
 *   0x08265276  ldr r5, [pc, #0x60]
 *   0x08265278  cmp r0, #0x1e
 *   0x0826527a  it hs
 *   0x0826527c  movs r0, #0x1e
 *   0x0826527e  add.w r6, r5, #8
 *   0x08265282  mov r4, r0
 *   0x08265284  mov r2, r0
 *   0x08265286  add r1, sp, #0x20
 *   0x08265288  mov r0, r6
 *   0x0826528a  bl #0x8309de0
 *   0x0826528e  adds r3, r5, r4
 *   0x08265290  movs r2, #0
 *   0x08265292  strb r2, [r3, #8]
 *   0x08265294  ldr r3, [pc, #0x44]
 *   0x08265296  str r3, [sp]
 *   0x08265298  ldr r1, [pc, #0x44]
 *   0x0826529a  ldr r0, [pc, #0x48]
 *   0x0826529c  str r6, [sp, #4]
 *   0x0826529e  movs r3, #1
 *   0x082652a0  mov.w r2, #0x17a
 *   0x082652a4  bl #0x8308db0
 *   0x082652a8  ldr r0, [pc, #0x3c]
 *   0x082652aa  adds r3, r4, #1
 *   0x082652ac  strb r3, [r0, #0x12]
 *   0x082652ae  movs r3, #9
 *   0x082652b0  strb r3, [r0, #0x13]
 *   0x082652b2  mov r2, r4
 *   0x082652b4  mov r1, r6
 *   0x082652b6  adds r0, #0x14
 *   0x082652b8  bl #0x8309de0
 *   0x082652bc  ldr r3, [pc, #0x2c]
 *   0x082652be  adds r4, #0x14
 *   0x082652c0  mov r0, r5
 *   0x082652c2  strb r4, [r3, #0x1c]
 *   0x082652c4  add sp, #0x40
 *   0x082652c6  pop {r4, r5, r6, pc}
 *   0x082652c8  strb.w r0, [sp, #0x3e]
 *   0x082652cc  b #0x8265266
 *   0x082652ce  bl #0x821e998
 *   0x082652d2  b #0x826523a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221a30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_082651f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082651f4;
L082651f4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000001Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r1;
    r4 = 0x0000001Fu;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = 0xF203u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r4;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    if (r0 != 0) goto L0826521a;
L08265216:
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r0;
L0826521a:
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r4;
    if (r0 == 0) goto L0826525c;
L0826521e:
    r2 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000001Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = 0xF202u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082652c8;
L0826522e:
    r0 = ext_08221b84(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082652ce;
L08265236:
    r0 = ext_08221a30(r0, r1, r2, r3);
L0826523a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x08329652u;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = ext_083062e0(r0, r1, r2, r3);
    goto L08265270;
L0826525c:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826521e;
L08265266:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0826522e;
L08265270:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r5 = 0x142084DCu;
    { int64_t _d = (int64_t)(r0) - (0x0000001Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000001Eu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r0 = 0x0000001Eu;
    }
    r6 = r5 + 0x00000008u;
    r4 = r0;
    r2 = r0;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000020u;
    r0 = r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r3 = 0x0832966Du;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r1 = 0x08329696u;
    r0 = 0x08338C18u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r6;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000017Au;
    r0 = ext_08308db0(r0, r1, r2, r3);
    r0 = 0x142083ECu;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 18)) = (uint8_t)r3;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 19)) = (uint8_t)r3;
    r2 = r4;
    r1 = r6;
    { uint64_t _s = (uint64_t)(r0) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x14208508u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 28)) = (uint8_t)r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082652c8:
    *(volatile uint8_t *)((_frame + 1006)) = (uint8_t)r0;
    goto L08265266;
L082652ce:
    r0 = ext_0821e998(r0, r1, r2, r3);
    goto L0826523a;
    return r0;
}
