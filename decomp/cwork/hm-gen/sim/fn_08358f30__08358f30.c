/*
 * fn_08358f30 — S865 CM4 image, flash 0x08358F30, 314 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08358f30  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x08358f34  ldrb.w r3, [r0, #0x144]
 *   0x08358f38  cmp r3, #3
 *   0x08358f3a  mov r4, r0
 *   0x08358f3c  bls #0x8358f46
 *   0x08358f3e  movs r5, #0
 *   0x08358f40  mov r0, r5
 *   0x08358f42  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08358f46  ldr.w sl, [pc, #0x124]
 *   0x08358f4a  addw r3, r3, #0x56a
 *   0x08358f4e  add.w r3, sl, r3, lsl #2
 *   0x08358f52  ldr.w sb, [r3, #4]
 *   0x08358f56  ldr.w r2, [sb, #0x14]
 *   0x08358f5a  cmp r2, #0
 *   0x08358f5c  beq #0x8358f3e
 *   0x08358f5e  ldr.w r8, [r0, #0xd8]
 *   0x08358f62  ldrh.w r5, [r0, #0x146]
 *   0x08358f66  ldrb r6, [r0, #0x11]
 *   0x08358f68  udiv r2, r2, r5
 *   0x08358f6c  ldrd r0, r1, [r8, #0x2c]
 *   0x08358f70  movs r7, #0
 *   0x08358f72  adds r0, r6, r0
 *   0x08358f74  uxtb r2, r2
 *   0x08358f76  mov.w r3, #0
 *   0x08358f7a  adc.w r1, r7, r1
 *   0x08358f7e  bl #0x8366a48
 *   0x08358f82  uxtb r2, r2
 *   0x08358f84  muls r5, r2, r5
 *   0x08358f86  str.w r5, [sb, #4]
 *   0x08358f8a  ldrb.w r3, [r4, #0x144]
 *   0x08358f8e  addw r3, r3, #0x56a
 *   0x08358f92  add.w sl, sl, r3, lsl #2
 *   0x08358f96  ldr.w r3, [sl, #4]
 *   0x08358f9a  ldrd r5, r3, [r3]
 *   0x08358f9e  add r5, r3
 *   0x08358fa0  ldrh r3, [r5, #0xe]
 *   0x08358fa2  cbnz r3, #0x8358fe0
 *   0x08358fa4  ldrh.w r3, [r4, #0x166]
 *   0x08358fa8  adds r3, #1
 *   0x08358faa  strh.w r3, [r4, #0x166]
 *   0x08358fae  ldrb r3, [r5, #0xc]
 *   0x08358fb0  movs r2, #1
 *   0x08358fb2  bfi r3, r2, #0, #2
 *   0x08358fb6  strb r3, [r5, #0xc]
 *   0x08358fb8  ldrh r3, [r5, #0xe]
 *   0x08358fba  cmp r3, #0
 *   0x08358fbc  beq #0x8358f40
 *   0x08358fbe  mov r1, r5
 *   0x08358fc0  mov r0, r4
 *   0x08358fc2  bl #0x8358ea4
 *   0x08358fc6  cmp r0, #1
 *   0x08358fc8  mov r2, r0
 *   0x08358fca  bne #0x8358f40
 *   0x08358fcc  mov r1, r0
 *   0x08358fce  mov r0, r4
 *   0x08358fd0  bl #0x8358c2a
 *   0x08358fd4  cmp r0, #0
 *   0x08358fd6  beq #0x8358f3e
 *   0x08358fd8  movs r3, #0
 *   0x08358fda  strh r3, [r5, #0xe]
 *   0x08358fdc  mov r5, r3
 *   0x08358fde  b #0x8358f40
 *   0x08358fe0  ldr.w r2, [r4, #0xd4]
 *   0x08358fe4  ldrb r1, [r2, #0xe]
 *   0x08358fe6  cbz r1, #0x8359008
 *   0x08358fe8  ldrb r1, [r4]
 *   0x08358fea  lsls r1, r1, #0x1f
 *   0x08358fec  lsr.w r3, r3, #8
 *   0x08358ff0  bpl #0x8359038
 *   0x08358ff2  lsrs r1, r3, #1
 *   0x08358ff4  and r3, r3, #1
 *   0x08358ff8  lsls r3, r3, #5
 *   0x08358ffa  orr.w r3, r3, r1, lsl #7
 *   0x08358ffe  ldrb r1, [r2, #0xf]
 *   0x08359000  and r1, r1, #0x5f
 *   0x08359004  orrs r3, r1
 *   0x08359006  strb r3, [r2, #0xf]
 *   0x08359008  ldrb r3, [r4]
 *   0x0835900a  lsls r3, r3, #0x1f
 *   0x0835900c  bpl #0x8359026
 *   0x0835900e  ldrb.w r2, [r4, #0x16c]
 *   0x08359012  ldrb r3, [r5, #0xa]
 *   0x08359014  subs r3, r3, r2
 *   0x08359016  ands r3, r3, #0xff
 *   0x0835901a  bne #0x8359042
 *   0x0835901c  strb.w r3, [r4, #0x16d]
 *   0x08359020  ldrb r3, [r5, #0xa]
 *   0x08359022  strb.w r3, [r4, #0x16c]
 *   0x08359026  ldrh.w r3, [r4, #0x164]
 *   0x0835902a  adds r3, #1
 *   0x0835902c  strh.w r3, [r4, #0x164]
 *   0x08359030  ldrb r3, [r5, #0xc]
 *   0x08359032  bfc r3, #0, #2
 *   0x08359036  b #0x8358fb6
 *   0x08359038  ldrb r1, [r2, #0xf]
 *   0x0835903a  bfi r1, r3, #6, #2
 *   0x0835903e  strb r1, [r2, #0xf]
 *   0x08359040  b #0x8359008
 *   0x08359042  subs r3, #1
 *   0x08359044  uxtb r3, r3
 *   0x08359046  strb.w r3, [r4, #0x16d]
 *   0x0835904a  cmp r3, #0
 *   0x0835904c  beq #0x8359020
 *   0x0835904e  ldrh.w r3, [r8, #0xa]
 *   0x08359052  strh.w r3, [r4, #0x170]
 *   0x08359056  ldr.w r3, [r4, #0x174]
 *   0x0835905a  orr.w r2, r2, r3, lsl #8
 *   0x0835905e  str.w r2, [r4, #0x174]
 *   0x08359062  ldrb r3, [r5, #0xa]
 *   0x08359064  strb.w r3, [r4, #0x16e]
 *   0x08359068  b #0x8359020
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08358c2a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08358ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366a48(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t fn_08358f30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08358f30;
L08358f30:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 324));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if ((!fC || fZ)) goto L08358f46;
L08358f3e:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08358f40:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08358f46:
    r10 = 0x04026C30u;
    r3 = r3 + 0x0000056Au;
    r3 = r10 + sh_lsl(r3, 2u);
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 20));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08358f3e;
L08358f5e:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 216));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 326));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 17));
    r2 = r5 ? (r2 / r5) : 0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 44));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r8 + 44)) + 4);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r6) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = r2 & 0xFFu;
    r3 = 0x00000000u;
    { uint64_t _s = (uint64_t)(r7) + (r1) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    r0 = ext_08366a48(r0, r1, r2, r3);
    r2 = r2 & 0xFFu;
    r5 = r2 * r5;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4)) = (uint32_t)r5;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 324));
    r3 = r3 + 0x0000056Au;
    r10 = r10 + sh_lsl(r3, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4);
    r5 = r5 + r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    if (r3 != 0) goto L08358fe0;
L08358fa4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 358));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 358)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x00000003u) | ((r2 << 0) & 0x00000003u);
L08358fb6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08358f40;
L08358fbe:
    r1 = r5;
    r0 = r4;
    r0 = ext_08358ea4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0;
    if (!fZ) goto L08358f40;
L08358fcc:
    r1 = r0;
    r0 = r4;
    r0 = ext_08358c2a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08358f3e;
L08358fd8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 14)) = (uint16_t)r3;
    r5 = r3;
    goto L08358f40;
L08358fe0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 14));
    if (r1 == 0) goto L08359008;
L08358fe8:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = sh_lsl(r1, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 >> (0x00000008u & 0xFFu);
    if (!fN) goto L08359038;
L08358ff2:
    r1 = sh_lsr(r3, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & 0x00000001u);
    r3 = sh_lsl(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | sh_lsl(r1, 7u));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 15));
    r1 = (r1 & 0x0000005Fu);
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 15)) = (uint8_t)r3;
L08359008:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08359026;
L0835900e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 364));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & 0x000000FFu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08359042;
L0835901c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 365)) = (uint8_t)r3;
L08359020:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 364)) = (uint8_t)r3;
L08359026:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 356));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 356)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r3 &= ~0x00000003u;
    goto L08358fb6;
L08359038:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 15));
    r1 = (r1 & ~0x000000C0u) | ((r3 << 6) & 0x000000C0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 15)) = (uint8_t)r1;
    goto L08359008;
L08359042:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 365)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08359020;
L0835904e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 368)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 372));
    r2 = (r2 | sh_lsl(r3, 8u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 372)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 366)) = (uint8_t)r3;
    goto L08359020;
    return r0;
}
