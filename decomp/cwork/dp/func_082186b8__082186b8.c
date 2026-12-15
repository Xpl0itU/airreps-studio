/*
 * func_082186b8 — S865 CM4 image, flash 0x082186B8, 458 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082186b8  push.w {r0, r1, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x082186bc  mov r5, r0
 *   0x082186be  mov r6, r1
 *   0x082186c0  cmp r0, #0xf
 *   0x082186c2  bhi #0x821875a
 *   0x082186c4  tbb [pc, r0]
 *   0x082186d8  ldr r2, [pc, #0x1a8]
 *   0x082186da  movs r4, #0
 *   0x082186dc  mov r3, r2
 *   0x082186de  cmp r4, #8
 *   0x082186e0  beq #0x821875a
 *   0x082186e2  ldrh.w r1, [r2, #0x1e2]
 *   0x082186e6  lsls r1, r1, #0x1e
 *   0x082186e8  add.w r2, r2, #0xa8
 *   0x082186ec  bne #0x8218792
 *   0x082186ee  adds r4, #1
 *   0x082186f0  b #0x82186de
 *   0x082186f2  ldr r2, [pc, #0x190]
 *   0x082186f4  movs r4, #0
 *   0x082186f6  mov r3, r2
 *   0x082186f8  cmp r4, #8
 *   0x082186fa  beq #0x821875a
 *   0x082186fc  ldr.w r1, [r2, #0x1f0]
 *   0x08218700  cbz r1, #0x8218706
 *   0x08218702  cmp r1, r6
 *   0x08218704  beq #0x8218792
 *   0x08218706  adds r4, #1
 *   0x08218708  adds r2, #0xa8
 *   0x0821870a  b #0x82186f8
 *   0x0821870c  ldr r2, [pc, #0x174]
 *   0x0821870e  movs r4, #0
 *   0x08218710  mov r3, r2
 *   0x08218712  cmp r4, #8
 *   0x08218714  beq #0x821875a
 *   0x08218716  ldr.w r1, [r2, #0x274]
 *   0x0821871a  cbz r1, #0x821872e
 *   0x0821871c  ldr.w r0, [r2, #0x1f0]
 *   0x08218720  cbz r0, #0x821872e
 *   0x08218722  ldrb r0, [r0, #8]
 *   0x08218724  cmp r0, #3
 *   0x08218726  bne #0x821872e
 *   0x08218728  ldr r0, [r6]
 *   0x0821872a  cmp r1, r0
 *   0x0821872c  beq #0x8218792
 *   0x0821872e  adds r4, #1
 *   0x08218730  adds r2, #0xa8
 *   0x08218732  b #0x8218712
 *   0x08218734  ldr r2, [pc, #0x14c]
 *   0x08218736  movs r4, #0
 *   0x08218738  mov r3, r2
 *   0x0821873a  cmp r4, #8
 *   0x0821873c  beq #0x821875a
 *   0x0821873e  ldr.w r1, [r2, #0x240]
 *   0x08218742  cbz r1, #0x821874a
 *   0x08218744  ldr r0, [r6]
 *   0x08218746  cmp r1, r0
 *   0x08218748  beq #0x8218792
 *   0x0821874a  adds r4, #1
 *   0x0821874c  adds r2, #0xa8
 *   0x0821874e  b #0x821873a
 *   0x08218750  ldr r2, [pc, #0x130]
 *   0x08218752  movs r4, #0
 *   0x08218754  mov r3, r2
 *   0x08218756  cmp r4, #8
 *   0x08218758  bne #0x8218786
 *   0x0821875a  movs r4, #0
 *   0x0821875c  b #0x82187d8
 *   0x0821875e  ldr r3, [pc, #0x124]
 *   0x08218760  ldr r1, [r3, #4]
 *   0x08218762  movs r2, #9
 *   0x08218764  subs r2, #1
 *   0x08218766  beq #0x821875a
 *   0x08218768  ldr.w r0, [r3, #0x238]
 *   0x0821876c  cbnz r0, #0x8218782
 *   0x0821876e  ldr.w r0, [r3, #0x240]
 *   0x08218772  cbnz r0, #0x8218782
 *   0x08218774  add.w r4, r3, #0x1d8
 *   0x08218778  cmp r1, r4
 *   0x0821877a  beq #0x8218782
 *   0x0821877c  ldr.w r0, [r3, #0x274]
 *   0x08218780  cbz r0, #0x82187d8
 *   0x08218782  adds r3, #0xa8
 *   0x08218784  b #0x8218764
 *   0x08218786  ldr.w r1, [r2, #0x238]
 *   0x0821878a  cbz r1, #0x821879e
 *   0x0821878c  ldr r0, [r6]
 *   0x0821878e  cmp r1, r0
 *   0x08218790  bne #0x821879e
 *   0x08218792  movs r2, #0xa8
 *   0x08218794  mla r4, r2, r4, r3
 *   0x08218798  add.w r4, r4, #0x1d8
 *   0x0821879c  b #0x82187d8
 *   0x0821879e  adds r4, #1
 *   0x082187a0  adds r2, #0xa8
 *   0x082187a2  b #0x8218756
 *   0x082187a4  cmp r1, #0
 *   0x082187a6  beq #0x821875a
 *   0x082187a8  ldr r7, [pc, #0xd8]
 *   0x082187aa  mov.w r8, #0
 *   0x082187ae  mov r4, r7
 *   0x082187b0  mov.w sl, #0xa8
 *   0x082187b4  cmp.w r8, #8
 *   0x082187b8  beq #0x821875a
 *   0x082187ba  ldr.w r3, [r7, #0x238]
 *   0x082187be  cbz r3, #0x82187f0
 *   0x082187c0  movs r2, #6
 *   0x082187c2  add.w r1, r7, #0x1dc
 *   0x082187c6  mov r0, r6
 *   0x082187c8  mul sb, sl, r8
 *   0x082187cc  bl #0x83056a8
 *   0x082187d0  cbnz r0, #0x82187f0
 *   0x082187d2  add.w sb, sb, #0x1d8
 *   0x082187d6  add r4, sb
 *   0x082187d8  strd r5, r6, [sp]
 *   0x082187dc  ldr r1, [pc, #0xa8]
 *   0x082187de  ldr r0, [pc, #0xac]
 *   0x082187e0  mov r3, r4
 *   0x082187e2  movs r2, #3
 *   0x082187e4  bl #0x8309260
 *   0x082187e8  mov r0, r4
 *   0x082187ea  add sp, #8
 *   0x082187ec  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x082187f0  add.w r8, r8, #1
 *   0x082187f4  adds r7, #0xa8
 *   0x082187f6  b #0x82187b4
 *   0x082187f8  cmp r1, #0
 *   0x082187fa  beq #0x821875a
 *   0x082187fc  ldr r7, [pc, #0x84]
 *   0x082187fe  mov.w r8, #0
 *   0x08218802  mov r4, r7
 *   0x08218804  mov.w sl, #0xa8
 *   0x08218808  cmp.w r8, #8
 *   0x0821880c  beq #0x821875a
 *   0x0821880e  ldr.w r3, [r7, #0x240]
 *   0x08218812  cbz r3, #0x8218828
 *   0x08218814  movs r2, #6
 *   0x08218816  add.w r1, r7, #0x1dc
 *   0x0821881a  mov r0, r6
 *   0x0821881c  mul sb, sl, r8
 *   0x08218820  bl #0x83056a8
 *   0x08218824  cmp r0, #0
 *   0x08218826  beq #0x82187d2
 *   0x08218828  add.w r8, r8, #1
 *   0x0821882c  adds r7, #0xa8
 *   0x0821882e  b #0x8218808
 *   0x08218830  ldr r2, [pc, #0x50]
 *   0x08218832  uxtb r0, r1
 *   0x08218834  movs r4, #0
 *   0x08218836  mov r3, r2
 *   0x08218838  cmp r4, #8
 *   0x0821883a  beq #0x821875a
 *   0x0821883c  ldr.w r1, [r2, #0x274]
 *   0x08218840  cbz r1, #0x8218856
 *   0x08218842  ldrh.w r1, [r2, #0x1e2]
 *   0x08218846  lsls r7, r1, #0x1d
 *   0x08218848  bpl #0x8218856
 *   0x0821884a  ldr.w r1, [r2, #0x1f0]
 *   0x0821884e  cbz r1, #0x8218856
 *   0x08218850  ldrb r1, [r1, #8]
 *   0x08218852  cmp r1, r0
 *   0x08218854  beq #0x8218792
 *   0x08218856  adds r4, #1
 *   0x08218858  adds r2, #0xa8
 *   0x0821885a  b #0x8218838
 *   0x0821885c  ldr r2, [pc, #0x24]
 *   0x0821885e  uxtb r0, r1
 *   0x08218860  movs r4, #0
 *   0x08218862  mov r3, r2
 *   0x08218864  cmp r4, #8
 *   0x08218866  beq.w #0x821875a
 *   0x0821886a  ldr.w r1, [r2, #0x274]
 *   0x0821886e  cbz r1, #0x821887c
 *   0x08218870  ldr.w r1, [r2, #0x1f0]
 *   0x08218874  cbz r1, #0x821887c
 *   0x08218876  ldrb r1, [r1, #8]
 *   0x08218878  cmp r1, r0
 *   0x0821887a  beq #0x8218792
 *   0x0821887c  adds r4, #1
 *   0x0821887e  adds r2, #0xa8
 *   0x08218880  b #0x8218864
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082186b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082186b8;
L082186b8:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = r1;
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0821875a;
L082186c4:
    switch (r0) {
    case 0: goto L08218750;
    case 1: goto L08218734;
    case 2: goto L082187a4;
    case 3: goto L082187f8;
    case 4: goto L0821875a;
    case 5: goto L0821875e;
    case 6: goto L0821875a;
    case 7: goto L0821875a;
    case 8: goto L0821875a;
    case 9: goto L0821875a;
    case 10: goto L0821870c;
    case 11: goto L0821875a;
    case 12: goto L08218830;
    case 13: goto L0821885c;
    case 14: goto L082186f2;
    case 15: goto L082186d8;
    default: return r0; }
L082186d8:
    r2 = 0x14233170u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
L082186de:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L082186e2:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 482));
    r1 = sh_lsl(r1, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r2 + 0x000000A8u;
    if (!fZ) goto L08218792;
L082186ee:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L082186de;
L082186f2:
    r2 = 0x14233170u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
L082186f8:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L082186fc:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 496));
    if (r1 == 0) goto L08218706;
L08218702:
    { int64_t _d = (int64_t)(r1) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r6)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08218792;
L08218706:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L082186f8;
L0821870c:
    r2 = 0x14233170u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
L08218712:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L08218716:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 628));
    if (r1 == 0) goto L0821872e;
L0821871c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 496));
    if (r0 == 0) goto L0821872e;
L08218722:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821872e;
L08218728:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08218792;
L0821872e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08218712;
L08218734:
    r2 = 0x14233170u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
L0821873a:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L0821873e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 576));
    if (r1 == 0) goto L0821874a;
L08218744:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08218792;
L0821874a:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0821873a;
L08218750:
    r2 = 0x14233170u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
L08218756:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08218786;
L0821875a:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082187d8;
L0821875e:
    r3 = 0x14233170u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = 0x00000009u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08218764:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    if (fZ) goto L0821875a;
L08218768:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    if (r0 != 0) goto L08218782;
L0821876e:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 576));
    if (r0 != 0) goto L08218782;
L08218774:
    r4 = r3 + 0x000001D8u;
    { int64_t _d = (int64_t)(r1) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r4)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08218782;
L0821877c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 628));
    if (r0 == 0) goto L082187d8;
L08218782:
    { uint64_t _s = (uint64_t)(r3) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08218764;
L08218786:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 568));
    if (r1 == 0) goto L0821879e;
L0821878c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821879e;
L08218792:
    r2 = 0x000000A8u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r2 * r4 + r3;
    r4 = r4 + 0x000001D8u;
    goto L082187d8;
L0821879e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08218756;
L082187a4:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L082187a8:
    r7 = 0x14233170u;
    r8 = 0x00000000u;
    r4 = r7;
    r10 = 0x000000A8u;
L082187b4:
    { int64_t _d = (int64_t)(r8) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000008u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L082187ba:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 568));
    if (r3 == 0) goto L082187f0;
L082187c0:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7 + 0x000001DCu;
    r0 = r6;
    r9 = r10 * r8;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 != 0) goto L082187f0;
L082187d2:
    r9 = r9 + 0x000001D8u;
    r4 = r4 + r9;
L082187d8:
    *(volatile uint32_t *)((_frame + 984)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r6;
    r1 = 0x0607B8FFu;
    r0 = 0x08339484u;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082187f0:
    r8 = r8 + 0x00000001u;
    { uint64_t _s = (uint64_t)(r7) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082187b4;
L082187f8:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L082187fc:
    r7 = 0x14233170u;
    r8 = 0x00000000u;
    r4 = r7;
    r10 = 0x000000A8u;
L08218808:
    { int64_t _d = (int64_t)(r8) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000008u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L0821880e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 576));
    if (r3 == 0) goto L08218828;
L08218814:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7 + 0x000001DCu;
    r0 = r6;
    r9 = r10 * r8;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082187d2;
L08218828:
    r8 = r8 + 0x00000001u;
    { uint64_t _s = (uint64_t)(r7) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L08218808;
L08218830:
    r2 = 0x14233170u;
    r0 = r1 & 0xFFu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
L08218838:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L0821883c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 628));
    if (r1 == 0) goto L08218856;
L08218842:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 482));
    r7 = sh_lsl(r1, 0x0000001Du);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08218856;
L0821884a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 496));
    if (r1 == 0) goto L08218856;
L08218850:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08218792;
L08218856:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08218838;
L0821885c:
    r2 = 0x14233170u;
    r0 = r1 & 0xFFu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2;
L08218864:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821875a;
L0821886a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 628));
    if (r1 == 0) goto L0821887c;
L08218870:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 496));
    if (r1 == 0) goto L0821887c;
L08218876:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08218792;
L0821887c:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x000000A8u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x000000A8u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08218864;
    return r0;
}
