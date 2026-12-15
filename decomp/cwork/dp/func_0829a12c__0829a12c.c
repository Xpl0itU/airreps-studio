/*
 * func_0829a12c — S865 CM4 image, flash 0x0829A12C, 604 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0829a12c  push {r4, lr}
 *   0x0829a12e  ldr r3, [pc, #0x258]
 *   0x0829a130  ldr.w r2, [r3, #0xac]
 *   0x0829a134  bfc r2, #0x18, #1
 *   0x0829a138  str.w r2, [r3, #0xac]
 *   0x0829a13c  ldr.w r2, [r3, #0xac]
 *   0x0829a140  movs r1, #2
 *   0x0829a142  bfi r2, r1, #8, #3
 *   0x0829a146  str.w r2, [r3, #0xac]
 *   0x0829a14a  ldr.w r2, [r3, #0xac]
 *   0x0829a14e  ubfx r0, r2, #8, #3
 *   0x0829a152  cmp r0, r1
 *   0x0829a154  beq #0x829a158
 *   0x0829a156  b #0x829a156
 *   0x0829a158  ldr r1, [pc, #0x230]
 *   0x0829a15a  ldr r2, [r1]
 *   0x0829a15c  bic r2, r2, #0xff
 *   0x0829a160  orr r2, r2, #1
 *   0x0829a164  str r2, [r1]
 *   0x0829a166  ldr r2, [r1]
 *   0x0829a168  uxtb r2, r2
 *   0x0829a16a  cmp r2, #1
 *   0x0829a16c  beq #0x829a170
 *   0x0829a16e  b #0x829a16e
 *   0x0829a170  ldr r1, [pc, #0x21c]
 *   0x0829a172  ldr r2, [r1]
 *   0x0829a174  orr r2, r2, #0x80
 *   0x0829a178  str r2, [r1]
 *   0x0829a17a  movs r2, #0
 *   0x0829a17c  strb.w r2, [r3, #0x138]
 *   0x0829a180  strb.w r2, [r3, #0x148]
 *   0x0829a184  movs r2, #0x17
 *   0x0829a186  strb.w r2, [r3, #0x127]
 *   0x0829a18a  movs r2, #0xe
 *   0x0829a18c  strb.w r2, [r3, #0x12b]
 *   0x0829a190  ldrb.w r2, [r3, #0x12b]
 *   0x0829a194  ldr.w r1, [r3, #0x1b4]
 *   0x0829a198  adds r2, #0x88
 *   0x0829a19a  bfi r1, r2, #0, #0xc
 *   0x0829a19e  movs r2, #0x78
 *   0x0829a1a0  str.w r1, [r3, #0x1b4]
 *   0x0829a1a4  strh.w r2, [r3, #0x15c]
 *   0x0829a1a8  strh.w r2, [r3, #0x15e]
 *   0x0829a1ac  ldrh.w r1, [r3, #0x15e]
 *   0x0829a1b0  uxtb r1, r1
 *   0x0829a1b2  strb.w r1, [r3, #0x14c]
 *   0x0829a1b6  movs r1, #0x10
 *   0x0829a1b8  strb.w r1, [r3, #0x12f]
 *   0x0829a1bc  movs r4, #0x70
 *   0x0829a1be  movs r1, #9
 *   0x0829a1c0  strb.w r1, [r3, #0x133]
 *   0x0829a1c4  strh.w r4, [r3, #0x150]
 *   0x0829a1c8  strh.w r2, [r3, #0x152]
 *   0x0829a1cc  movs r2, #0xb
 *   0x0829a1ce  strb.w r2, [r3, #0x157]
 *   0x0829a1d2  ldr.w r2, [r3, #0x168]
 *   0x0829a1d6  movs r4, #0x22
 *   0x0829a1d8  bfi r2, r4, #0x10, #8
 *   0x0829a1dc  str.w r2, [r3, #0x168]
 *   0x0829a1e0  movs r2, #0x23
 *   0x0829a1e2  strb.w r2, [r3, #0x144]
 *   0x0829a1e6  movs r2, #0x14
 *   0x0829a1e8  strb.w r2, [r3, #0x145]
 *   0x0829a1ec  movs r2, #4
 *   0x0829a1ee  strb.w r2, [r3, #0x146]
 *   0x0829a1f2  strb.w r2, [r3, #0x147]
 *   0x0829a1f6  strb.w r0, [r3, #0x180]
 *   0x0829a1fa  ldr.w r2, [r3, #0x318]
 *   0x0829a1fe  movs r0, #0x1e
 *   0x0829a200  bfi r2, r0, #0x10, #0xc
 *   0x0829a204  str.w r2, [r3, #0x318]
 *   0x0829a208  ldr.w r2, [r3, #0x1b4]
 *   0x0829a20c  bfi r2, r0, #0x10, #0xc
 *   0x0829a210  str.w r2, [r3, #0x1b4]
 *   0x0829a214  ldr.w r2, [r3, #0x100]
 *   0x0829a218  orr r2, r2, #1
 *   0x0829a21c  str.w r2, [r3, #0x100]
 *   0x0829a220  ldr.w r2, [r3, #0x100]
 *   0x0829a224  orr r2, r2, #2
 *   0x0829a228  str.w r2, [r3, #0x100]
 *   0x0829a22c  ldr.w r2, [r3, #0x100]
 *   0x0829a230  orr r2, r2, #4
 *   0x0829a234  str.w r2, [r3, #0x100]
 *   0x0829a238  ldr.w r2, [r3, #0x100]
 *   0x0829a23c  orr r2, r2, #8
 *   0x0829a240  str.w r2, [r3, #0x100]
 *   0x0829a244  ldr r3, [pc, #0x14c]
 *   0x0829a246  mov.w r2, #-0x80000000
 *   0x0829a24a  str r2, [r3]
 *   0x0829a24c  mov.w r2, #0x8000
 *   0x0829a250  str r2, [r3, #-0x20]
 *   0x0829a254  str r1, [r3, #-0x10]
 *   0x0829a258  sub.w r3, r3, #0x394
 *   0x0829a25c  ldr r2, [pc, #0x138]
 *   0x0829a25e  str r2, [r3]
 *   0x0829a260  ldr r2, [pc, #0x138]
 *   0x0829a262  str r2, [r3, #4]
 *   0x0829a264  ldr r2, [pc, #0x138]
 *   0x0829a266  str r2, [r3, #8]
 *   0x0829a268  add.w r2, r2, #-0x15000000
 *   0x0829a26c  sub.w r2, r2, #0x100010
 *   0x0829a270  sub.w r2, r2, #0x1b00
 *   0x0829a274  str r2, [r3, #0xc]
 *   0x0829a276  ldr r2, [pc, #0x12c]
 *   0x0829a278  ldr r3, [r2]
 *   0x0829a27a  bic r3, r3, #0x1fe0000
 *   0x0829a27e  bic r3, r3, #0x10000
 *   0x0829a282  orr r3, r3, #0x8e0000
 *   0x0829a286  str r3, [r2]
 *   0x0829a288  ldr r3, [r2, #4]
 *   0x0829a28a  bic r3, r3, #0xff00
 *   0x0829a28e  orr r3, r3, #0x6300
 *   0x0829a292  str r3, [r2, #4]
 *   0x0829a294  ldr r3, [r2, #0x28]
 *   0x0829a296  bic r3, r3, #0xff00
 *   0x0829a29a  orr r3, r3, #0x5300
 *   0x0829a29e  str r3, [r2, #0x28]
 *   0x0829a2a0  ldr.w r3, [r2, #0xc8]
 *   0x0829a2a4  bic r3, r3, #0x7f000000
 *   0x0829a2a8  orr r3, r3, #0x5c000000
 *   0x0829a2ac  str.w r3, [r2, #0xc8]
 *   0x0829a2b0  ldr.w r3, [r2, #0xc8]
 *   0x0829a2b4  bic r3, r3, #0x7f0000
 *   0x0829a2b8  orr r3, r3, #0x5c0000
 *   0x0829a2bc  str.w r3, [r2, #0xc8]
 *   0x0829a2c0  ldr.w r3, [r2, #0x110]
 *   0x0829a2c4  bic r3, r3, #0x7f00
 *   0x0829a2c8  orr r3, r3, #0x4100
 *   0x0829a2cc  str.w r3, [r2, #0x110]
 *   0x0829a2d0  ldr.w r3, [r2, #0x110]
 *   0x0829a2d4  bic r3, r3, #0x7f
 *   0x0829a2d8  orr r3, r3, #0x41
 *   0x0829a2dc  str.w r3, [r2, #0x110]
 *   0x0829a2e0  ldr.w r3, [r2, #0x13c]
 *   0x0829a2e4  orr r3, r3, #6
 *   0x0829a2e8  str.w r3, [r2, #0x13c]
 *   0x0829a2ec  ldr.w r3, [r2, #0x1f8]
 *   0x0829a2f0  bic r3, r3, #0xff
 *   0x0829a2f4  orr r3, r3, #0x63
 *   0x0829a2f8  str.w r3, [r2, #0x1f8]
 *   0x0829a2fc  ldr.w r3, [r2, #0x1f8]
 *   0x0829a300  bic r3, r3, #0xff00
 *   0x0829a304  orr r3, r3, #0x4800
 *   0x0829a308  str.w r3, [r2, #0x1f8]
 *   0x0829a30c  ldr.w r3, [r2, #0x1fc]
 *   0x0829a310  bic r3, r3, #0xff
 *   0x0829a314  orr r3, r3, #0x53
 *   0x0829a318  str.w r3, [r2, #0x1fc]
 *   0x0829a31c  ldr.w r3, [r2, #0x200]
 *   0x0829a320  bic r3, r3, #0xff00
 *   0x0829a324  orr r3, r3, #0x6300
 *   0x0829a328  str.w r3, [r2, #0x200]
 *   0x0829a32c  ldr.w r3, [r2, #0x210]
 *   0x0829a330  bic r3, r3, #0xff00
 *   0x0829a334  add.w r2, r2, #0x110
 *   0x0829a338  orr r3, r3, #0x5300
 *   0x0829a33c  str.w r3, [r2, #0x100]
 *   0x0829a340  ldr r3, [r2, #-0xd8]
 *   0x0829a344  bic r3, r3, #0x1c00000
 *   0x0829a348  str r3, [r2, #-0xd8]
 *   0x0829a34c  ldr r3, [r2, #-0xac]
 *   0x0829a350  bic r3, r3, #1
 *   0x0829a354  str r3, [r2, #-0xac]
 *   0x0829a358  ldr r3, [pc, #0x4c]
 *   0x0829a35a  subs r2, #0xd8
 *   0x0829a35c  ldr r2, [r3]
 *   0x0829a35e  bic r2, r2, #0x7f000000
 *   0x0829a362  orr r2, r2, #0x41000000
 *   0x0829a366  str r2, [r3]
 *   0x0829a368  ldr r2, [r3]
 *   0x0829a36a  bic r2, r2, #0x7f0000
 *   0x0829a36e  orr r2, r2, #0x410000
 *   0x0829a372  str r2, [r3]
 *   0x0829a374  ldr r2, [r3]
 *   0x0829a376  bic r2, r2, #0x7f
 *   0x0829a37a  orr r2, r2, #0x25
 *   0x0829a37e  str r2, [r3]
 *   0x0829a380  ldr r2, [pc, #0x28]
 *   0x0829a382  str.w r2, [r3, #0x334]
 *   0x0829a386  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t func_0829a12c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829a12c;
L0829a12c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0010000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 172));
    r2 &= ~0x01000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 172)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 172));
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x00000700u) | ((r1 << 8) & 0x00000700u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 172)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 172));
    r0 = (r2 >> 8) & 0x00000007u;
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829a158;
L0829a156:
    goto L0829a156;
L0829a158:
    r1 = 0xB1000330u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = (r2 & ~0x000000FFu);
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829a170;
L0829a16e:
    goto L0829a16e;
L0829a170:
    r1 = 0xB1000104u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = (r2 | 0x00000080u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r2;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 312)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 328)) = (uint8_t)r2;
    r2 = 0x00000017u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 295)) = (uint8_t)r2;
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 299)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 299));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    { uint64_t _s = (uint64_t)(r2) + (0x00000088u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000088u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = (r1 & ~0x00000FFFu) | ((r2 << 0) & 0x00000FFFu);
    r2 = 0x00000078u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 348)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 350)) = (uint16_t)r2;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 350));
    r1 = r1 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 332)) = (uint8_t)r1;
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 303)) = (uint8_t)r1;
    r4 = 0x00000070u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 307)) = (uint8_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 336)) = (uint16_t)r4;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 338)) = (uint16_t)r2;
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 343)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 360));
    r4 = 0x00000022u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x00FF0000u) | ((r4 << 16) & 0x00FF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 360)) = (uint32_t)r2;
    r2 = 0x00000023u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 324)) = (uint8_t)r2;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 325)) = (uint8_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 326)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 327)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 384)) = (uint8_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 792));
    r0 = 0x0000001Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 & ~0x0FFF0000u) | ((r0 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 792)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436));
    r2 = (r2 & ~0x0FFF0000u) | ((r0 << 16) & 0x0FFF0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 436)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r2 = (r2 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r2 = (r2 | 0x00000002u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r2 = (r2 | 0x00000004u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r2 = (r2 | 0x00000008u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256)) = (uint32_t)r2;
    r3 = 0xB10003A4u;
    r2 = 0x80000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0x00008000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -32)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + -16)) = (uint32_t)r1;
    r3 = r3 - 0x00000394u;
    r2 = 0x00370057u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0x01FA0016u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r2 = 0x90754863u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    r2 = r2 + 0xEB000000u;
    r2 = r2 - 0x00100010u;
    r2 = r2 - 0x00001B00u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
    r2 = 0xB1000144u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 & ~0x01FE0000u);
    r3 = (r3 & ~0x00010000u);
    r3 = (r3 | 0x008E0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r3 = (r3 & ~0x0000FF00u);
    r3 = (r3 | 0x00006300u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40));
    r3 = (r3 & ~0x0000FF00u);
    r3 = (r3 | 0x00005300u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 200));
    r3 = (r3 & ~0x7F000000u);
    r3 = (r3 | 0x5C000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 200)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 200));
    r3 = (r3 & ~0x007F0000u);
    r3 = (r3 | 0x005C0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 200)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 272));
    r3 = (r3 & ~0x00007F00u);
    r3 = (r3 | 0x00004100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 272)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 272));
    r3 = (r3 & ~0x0000007Fu);
    r3 = (r3 | 0x00000041u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 272)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 316));
    r3 = (r3 | 0x00000006u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 316)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 504));
    r3 = (r3 & ~0x000000FFu);
    r3 = (r3 | 0x00000063u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 504)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 504));
    r3 = (r3 & ~0x0000FF00u);
    r3 = (r3 | 0x00004800u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 504)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 508));
    r3 = (r3 & ~0x000000FFu);
    r3 = (r3 | 0x00000053u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 508)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512));
    r3 = (r3 & ~0x0000FF00u);
    r3 = (r3 | 0x00006300u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 512)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 528));
    r3 = (r3 & ~0x0000FF00u);
    r2 = r2 + 0x00000110u;
    r3 = (r3 | 0x00005300u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 256)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -216));
    r3 = (r3 & ~0x01C00000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -216)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -172));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + -172)) = (uint32_t)r3;
    r3 = 0xB100004Cu;
    { int64_t _d = (int64_t)(r2) - (0x000000D8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000D8u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 & ~0x7F000000u);
    r2 = (r2 | 0x41000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 & ~0x007F0000u);
    r2 = (r2 | 0x00410000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = (r2 & ~0x0000007Fu);
    r2 = (r2 | 0x00000025u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r2 = 0x3CC24442u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 820)) = (uint32_t)r2;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
