/*
 * func_08221b9c — S865 CM4 image, flash 0x08221B9C, 158 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x08221b9c  push {r4, r5, r6, lr}
 *   0x08221b9e  ldr r1, [pc, #0x9c]
 *   0x08221ba0  ldr r0, [pc, #0x9c]
 *   0x08221ba2  ldr r6, [pc, #0xa0]
 *   0x08221ba4  movs r2, #0
 *   0x08221ba6  bl #0x8309260
 *   0x08221baa  bl #0x821ec18
 *   0x08221bae  ldr r1, [pc, #0x94]
 *   0x08221bb0  ldr r0, [pc, #0x94]
 *   0x08221bb2  movs r2, #6
 *   0x08221bb4  bl #0x83056a8
 *   0x08221bb8  cmp r0, #0
 *   0x08221bba  beq #0x8221c2c
 *   0x08221bbc  ldr r0, [pc, #0x88]
 *   0x08221bbe  movs r2, #6
 *   0x08221bc0  mov r1, r6
 *   0x08221bc2  bl #0x8309de0
 *   0x08221bc6  movs r4, #1
 *   0x08221bc8  ldr r1, [pc, #0x80]
 *   0x08221bca  ldr r0, [pc, #0x84]
 *   0x08221bcc  movs r2, #6
 *   0x08221bce  bl #0x83056a8
 *   0x08221bd2  cbz r0, #0x8221be0
 *   0x08221bd4  ldr r1, [pc, #0x74]
 *   0x08221bd6  ldr r0, [pc, #0x78]
 *   0x08221bd8  movs r2, #6
 *   0x08221bda  bl #0x8309de0
 *   0x08221bde  movs r4, #1
 *   0x08221be0  ldr r5, [pc, #0x70]
 *   0x08221be2  ldrb r3, [r6, #0x1c]
 *   0x08221be4  ldrb r2, [r5]
 *   0x08221be6  ldr r1, [pc, #0x70]
 *   0x08221be8  ldr r0, [pc, #0x70]
 *   0x08221bea  cmp r2, r3
 *   0x08221bec  mov.w r2, #0x10
 *   0x08221bf0  itt ne
 *   0x08221bf2  strb r3, [r5]
 *   0x08221bf4  movs r4, #1
 *   0x08221bf6  bl #0x83056a8
 *   0x08221bfa  cbz r0, #0x8221c08
 *   0x08221bfc  ldr r1, [pc, #0x58]
 *   0x08221bfe  ldr r0, [pc, #0x5c]
 *   0x08221c00  movs r2, #0x10
 *   0x08221c02  bl #0x8309de0
 *   0x08221c06  movs r4, #1
 *   0x08221c08  ldrb r3, [r6, #0x1d]
 *   0x08221c0a  ldrb.w r2, [r5, #0x27]
 *   0x08221c0e  cmp r2, r3
 *   0x08221c10  beq #0x8221c30
 *   0x08221c12  strb.w r3, [r5, #0x27]
 *   0x08221c16  bl #0x821ec48
 *   0x08221c1a  movs r0, #0xc
 *   0x08221c1c  bl #0x821ebec
 *   0x08221c20  pop.w {r4, r5, r6, lr}
 *   0x08221c24  movs r1, #0
 *   0x08221c26  movs r0, #0xc
 *   0x08221c28  b.w #0x821ec58
 *   0x08221c2c  mov r4, r0
 *   0x08221c2e  b #0x8221bc8
 *   0x08221c30  bl #0x821ec48
 *   0x08221c34  cmp r4, #0
 *   0x08221c36  bne #0x8221c1a
 *   0x08221c38  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ebec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ec48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08221b9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08221b9c;
L08221b9c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x060855D0u;
    r0 = 0x08338C88u;
    r6 = 0x14234842u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0821ec18(r0, r1, r2, r3);
    r1 = 0x14234842u;
    r0 = 0x1423481Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08221c2c;
L08221bbc:
    r0 = 0x1423481Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08221bc8:
    r1 = 0x14234848u;
    r0 = 0x14234815u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 == 0) goto L08221be0;
L08221bd4:
    r1 = 0x14234848u;
    r0 = 0x14234815u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08221be0:
    r5 = 0x14234812u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 28));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x1423484Eu;
    r0 = 0x14234823u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000010u;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    }
    if (!_itfZ) {
        r4 = 0x00000001u;
        _res = r4;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 == 0) goto L08221c08;
L08221bfc:
    r1 = 0x1423484Eu;
    r0 = 0x14234823u;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08221c08:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 29));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 39));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08221c30;
L08221c12:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 39)) = (uint8_t)r3;
    r0 = ext_0821ec48(r0, r1, r2, r3);
L08221c1a:
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821ebec(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    return r0;
L08221c2c:
    r4 = r0;
    goto L08221bc8;
L08221c30:
    r0 = ext_0821ec48(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08221c1a;
L08221c38:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
