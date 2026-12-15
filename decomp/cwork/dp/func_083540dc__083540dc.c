/*
 * func_083540dc — S865 CM4 image, flash 0x083540DC, 666 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x083540dc  push.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x083540e0  mov r4, r0
 *   0x083540e2  ldrb r0, [r0]
 *   0x083540e4  ldr r6, [pc, #0x290]
 *   0x083540e6  bl #0x834aef4
 *   0x083540ea  ldr r3, [pc, #0x290]
 *   0x083540ec  ldrb r2, [r3]
 *   0x083540ee  mov r5, r0
 *   0x083540f0  mov r8, r3
 *   0x083540f2  cbnz r2, #0x8354138
 *   0x083540f4  movs r7, #1
 *   0x083540f6  ldr r3, [r4, #0xc]
 *   0x083540f8  ldr.w sb, [r3, #0x5c]
 *   0x083540fc  bl #0x835dc08
 *   0x08354100  cmp r0, #0
 *   0x08354102  beq #0x8354176
 *   0x08354104  movs r3, #1
 *   0x08354106  movw r2, #0x100c
 *   0x0835410a  ldrb r2, [r6, r2]
 *   0x0835410c  cmp r2, #0
 *   0x0835410e  bne.w #0x8354368
 *   0x08354112  cmp r3, #0
 *   0x08354114  beq.w #0x8354368
 *   0x08354118  ldr r3, [pc, #0x264]
 *   0x0835411a  ldrb r3, [r3, #0xb]
 *   0x0835411c  cbz r3, #0x8354124
 *   0x0835411e  adds r5, #4
 *   0x08354120  bic r5, r5, #0xf0000000
 *   0x08354124  ldrh r0, [r4, #0x1a]
 *   0x08354126  str r5, [r4, #0x28]
 *   0x08354128  adds r0, #1
 *   0x0835412a  ldr r3, [r4, #0xc]
 *   0x0835412c  sub.w r5, r5, r0, lsl #2
 *   0x08354130  bic r5, r5, #0xf0000000
 *   0x08354134  str r5, [r3, #0x5c]
 *   0x08354136  b #0x8354368
 *   0x08354138  ldr r3, [pc, #0x248]
 *   0x0835413a  ldrb r2, [r4]
 *   0x0835413c  ldrb r3, [r3]
 *   0x0835413e  cmp r2, r3
 *   0x08354140  bne #0x83540f4
 *   0x08354142  movw r3, #0x101c
 *   0x08354146  ldr r3, [r6, r3]
 *   0x08354148  ldrh r2, [r3, #0x16]
 *   0x0835414a  cmp r2, #0xff
 *   0x0835414c  bne #0x83540f4
 *   0x0835414e  ldrh r3, [r3, #0x18]
 *   0x08354150  cmp r3, #0xaa
 *   0x08354152  bne #0x83540f4
 *   0x08354154  ldr r0, [pc, #0x230]
 *   0x08354156  bl #0x83472b8
 *   0x0835415a  cbnz r0, #0x835416a
 *   0x0835415c  ldr r0, [pc, #0x22c]
 *   0x0835415e  bl #0x83472b8
 *   0x08354162  subs r7, r0, #0
 *   0x08354164  it ne
 *   0x08354166  movs r7, #1
 *   0x08354168  b #0x83540f6
 *   0x0835416a  ldr r0, [pc, #0x224]
 *   0x0835416c  bl #0x83472b8
 *   0x08354170  cmp r0, #2
 *   0x08354172  bne #0x83540f4
 *   0x08354174  b #0x835415c
 *   0x08354176  ldrb.w r3, [r4, #0x51]
 *   0x0835417a  cmp r3, #0
 *   0x0835417c  beq #0x8354234
 *   0x0835417e  movw r3, #0x100c
 *   0x08354182  ldrb r3, [r6, r3]
 *   0x08354184  cmp r3, #0
 *   0x08354186  bne #0x8354204
 *   0x08354188  ldr r0, [r4, #0x28]
 *   0x0835418a  mov r1, r5
 *   0x0835418c  bl #0x834aa1a
 *   0x08354190  cmp r0, #0
 *   0x08354192  beq #0x8354204
 *   0x08354194  ldrb.w r3, [r4, #0x14e]
 *   0x08354198  cbz r3, #0x83541a2
 *   0x0835419a  ldrb.w r3, [r4, #0x3a]
 *   0x0835419e  cmp r3, #0
 *   0x083541a0  bne #0x8354104
 *   0x083541a2  ldrb.w r3, [r6, #0xb8]
 *   0x083541a6  cmp r3, #1
 *   0x083541a8  bne #0x83541b0
 *   0x083541aa  ldrb.w r2, [r8]
 *   0x083541ae  cbz r2, #0x8354204
 *   0x083541b0  ldrb.w r2, [r4, #0x40]
 *   0x083541b4  cmp r2, #0
 *   0x083541b6  bne #0x8354264
 *   0x083541b8  ldrh r2, [r4, #0x38]
 *   0x083541ba  cmp.w r2, #0x200
 *   0x083541be  bne #0x8354264
 *   0x083541c0  ldr r2, [r4, #0xc]
 *   0x083541c2  ldrh r3, [r4, #0x1a]
 *   0x083541c4  ldr r0, [r2, #0x50]
 *   0x083541c6  ldr r1, [r4, #0x28]
 *   0x083541c8  add.w r0, r0, r3, lsl #2
 *   0x083541cc  bic r0, r0, #0xf0000000
 *   0x083541d0  bl #0x834aa1a
 *   0x083541d4  cbnz r0, #0x83541e8
 *   0x083541d6  ldrb.w r3, [r8]
 *   0x083541da  cmp r3, #0
 *   0x083541dc  beq #0x8354104
 *   0x083541de  ldr r3, [pc, #0x1a4]
 *   0x083541e0  ldrb r2, [r4]
 *   0x083541e2  ldrb r3, [r3]
 *   0x083541e4  cmp r2, r3
 *   0x083541e6  bne #0x8354104
 *   0x083541e8  ldr r3, [r4, #0x28]
 *   0x083541ea  ldrh r2, [r4, #0x1a]
 *   0x083541ec  add.w r3, r3, r2, lsl #2
 *   0x083541f0  bic r3, r3, #0xf0000000
 *   0x083541f4  str r3, [r4, #0x28]
 *   0x083541f6  ldrb.w r3, [r4, #0x38]
 *   0x083541fa  adds r3, #1
 *   0x083541fc  strb.w r3, [r4, #0x38]
 *   0x08354200  ldr r3, [r4, #0xc]
 *   0x08354202  str r5, [r3, #0x5c]
 *   0x08354204  ldr r3, [pc, #0x178]
 *   0x08354206  ldrb.w r2, [r8]
 *   0x0835420a  ldrb r1, [r3, #0xc]
 *   0x0835420c  orrs r2, r1
 *   0x0835420e  mov sb, r3
 *   0x08354210  beq #0x8354286
 *   0x08354212  mov.w r3, #-1
 *   0x08354216  str.w r3, [r4, #0x144]
 *   0x0835421a  movs r3, #0
 *   0x0835421c  strb.w r3, [r4, #0x14e]
 *   0x08354220  ldr r3, [pc, #0x170]
 *   0x08354222  ldrb r3, [r3]
 *   0x08354224  cmp r3, #2
 *   0x08354226  bne #0x83542b2
 *   0x08354228  adds r5, #6
 *   0x0835422a  bic r5, r5, #0xf0000000
 *   0x0835422e  str r5, [r4, #0x28]
 *   0x08354230  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x08354234  ldr r0, [pc, #0x150]
 *   0x08354236  bl #0x83472b8
 *   0x0835423a  cbz r0, #0x8354250
 *   0x0835423c  add.w r0, sb, #0x14
 *   0x08354240  mov r1, r5
 *   0x08354242  bic r0, r0, #0xf0000000
 *   0x08354246  bl #0x834aa1a
 *   0x0835424a  cmp r0, #0
 *   0x0835424c  beq #0x835417e
 *   0x0835424e  b #0x8354104
 *   0x08354250  ldr r0, [pc, #0x13c]
 *   0x08354252  bl #0x83472b8
 *   0x08354256  cmp r0, #1
 *   0x08354258  bls #0x835423c
 *   0x0835425a  ldrb.w r3, [r6, #0x2bc]
 *   0x0835425e  cmp r3, #0
 *   0x08354260  bne #0x835423c
 *   0x08354262  b #0x835417e
 *   0x08354264  cmp r3, #1
 *   0x08354266  beq #0x8354204
 *   0x08354268  ldr r3, [pc, #0x114]
 *   0x0835426a  ldrb r2, [r3, #0xf]
 *   0x0835426c  ldrb.w r3, [r6, #0x339]
 *   0x08354270  orrs r3, r2
 *   0x08354272  bne #0x8354204
 *   0x08354274  ldrb.w r3, [r4, #0x3a]
 *   0x08354278  cmp r3, #2
 *   0x0835427a  ittt ls
 *   0x0835427c  adds r3, r5, #6
 *   0x0835427e  bic r3, r3, #0xf0000000
 *   0x08354282  str r3, [r4, #0x28]
 *   0x08354284  b #0x8354204
 *   0x08354286  ldrb.w r3, [r6, #0xb8]
 *   0x0835428a  cmp r3, #1
 *   0x0835428c  bne #0x8354220
 *   0x0835428e  ldrb.w r1, [r6, #0x154]
 *   0x08354292  cmp r1, #0
 *   0x08354294  bne #0x8354220
 *   0x08354296  ldrb.w r2, [r4, #0x52]
 *   0x0835429a  cmp r2, #0xa
 *   0x0835429c  bls #0x8354220
 *   0x0835429e  ldr r2, [r4, #0xc]
 *   0x083542a0  ldrb.w r2, [r2, #0x24]
 *   0x083542a4  and r2, r2, #0xef
 *   0x083542a8  cmp r2, #0xd
 *   0x083542aa  bne #0x8354220
 *   0x083542ac  strb.w r1, [r4, #0x52]
 *   0x083542b0  b #0x8354106
 *   0x083542b2  ldr.w r3, [sb, #0xc]
 *   0x083542b6  bic r3, r3, #0xff0000
 *   0x083542ba  bic r3, r3, #0xff00
 *   0x083542be  cmp r3, #0
 *   0x083542c0  bne #0x8354372
 *   0x083542c2  ldrb.w r2, [sb, #0xb]
 *   0x083542c6  cbnz r2, #0x83542f2
 *   0x083542c8  ldr.w r8, [r4, #0x144]
 *   0x083542cc  ldr r3, [r4, #0xc]
 *   0x083542ce  cmp.w r8, #-1
 *   0x083542d2  ldr.w sl, [r3, #0x50]
 *   0x083542d6  bne #0x835430e
 *   0x083542d8  strd sl, r8, [r4, #0x144]
 *   0x083542dc  ldrb.w r3, [r4, #0x3a]
 *   0x083542e0  ldrb.w r2, [r4, #0x39]
 *   0x083542e4  adds r3, #1
 *   0x083542e6  uxtb r3, r3
 *   0x083542e8  cmp r2, #2
 *   0x083542ea  strb.w r3, [r4, #0x3a]
 *   0x083542ee  beq #0x835434a
 *   0x083542f0  movs r3, #1
 *   0x083542f2  ldrb.w r2, [r4, #0x40]
 *   0x083542f6  cmp r2, #0
 *   0x083542f8  beq.w #0x8354106
 *   0x083542fc  ldrb.w r2, [sb, #0xf]
 *   0x08354300  cmp r2, #0
 *   0x08354302  beq.w #0x8354106
 *   0x08354306  cmp r7, #0
 *   0x08354308  bne.w #0x8354104
 *   0x0835430c  b #0x8354106
 *   0x0835430e  ldr.w r3, [r4, #0x148]
 *   0x08354312  sub.w r2, r3, sl
 *   0x08354316  rsbs r3, r2, #0
 *   0x08354318  adcs r3, r2
 *   0x0835431a  add.w r0, r8, #0x40
 *   0x0835431e  strb.w r3, [r4, #0x14e]
 *   0x08354322  mov r1, sl
 *   0x08354324  bic r0, r0, #0xf0000000
 *   0x08354328  bl #0x834aa1a
 *   0x0835432c  cmp r0, #0
 *   0x0835432e  beq #0x83542dc
 *   0x08354330  sub.w r8, sl, r8
 *   0x08354334  strh.w r8, [r4, #0x14c]
 *   0x08354338  uxtah r8, sl, r8
 *   0x0835433c  bic r1, r8, #0xf0000000
 *   0x08354340  str.w sl, [r4, #0x144]
 *   0x08354344  str.w r1, [r4, #0x148]
 *   0x08354348  b #0x83542dc
 *   0x0835434a  ldrb.w r2, [r4, #0x40]
 *   0x0835434e  cbz r2, #0x8354368
 *   0x08354350  cmp r3, #1
 *   0x08354352  bls #0x8354368
 *   0x08354354  ldrb r0, [r4]
 *   0x08354356  ldr r3, [pc, #0x40]
 *   0x08354358  add.w r0, r0, r0, lsl #1
 *   0x0835435c  add.w r0, r3, r0, lsl #2
 *   0x08354360  bl #0x83472b8
 *   0x08354364  cmp r0, #0
 *   0x08354366  beq #0x83542f0
 *   0x08354368  mov r0, r4
 *   0x0835436a  pop.w {r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x0835436e  b.w #0x8348554
 *   0x08354372  movs r3, #0
 *   0x08354374  b #0x83542f2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083472b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834aa1a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834aef4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835dc08(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_083540dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L083540dc;
L083540dc:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = 0x04025B98u;
    r0 = ext_0834aef4(r0, r1, r2, r3);
    r3 = 0x142423EFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r5 = r0;
    r8 = r3;
    if (r2 != 0) goto L08354138;
L083540f4:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083540f6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92));
    r0 = ext_0835dc08(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08354176;
L08354104:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08354106:
    r2 = 0x100Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r2));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354368;
L08354112:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08354368;
L08354118:
    r3 = 0x14245CB0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    if (r3 == 0) goto L08354124;
L0835411e:
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & ~0xF0000000u);
L08354124:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r5 = r5 - sh_lsl(r0, 2u);
    r5 = (r5 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92)) = (uint32_t)r5;
    goto L08354368;
L08354138:
    r3 = 0x14208ADCu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083540f4;
L08354142:
    r3 = 0x101Cu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + r3));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083540f4;
L0835414e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    { int64_t _d = (int64_t)(r3) - (0x000000AAu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000AAu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083540f4;
L08354154:
    r0 = 0x14245E78u;
    r0 = ext_083472b8(r0, r1, r2, r3);
    if (r0 != 0) goto L0835416a;
L0835415c:
    r0 = 0x14245EA8u;
    r0 = ext_083472b8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000001u;
    }
    goto L083540f6;
L0835416a:
    r0 = 0x14245DA0u;
    r0 = ext_083472b8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083540f4;
L08354174:
    goto L0835415c;
L08354176:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 81));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08354234;
L0835417e:
    r3 = 0x100Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354204;
L08354188:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r1 = r5;
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08354204;
L08354194:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 334));
    if (r3 == 0) goto L083541a2;
L0835419a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 58));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354104;
L083541a2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 184));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083541b0;
L083541aa:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    if (r2 == 0) goto L08354204;
L083541b0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354264;
L083541b8:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(r2) - (0x00000200u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000200u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354264;
L083541c0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 80));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r0 = r0 + sh_lsl(r3, 2u);
    r0 = (r0 & ~0xF0000000u);
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    if (r0 != 0) goto L083541e8;
L083541d6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08354104;
L083541de:
    r3 = 0x14208ADCu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354104;
L083541e8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 26));
    r3 = r3 + sh_lsl(r2, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92)) = (uint32_t)r5;
L08354204:
    r3 = 0x14245CB0u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r3;
    if (fZ) goto L08354286;
L08354212:
    r3 = 0xFFFFFFFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 324)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 334)) = (uint8_t)r3;
L08354220:
    r3 = 0x14241A41u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L083542b2;
L08354228:
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r5;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L08354234:
    r0 = 0x14245E78u;
    r0 = ext_083472b8(r0, r1, r2, r3);
    if (r0 == 0) goto L08354250;
L0835423c:
    r0 = r9 + 0x00000014u;
    r1 = r5;
    r0 = (r0 & ~0xF0000000u);
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835417e;
L0835424e:
    goto L08354104;
L08354250:
    r0 = 0x14245DA0u;
    r0 = ext_083472b8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0835423c;
L0835425a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 700));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835423c;
L08354262:
    goto L0835417e;
L08354264:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08354204;
L08354268:
    r3 = 0x14245CB0u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 825));
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354204;
L08354274:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 58));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = r5 + 0x00000006u;
    }
    if ((!fC || fZ)) {
        r3 = (r3 & ~0xF0000000u);
    }
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
    }
    goto L08354204;
L08354286:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 184));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354220;
L0835428e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 340));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354220;
L08354296:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 82));
    { int64_t _d = (int64_t)(r2) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Au)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08354220;
L0835429e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 36));
    r2 = (r2 & 0x000000EFu);
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354220;
L083542ac:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 82)) = (uint8_t)r1;
    goto L08354106;
L083542b2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 12));
    r3 = (r3 & ~0x00FF0000u);
    r3 = (r3 & ~0x0000FF00u);
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354372;
L083542c2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 11));
    if (r2 != 0) goto L083542f2;
L083542c8:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 324));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r8) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0xFFFFFFFFu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    if (!fZ) goto L0835430e;
L083542d8:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 324)) = r10;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 324)) + 4) = r8;
L083542dc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 58));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 57));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 58)) = (uint8_t)r3;
    if (fZ) goto L0835434a;
L083542f0:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L083542f2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08354106;
L083542fc:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 15));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08354106;
L08354306:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08354104;
L0835430c:
    goto L08354106;
L0835430e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 328));
    r2 = r3 - r10;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r8 + 0x00000040u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 334)) = (uint8_t)r3;
    r1 = r10;
    r0 = (r0 & ~0xF0000000u);
    r0 = ext_0834aa1a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083542dc;
L08354330:
    r8 = r10 - r8;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 332)) = (uint16_t)r8;
    r8 = r10 + (r8 & 0xFFFFu);
    r1 = (r8 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 324)) = (uint32_t)r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 328)) = (uint32_t)r1;
    goto L083542dc;
L0835434a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    if (r2 == 0) goto L08354368;
L08354350:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08354368;
L08354354:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = 0x14245DACu;
    r0 = r0 + sh_lsl(r0, 1u);
    r0 = r3 + sh_lsl(r0, 2u);
    r0 = ext_083472b8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L083542f0;
L08354368:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08354372:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L083542f2;
    return r0;
}
