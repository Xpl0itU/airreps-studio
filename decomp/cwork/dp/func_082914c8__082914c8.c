/*
 * func_082914c8 — S865 CM4 image, flash 0x082914C8, 268 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082914c8  push.w {r4, r5, r6, r7, r8, lr}
 *   0x082914cc  ldrb r3, [r1]
 *   0x082914ce  cmp r3, #4
 *   0x082914d0  mov r5, r0
 *   0x082914d2  mov r4, r1
 *   0x082914d4  beq #0x82914f6
 *   0x082914d6  bhi #0x82914ec
 *   0x082914d8  subs r3, #1
 *   0x082914da  cmp r3, #2
 *   0x082914dc  bhi #0x82914f0
 *   0x082914de  movs r3, #0
 *   0x082914e0  mov r2, r3
 *   0x082914e2  mov r1, r4
 *   0x082914e4  mov r0, r5
 *   0x082914e6  bl #0x8291f68
 *   0x082914ea  b #0x82914f0
 *   0x082914ec  cmp r3, #8
 *   0x082914ee  beq #0x82914de
 *   0x082914f0  movs r0, #0
 *   0x082914f2  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082914f6  ldr r3, [r1, #4]
 *   0x082914f8  cbz r3, #0x8291508
 *   0x082914fa  ldr r2, [pc, #0xd8]
 *   0x082914fc  movs r3, #0x81
 *   0x082914fe  add.w r1, r2, #0x55
 *   0x08291502  movs r0, #0
 *   0x08291504  bl #0x81fc7fc
 *   0x08291508  ldr.w r8, [r4, #8]
 *   0x0829150c  ldrh.w r6, [r8, #6]
 *   0x08291510  ldrb.w r0, [r8, r6]
 *   0x08291514  ands r2, r0, #0xc
 *   0x08291518  add.w r7, r8, r6
 *   0x0829151c  bne #0x82914f0
 *   0x0829151e  ldrh.w r3, [r8, #4]
 *   0x08291522  cmp r6, r3
 *   0x08291524  blo #0x8291530
 *   0x08291526  ldr r1, [pc, #0xb0]
 *   0x08291528  ldr r0, [pc, #0xb0]
 *   0x0829152a  bl #0x81fc33c
 *   0x0829152e  b #0x82914f0
 *   0x08291530  subs r3, r3, r6
 *   0x08291532  uxth r3, r3
 *   0x08291534  cmp r3, #2
 *   0x08291536  bhi #0x829153c
 *   0x08291538  ldr r1, [pc, #0xa4]
 *   0x0829153a  b #0x8291528
 *   0x0829153c  lsls r2, r0, #0x1f
 *   0x0829153e  bmi #0x8291550
 *   0x08291540  ldrh.w r1, [r7, #1]
 *   0x08291544  movw r2, #0xe11
 *   0x08291548  cmp r1, r2
 *   0x0829154a  bne #0x8291550
 *   0x0829154c  cmp r3, #3
 *   0x0829154e  bne #0x8291596
 *   0x08291550  ldr r1, [pc, #0x90]
 *   0x08291552  ldr r0, [pc, #0x88]
 *   0x08291554  movs r2, #0
 *   0x08291556  bl #0x81fc310
 *   0x0829155a  ldrb.w r3, [r8, r6]
 *   0x0829155e  ands r8, r3, #2
 *   0x08291562  bne #0x82914f0
 *   0x08291564  movs r0, #3
 *   0x08291566  lsrs r4, r3, #4
 *   0x08291568  bl #0x827bcec
 *   0x0829156c  lsls r3, r4, #4
 *   0x0829156e  orr r3, r3, #3
 *   0x08291572  mov r6, r0
 *   0x08291574  adds r1, r7, #1
 *   0x08291576  strb r3, [r0], #1
 *   0x0829157a  movs r2, #2
 *   0x0829157c  bl #0x8281b58
 *   0x08291580  mov r2, r8
 *   0x08291582  mov r1, r8
 *   0x08291584  adds r0, r6, #3
 *   0x08291586  bl #0x8309de0
 *   0x0829158a  movs r2, #3
 *   0x0829158c  mov r1, r6
 *   0x0829158e  mov r0, r5
 *   0x08291590  bl #0x82914c4
 *   0x08291594  b #0x82914f0
 *   0x08291596  lsls r3, r0, #0x1e
 *   0x08291598  lsr.w r1, r0, #4
 *   0x0829159c  bpl #0x82915c6
 *   0x0829159e  mov r0, r5
 *   0x082915a0  bl #0x8291a60
 *   0x082915a4  mov r2, r0
 *   0x082915a6  cbz r0, #0x82915bc
 *   0x082915a8  ldr r2, [r4, #8]
 *   0x082915aa  ldrh r3, [r2, #6]
 *   0x082915ac  adds r3, #3
 *   0x082915ae  strh r3, [r2, #6]
 *   0x082915b0  ldrb.w r2, [r8, r6]
 *   0x082915b4  lsrs r3, r2, #4
 *   0x082915b6  ubfx r2, r2, #1, #1
 *   0x082915ba  b #0x82914e2
 *   0x082915bc  ldr r1, [pc, #0x28]
 *   0x082915be  ldr r0, [pc, #0x1c]
 *   0x082915c0  bl #0x81fc310
 *   0x082915c4  b #0x82914f0
 *   0x082915c6  ldrb.w r3, [r5, #0x42]
 *   0x082915ca  bfi r3, r1, #4, #4
 *   0x082915ce  strb.w r3, [r5, #0x42]
 *   0x082915d2  b #0x82915a8
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bcec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291a60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08291f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082914c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082914c8;
L082914c8:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r4 = r1;
    if (fZ) goto L082914f6;
L082914d6:
    if ((fC && !fZ)) goto L082914ec;
L082914d8:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082914f0;
L082914de:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
L082914e2:
    r1 = r4;
    r0 = r5;
    r0 = ext_08291f68(r0, r1, r2, r3);
    goto L082914f0;
L082914ec:
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082914de;
L082914f0:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082914f6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    if (r3 == 0) goto L08291508;
L082914fa:
    r2 = 0x060E28FBu;
    r3 = 0x00000081u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x00000055u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08291508:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 6));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r6));
    r2 = (r0 & 0x0000000Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r8 + r6;
    if (!fZ) goto L082914f0;
L0829151e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 4));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08291530;
L08291526:
    r1 = 0x06033E34u;
L08291528:
    r0 = 0x0830F7E3u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    goto L082914f0;
L08291530:
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829153c;
L08291538:
    r1 = 0x06033DF5u;
    goto L08291528;
L0829153c:
    r2 = sh_lsl(r0, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08291550;
L08291540:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r2 = 0x0E11u;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291550;
L0829154c:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291596;
L08291550:
    r1 = 0x06033DB2u;
    r0 = 0x0830F7E3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r6));
    r8 = (r3 & 0x00000002u);
    _res = r8;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082914f0;
L08291564:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = sh_lsr(r3, 0x00000004u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_0827bcec(r0, r1, r2, r3);
    r3 = sh_lsl(r4, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | 0x00000003u);
    r6 = r0;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281b58(r0, r1, r2, r3);
    r2 = r8;
    r1 = r8;
    { uint64_t _s = (uint64_t)(r6) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r5;
    r0 = ext_082914c4(r0, r1, r2, r3);
    goto L082914f0;
L08291596:
    r3 = sh_lsl(r0, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r0 >> (0x00000004u & 0xFFu);
    if (!fN) goto L082915c6;
L0829159e:
    r0 = r5;
    r0 = ext_08291a60(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L082915bc;
L082915a8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6));
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r6));
    r3 = sh_lsr(r2, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 >> 1) & 0x00000001u;
    goto L082914e2;
L082915bc:
    r1 = 0x06033D6Cu;
    r0 = 0x0830F7E3u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L082914f0;
L082915c6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 66));
    r3 = (r3 & ~0x000000F0u) | ((r1 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 66)) = (uint8_t)r3;
    goto L082915a8;
    return r0;
}
