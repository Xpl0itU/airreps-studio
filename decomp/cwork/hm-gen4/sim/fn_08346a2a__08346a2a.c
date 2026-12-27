/*
 * fn_08346a2a — S865 CM4 image, flash 0x08346A2A, 96936 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08346a2a  strb r3, [r4]
 *   0x08346a2c  bl #0x8351e18
 *   0x08346a30  strb r5, [r4]
 *   0x08346a32  bl #0x83663b8
 *   0x08346a36  bl #0x8365fc8
 *   0x08346a3a  bl #0x83469dc
 *   0x08346a3e  pop.w {r3, r4, r5, lr}
 *   0x08346a42  b.w #0x835e470
 *   0x0835e470  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, lr}
 *   0x0835e474  ldr r3, [pc, #0x5c]
 *   0x0835e476  ldr r5, [pc, #0x60]
 *   0x0835e478  ldr.w sb, [r3]
 *   0x0835e47c  ldr r3, [r5]
 *   0x0835e47e  cmp sb, r3
 *   0x0835e480  beq #0x835e4c8
 *   0x0835e482  ldr r6, [pc, #0x58]
 *   0x0835e484  movs r7, #8
 *   0x0835e486  cmp r3, sb
 *   0x0835e488  beq #0x835e4c6
 *   0x0835e48a  cmp r3, #0x40
 *   0x0835e48c  it hs
 *   0x0835e48e  movs r3, #0
 *   0x0835e490  ldr.w r1, [r6, r3, lsl #2]
 *   0x0835e494  cmp r1, #0xfe
 *   0x0835e496  beq #0x835e4ce
 *   0x0835e498  add.w r8, r3, #3
 *   0x0835e49c  cmp.w r8, #0x3f
 *   0x0835e4a0  bhi #0x835e4ce
 *   0x0835e4a2  adds r2, r3, #1
 *   0x0835e4a4  adds r3, #2
 *   0x0835e4a6  ldr.w r2, [r6, r2, lsl #2]
 *   0x0835e4aa  ldr.w r4, [r6, r3, lsl #2]
 *   0x0835e4ae  add.w r3, r6, r8, lsl #2
 *   0x0835e4b2  str r3, [sp]
 *   0x0835e4b4  uxtb r1, r1
 *   0x0835e4b6  mov r3, r4
 *   0x0835e4b8  movs r0, #1
 *   0x0835e4ba  bl #0x83665b8
 *   0x0835e4be  add.w r3, r8, r4
 *   0x0835e4c2  subs r7, #1
 *   0x0835e4c4  bne #0x835e486
 *   0x0835e4c6  str r3, [r5]
 *   0x0835e4c8  add sp, #0xc
 *   0x0835e4ca  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0835e4ce  movs r3, #0
 *   0x0835e4d0  b #0x835e4c2
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083469dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08351e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08365fc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083663b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083665b8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08346a2a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08346a2a;
L08346a2a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r0 = ext_08351e18(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r5;
    r0 = ext_083663b8(r0, r1, r2, r3);
    r0 = ext_08365fc8(r0, r1, r2, r3);
    r0 = ext_083469dc(r0, r1, r2, r3);
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L0835e470;
L0835e470:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = r6;
    *(uint32_t *)(_frame + 1024) = r7;
    *(uint32_t *)(_frame + 1028) = r8;
    *(uint32_t *)(_frame + 1032) = r9;
    *(uint32_t *)(_frame + 1036) = lr_;
    r3 = 0x14245FF8u;
    r5 = 0x14245FF4u;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835e4c8;
L0835e482:
    r6 = 0x14245EF0u;
    r7 = 0x00000008u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835e486:
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835e4c6;
L0835e48a:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r3 = 0x00000000u;
    }
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r3 << 2)));
    { int64_t _d = (int64_t)(r1) - (0x000000FEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FEu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835e4ce;
L0835e498:
    r8 = r3 + 0x00000003u;
    { int64_t _d = (int64_t)(r8) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x0000003Fu)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0835e4ce;
L0835e4a2:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r2 << 2)));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r3 << 2)));
    r3 = r6 + sh_lsl(r8, 2u);
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r1 = r1 & 0xFFu;
    r3 = r4;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083665b8(r0, r1, r2, r3);
    r3 = r8 + r4;
L0835e4c2:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    if (!fZ) goto L0835e486;
L0835e4c6:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
L0835e4c8:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    r6 = *(uint32_t *)(_frame + 1020);
    r7 = *(uint32_t *)(_frame + 1024);
    r8 = *(uint32_t *)(_frame + 1028);
    r9 = *(uint32_t *)(_frame + 1032);
    return r0;
L0835e4ce:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835e4c2;
    return r0;
}
