/*
 * func_0827cd28 — S865 CM4 image, flash 0x0827CD28, 114 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827cd28  push.w {r3, r4, r5, r6, r7, r8, sb, lr}
 *   0x0827cd2c  mov r4, r0
 *   0x0827cd2e  cbnz r0, #0x827cd3e
 *   0x0827cd30  ldr r2, [pc, #0x68]
 *   0x0827cd32  mov.w r3, #0x11a
 *   0x0827cd36  add.w r1, r2, #0x4e
 *   0x0827cd3a  bl #0x81fc7fc
 *   0x0827cd3e  mov r0, r4
 *   0x0827cd40  bl #0x82752bc
 *   0x0827cd44  mov r4, r0
 *   0x0827cd46  ldr r0, [pc, #0x58]
 *   0x0827cd48  bl #0x81e4e00
 *   0x0827cd4c  cbz r4, #0x827cd6a
 *   0x0827cd4e  movs r6, #0
 *   0x0827cd50  ldr.w r8, [pc, #0x54]
 *   0x0827cd54  ldr r5, [r4, #4]
 *   0x0827cd56  mov r7, r6
 *   0x0827cd58  mov r4, r6
 *   0x0827cd5a  movw sb, #0x1001
 *   0x0827cd5e  cbnz r5, #0x827cd70
 *   0x0827cd60  cbz r7, #0x827cd64
 *   0x0827cd62  adds r4, #2
 *   0x0827cd64  cbz r6, #0x827cd6a
 *   0x0827cd66  ldr r3, [pc, #0x3c]
 *   0x0827cd68  strh r4, [r3]
 *   0x0827cd6a  mov r0, r4
 *   0x0827cd6c  pop.w {r3, r4, r5, r6, r7, r8, sb, pc}
 *   0x0827cd70  ldr r3, [r5, #0x10]
 *   0x0827cd72  ldrh r2, [r5, #0x1c]
 *   0x0827cd74  mov r1, r5
 *   0x0827cd76  mov r0, r8
 *   0x0827cd78  bl #0x81e4e00
 *   0x0827cd7c  ldr r0, [r5, #0x10]
 *   0x0827cd7e  bl #0x827a318
 *   0x0827cd82  cbz r0, #0x827cd96
 *   0x0827cd84  ldrh r3, [r0, #2]
 *   0x0827cd86  cmp r3, sb
 *   0x0827cd88  it eq
 *   0x0827cd8a  movs r6, #1
 *   0x0827cd8c  ldrb r3, [r0]
 *   0x0827cd8e  cbnz r3, #0x827cd96
 *   0x0827cd90  adds r7, #1
 *   0x0827cd92  adds r4, #0xc
 *   0x0827cd94  uxth r7, r7
 *   0x0827cd96  ldr r5, [r5]
 *   0x0827cd98  b #0x827cd5e
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a318(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827cd28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L0827cd28;
L0827cd28:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 != 0) goto L0827cd3e;
L0827cd30:
    r2 = 0x060DBC97u;
    r3 = 0x0000011Au;
    r1 = r2 + 0x0000004Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827cd3e:
    r0 = r4;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r4 = r0;
    r0 = 0x0832CAF0u;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    if (r4 == 0) goto L0827cd6a;
L0827cd4e:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x0832CB18u;
    r5 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r7 = r6;
    r4 = r6;
    r9 = 0x1001u;
L0827cd5e:
    if (r5 != 0) goto L0827cd70;
L0827cd60:
    if (r7 == 0) goto L0827cd64;
L0827cd62:
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L0827cd64:
    if (r6 == 0) goto L0827cd6a;
L0827cd66:
    r3 = 0x14241508u;
    *(uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r4;
L0827cd6a:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827cd70:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r2 = *(uint16_t *)(((uint8_t *)(uintptr_t)r5 + 28));
    r1 = r5;
    r0 = r8;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r0 = ext_0827a318(r0, r1, r2, r3);
    if (r0 == 0) goto L0827cd96;
L0827cd84:
    r3 = *(uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfZ) {
        r6 = 0x00000001u;
        _res = r6;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 != 0) goto L0827cd96;
L0827cd90:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r7 = r7 & 0xFFFFu;
L0827cd96:
    r5 = *(uint32_t *)(((uint8_t *)(uintptr_t)r5));
    goto L0827cd5e;
    return r0;
}
