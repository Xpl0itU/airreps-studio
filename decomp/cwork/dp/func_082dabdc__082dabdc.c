/*
 * func_082dabdc — S865 CM4 image, flash 0x082DABDC, 386 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082dabdc  push.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082dabe0  mov fp, r2
 *   0x082dabe2  ldr r2, [pc, #0x17c]
 *   0x082dabe4  ldr r5, [r0, #4]
 *   0x082dabe6  ldr r6, [pc, #0x17c]
 *   0x082dabe8  mov r8, r1
 *   0x082dabea  ldrh.w r1, [r2, #0x610]
 *   0x082dabee  ubfx r1, r1, #7, #1
 *   0x082dabf2  strb r1, [r5, #0x11]
 *   0x082dabf4  ands r1, r8, #0xc
 *   0x082dabf8  mov r7, r0
 *   0x082dabfa  beq #0x82dac24
 *   0x082dabfc  movs r3, #1
 *   0x082dabfe  movs r1, #0
 *   0x082dac00  strb r1, [r5, #0xd]
 *   0x082dac02  strb r3, [r5, #0x11]
 *   0x082dac04  strb r3, [r6, #0xf]
 *   0x082dac06  ldrh.w r3, [r2, #0x600]
 *   0x082dac0a  ldrb r3, [r6, #0xf]
 *   0x082dac0c  cmp r3, #0
 *   0x082dac0e  bne.w #0x82dad5a
 *   0x082dac12  ldrb r3, [r6, #0xe]
 *   0x082dac14  cmp r3, #0
 *   0x082dac16  beq.w #0x82dad54
 *   0x082dac1a  orr r4, r1, #5
 *   0x082dac1e  bl #0x8309650
 *   0x082dac22  b #0x82dad4e
 *   0x082dac24  tst.w r8, #0x200
 *   0x082dac28  beq #0x82dac30
 *   0x082dac2a  movs r3, #1
 *   0x082dac2c  strb r3, [r6, #0xf]
 *   0x082dac2e  b #0x82dac0a
 *   0x082dac30  movw r1, #0x1871
 *   0x082dac34  tst.w r8, r1
 *   0x082dac38  beq #0x82dacb4
 *   0x082dac3a  ldrh.w r2, [r2, #0x610]
 *   0x082dac3e  ubfx r2, r2, #7, #1
 *   0x082dac42  strb.w r2, [r0, #0xf7]
 *   0x082dac46  cbz r3, #0x82dac52
 *   0x082dac48  ldr r0, [r0, #0xc]
 *   0x082dac4a  ldrb r1, [r7]
 *   0x082dac4c  adds r0, #0x48
 *   0x082dac4e  bl #0x83093f0
 *   0x082dac52  movs r3, #0
 *   0x082dac54  strb.w r3, [r7, #0x62]
 *   0x082dac58  bl #0x830a0e0
 *   0x082dac5c  ldr r4, [pc, #0x108]
 *   0x082dac5e  ldr r2, [pc, #0x100]
 *   0x082dac60  ands r0, r4
 *   0x082dac62  str r0, [r7, #0x58]
 *   0x082dac64  ldrh.w r3, [r2, #0x608]
 *   0x082dac68  movw r1, #0x121
 *   0x082dac6c  tst r1, r3
 *   0x082dac6e  bne #0x82dac7c
 *   0x082dac70  bl #0x830a0e0
 *   0x082dac74  ldr r3, [r7, #0xc]
 *   0x082dac76  ldr r2, [pc, #0xe8]
 *   0x082dac78  ands r0, r4
 *   0x082dac7a  str r0, [r3, #0x50]
 *   0x082dac7c  ldrh.w sb, [r2, #0x610]
 *   0x082dac80  ldrh.w r3, [r2, #0x610]
 *   0x082dac84  ldrb.w sl, [r5, #0x10]
 *   0x082dac88  ubfx r3, r3, #8, #1
 *   0x082dac8c  strb r3, [r6, #0xe]
 *   0x082dac8e  ldrh.w r1, [r2, #0x608]
 *   0x082dac92  movw r4, #0x4004
 *   0x082dac96  ands r4, r1
 *   0x082dac98  ubfx sb, sb, #9, #1
 *   0x082dac9c  beq #0x82dacfa
 *   0x082dac9e  movs r3, #1
 *   0x082daca0  movs r2, #2
 *   0x082daca2  cmp sl, sb
 *   0x082daca4  strb r3, [r6, #0xc]
 *   0x082daca6  strb r2, [r6, #0x11]
 *   0x082daca8  bne #0x82dacb8
 *   0x082dacaa  cmp.w fp, #0
 *   0x082dacae  beq #0x82dacb8
 *   0x082dacb0  strb r3, [r6, #0x10]
 *   0x082dacb2  strb r3, [r5, #0xd]
 *   0x082dacb4  movs r1, #0
 *   0x082dacb6  b #0x82dac0a
 *   0x082dacb8  movw r1, #0x1830
 *   0x082dacbc  ands.w r8, r8, r1
 *   0x082dacc0  beq #0x82dacca
 *   0x082dacc2  movs r3, #0
 *   0x082dacc4  strb r3, [r5, #0xd]
 *   0x082dacc6  movs r1, #0x40
 *   0x082dacc8  b #0x82dac0a
 *   0x082dacca  ldr.w r3, [r7, #0x164]
 *   0x082dacce  cmp r3, #0x33
 *   0x082dacd0  bls #0x82dace4
 *   0x082dacd2  ldr r3, [pc, #0x8c]
 *   0x082dacd4  ldrb.w r3, [r3, #0x1d4]
 *   0x082dacd8  tst.w r3, #6
 *   0x082dacdc  beq #0x82dace4
 *   0x082dacde  strb.w r8, [r5, #0xd]
 *   0x082dace2  b #0x82dacc6
 *   0x082dace4  movs r3, #1
 *   0x082dace6  strb r3, [r5, #0xd]
 *   0x082dace8  strb.w sb, [r5, #0x10]
 *   0x082dacec  bl #0x82daacc
 *   0x082dacf0  ldrb r3, [r6, #0xe]
 *   0x082dacf2  cbnz r3, #0x82dad48
 *   0x082dacf4  orr r0, r0, #2
 *   0x082dacf8  b #0x82dad4c
 *   0x082dacfa  ldrh.w r1, [r2, #0x608]
 *   0x082dacfe  ands r8, r1, #0x80
 *   0x082dad02  beq #0x82dad1a
 *   0x082dad04  mov r2, r4
 *   0x082dad06  mov r1, r4
 *   0x082dad08  mov r0, r7
 *   0x082dad0a  bl #0x83097b0
 *   0x082dad0e  movs r3, #2
 *   0x082dad10  cmp sl, sb
 *   0x082dad12  strb r3, [r6, #0x11]
 *   0x082dad14  beq #0x82dacb4
 *   0x082dad16  strb r4, [r5, #0xd]
 *   0x082dad18  b #0x82dacb4
 *   0x082dad1a  ldrh.w r3, [r2, #0x608]
 *   0x082dad1e  ands r1, r3, #0x52
 *   0x082dad22  beq #0x82dad3c
 *   0x082dad24  mov r2, r8
 *   0x082dad26  mov r1, r8
 *   0x082dad28  mov r0, r7
 *   0x082dad2a  bl #0x83097b0
 *   0x082dad2e  movs r3, #1
 *   0x082dad30  cmp sl, sb
 *   0x082dad32  strb r3, [r6, #0x11]
 *   0x082dad34  beq #0x82dacb4
 *   0x082dad36  strb.w r8, [r5, #0xd]
 *   0x082dad3a  b #0x82dacb4
 *   0x082dad3c  ldrh.w r3, [r2, #0x608]
 *   0x082dad40  lsls r3, r3, #0x1c
 *   0x082dad42  bpl #0x82dacb4
 *   0x082dad44  strb r1, [r5, #0xd]
 *   0x082dad46  b #0x82dac0a
 *   0x082dad48  orr r0, r0, #1
 *   0x082dad4c  uxtb r4, r0
 *   0x082dad4e  mov r0, r4
 *   0x082dad50  pop.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082dad54  orr r4, r1, #6
 *   0x082dad58  b #0x82dac1e
 *   0x082dad5a  movs r4, #0
 *   0x082dad5c  b #0x82dac1e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082daacc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083093f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083097b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082dabdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082dabdc;
L082dabdc:
    *(uint32_t *)(_frame + 984) = r3;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r11 = r2;
    r2 = 0xB0010000u;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r6 = 0x14245CB0u;
    r8 = r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r1 = (r1 >> 7) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17)) = (uint8_t)r1;
    r1 = (r8 & 0x0000000Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    if (fZ) goto L082dac24;
L082dabfc:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1536));
L082dac0a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dad5a;
L082dac12:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dad54;
L082dac1a:
    r4 = (r1 | 0x00000005u);
L082dac1e:
    r0 = ext_08309650(r0, r1, r2, r3);
    goto L082dad4e;
L082dac24:
    _res = (r8 & 0x00000200u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dac30;
L082dac2a:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 15)) = (uint8_t)r3;
    goto L082dac0a;
L082dac30:
    r1 = 0x1871u;
    _res = (r8 & r1);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dacb4;
L082dac3a:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r2 = (r2 >> 7) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 247)) = (uint8_t)r2;
    if (r3 == 0) goto L082dac52;
L082dac48:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083093f0(r0, r1, r2, r3);
L082dac52:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 98)) = (uint8_t)r3;
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    r4 = 0x0FFFFFFCu;
    r2 = 0xB0010000u;
    r0 = (r0 & r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 88)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r1 = 0x0121u;
    _res = (r1 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082dac7c;
L082dac70:
    r0 = ext_0830a0e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 12));
    r2 = 0xB0010000u;
    r0 = (r0 & r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r0;
L082dac7c:
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1552));
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16));
    r3 = (r3 >> 8) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14)) = (uint8_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r4 = 0x4004u;
    r4 = (r4 & r1);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = (r9 >> 9) & 0x00000001u;
    if (fZ) goto L082dacfa;
L082dac9e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r2;
    if (!fZ) goto L082dacb8;
L082dacaa:
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dacb8;
L082dacb0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
L082dacb4:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dac0a;
L082dacb8:
    r1 = 0x1830u;
    r8 = (r8 & r1);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dacca;
L082dacc2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
L082dacc6:
    r1 = 0x00000040u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dac0a;
L082dacca:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 356));
    { int64_t _d = (int64_t)(r3) - (0x00000033u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000033u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082dace4;
L082dacd2:
    r3 = 0xB0010000u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 468));
    _res = (r3 & 0x00000006u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dace4;
L082dacde:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r8;
    goto L082dacc6;
L082dace4:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint8_t)r9;
    r0 = ext_082daacc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 14));
    if (r3 != 0) goto L082dad48;
L082dacf4:
    r0 = (r0 | 0x00000002u);
    goto L082dad4c;
L082dacfa:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r8 = (r1 & 0x00000080u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dad1a;
L082dad04:
    r2 = r4;
    r1 = r4;
    r0 = r7;
    r0 = ext_083097b0(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r3;
    if (fZ) goto L082dacb4;
L082dad16:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r4;
    goto L082dacb4;
L082dad1a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r1 = (r3 & 0x00000052u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082dad3c;
L082dad24:
    r2 = r8;
    r1 = r8;
    r0 = r7;
    r0 = ext_083097b0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r10) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (r9)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r3;
    if (fZ) goto L082dacb4;
L082dad36:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r8;
    goto L082dacb4;
L082dad3c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1544));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082dacb4;
L082dad44:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r1;
    goto L082dac0a;
L082dad48:
    r0 = (r0 | 0x00000001u);
L082dad4c:
    r4 = r0 & 0xFFu;
L082dad4e:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082dad54:
    r4 = (r1 | 0x00000006u);
    goto L082dac1e;
L082dad5a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082dac1e;
    return r0;
}
