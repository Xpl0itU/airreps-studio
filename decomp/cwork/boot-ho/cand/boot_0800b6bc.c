/*
 * boot_0800b6bc — boot region, flash 0x0800B6BC, entry of shared-body
 * unit span [0x0800B6BC, 0x0800B7B8).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800b6bc  cmp r0, #0x10
 *   0x0800b6be  push {r4, r5, lr}
 *   0x0800b6c0  and r5, r0, #0x1f
 *   0x0800b6c4  bls #0x800b6f8
 *   0x0800b6c6  sub.w r3, r0, #0x20
 *   0x0800b6ca  cmp r3, #0x16
 *   0x0800b6cc  bls #0x800b700
 *   0x0800b6ce  sub.w r3, r0, #0x40
 *   0x0800b6d2  cmp r3, #0x1d
 *   0x0800b6d4  bls #0x800b708
 *   0x0800b6d6  sub.w r3, r0, #0x80
 *   0x0800b6da  cmp r3, #0x15
 *   0x0800b6dc  bls #0x800b710
 *   0x0800b6de  cmp r0, #0xa0
 *   0x0800b6e0  beq #0x800b718
 *   0x0800b6e2  cmp r0, #0xd0
 *   0x0800b6e4  bne #0x800b760
 *   0x0800b6e6  ldr r3, [pc, #0x84]
 *   0x0800b6e8  ldr r4, [pc, #0x84]
 *   0x0800b6ea  ldr r2, [pc, #0x88]
 *   0x0800b6ec  cbnz r1, #0x800b720
 *   0x0800b6ee  ldr r0, [r4]
 *   0x0800b6f0  lsrs r0, r5
 *   0x0800b6f2  and r0, r0, #1
 *   0x0800b6f6  pop {r4, r5, pc}
 *   0x0800b6f8  ldr r3, [pc, #0x7c]
 *   0x0800b6fa  ldr r4, [pc, #0x80]
 *   0x0800b6fc  ldr r2, [pc, #0x80]
 *   0x0800b6fe  b #0x800b6ec
 *   0x0800b700  ldr r3, [pc, #0x80]
 *   0x0800b702  ldr r4, [pc, #0x84]
 *   0x0800b704  ldr r2, [pc, #0x84]
 *   0x0800b706  b #0x800b6ec
 *   0x0800b708  ldr r3, [pc, #0x84]
 *   0x0800b70a  ldr r4, [pc, #0x88]
 *   0x0800b70c  ldr r2, [pc, #0x88]
 *   0x0800b70e  b #0x800b6ec
 *   0x0800b710  ldr r3, [pc, #0x88]
 *   0x0800b712  ldr r4, [pc, #0x8c]
 *   0x0800b714  ldr r2, [pc, #0x8c]
 *   0x0800b716  b #0x800b6ec
 *   0x0800b718  ldr r3, [pc, #0x8c]
 *   0x0800b71a  ldr r4, [pc, #0x90]
 *   0x0800b71c  ldr r2, [pc, #0x90]
 *   0x0800b71e  b #0x800b6ec
 *   0x0800b720  cmp r1, #1
 *   0x0800b722  bne #0x800b730
 *   0x0800b724  ldr r0, [r2]
 *   0x0800b726  lsls r1, r5
 *   0x0800b728  orrs r1, r0
 *   0x0800b72a  str r1, [r2]
 *   0x0800b72c  movs r0, #0
 *   0x0800b72e  b #0x800b6f6
 *   0x0800b730  cmp r1, #2
 *   0x0800b732  bne #0x800b72c
 *   0x0800b734  ldr r1, [pc, #0x7c]
 *   0x0800b736  movs r2, #0
 *   0x0800b738  add.w r4, r1, r2, lsl #1
 *   0x0800b73c  ldrh.w r4, [r4, #0x464]
 *   0x0800b740  cmp r4, r0
 *   0x0800b742  beq #0x800b766
 *   0x0800b744  adds r2, #1
 *   0x0800b746  uxtb r2, r2
 *   0x0800b748  add.w r4, r1, r2, lsl #1
 *   0x0800b74c  ldrh.w r4, [r4, #0x464]
 *   0x0800b750  cmp r4, #0xd7
 *   0x0800b752  bne #0x800b738
 *   0x0800b754  ldr r0, [r3]
 *   0x0800b756  movs r1, #1
 *   0x0800b758  lsls r1, r5
 *   0x0800b75a  orrs r1, r0
 *   0x0800b75c  str r1, [r3]
 *   0x0800b75e  b #0x800b72c
 *   0x0800b760  mvn r0, #1
 *   0x0800b764  b #0x800b6f6
 *   0x0800b766  mov.w r0, #-1
 *   0x0800b76a  b #0x800b6f6
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>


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
__attribute__((section(".text.func_0800b6bc"), used))
uint32_t boot_0800b6bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800b6bc;
L0800b6bc:
    { int64_t _d = (int64_t)(r0) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000010u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = (r0 & 0x0000001Fu);
    if ((!fC || fZ)) goto L0800b6f8;
L0800b6c6:
    r3 = r0 - 0x00000020u;
    { int64_t _d = (int64_t)(r3) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000016u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800b700;
L0800b6ce:
    r3 = r0 - 0x00000040u;
    { int64_t _d = (int64_t)(r3) - (0x0000001Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Du)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800b708;
L0800b6d6:
    r3 = r0 - 0x00000080u;
    { int64_t _d = (int64_t)(r3) - (0x00000015u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000015u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800b710;
L0800b6de:
    { int64_t _d = (int64_t)(r0) - (0x000000A0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000A0u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b718;
L0800b6e2:
    { int64_t _d = (int64_t)(r0) - (0x000000D0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x000000D0u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b760;
L0800b6e6:
    r3 = 0xA2220370u;
    r4 = 0xA2220360u;
    r2 = 0xA2220380u;
L0800b6ec:
    if (r1 != 0) goto L0800b720;
L0800b6ee:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = sh_lsr(r0, r5);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = (r0 & 0x00000001u);
L0800b6f6:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800b6f8:
    r3 = 0xA2030B10u;
    r4 = 0xA2030B00u;
    r2 = 0xA2030B20u;
    goto L0800b6ec;
L0800b700:
    r3 = 0xA2030B40u;
    r4 = 0xA2030B30u;
    r2 = 0xA2030B50u;
    goto L0800b6ec;
L0800b708:
    r3 = 0xA2030B70u;
    r4 = 0xA2030B60u;
    r2 = 0xA2030B80u;
    goto L0800b6ec;
L0800b710:
    r3 = 0xA2220310u;
    r4 = 0xA2220300u;
    r2 = 0xA2220320u;
    goto L0800b6ec;
L0800b718:
    r3 = 0xA2220340u;
    r4 = 0xA2220330u;
    r2 = 0xA2220350u;
    goto L0800b6ec;
L0800b720:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b730;
L0800b724:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = sh_lsl(r1, r5);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 | r0);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r1;
L0800b72c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800b6f6;
L0800b730:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b72c;
L0800b734:
    r1 = 0x04005B6Cu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800b738:
    r4 = r1 + sh_lsl(r2, 1u);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1124));
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b766;
L0800b744:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFu;
    r4 = r1 + sh_lsl(r2, 1u);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1124));
    { int64_t _d = (int64_t)(r4) - (0x000000D7u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000000D7u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b738;
L0800b754:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsl(r1, r5);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 | r0);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r1;
    goto L0800b72c;
L0800b760:
    r0 = ~0x00000001u;
    goto L0800b6f6;
L0800b766:
    r0 = 0xFFFFFFFFu;
    goto L0800b6f6;
    return r0;
}
