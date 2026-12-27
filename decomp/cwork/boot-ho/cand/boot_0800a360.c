/*
 * boot_0800a360 — boot region, flash 0x0800A360, entry of shared-body
 * unit span [0x0800A360, 0x0800A40C).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800a360  push {r0, r1, r2, r4, r5, lr}
 *   0x0800a362  add.w r0, r0, #-0x60000000
 *   0x0800a366  lsls r4, r1, #0x1e
 *   0x0800a368  add.w r0, r0, #0x70800
 *   0x0800a36c  beq #0x800a38e
 *   0x0800a36e  lsls r3, r1, #0x1f
 *   0x0800a370  bpl #0x800a3aa
 *   0x0800a372  add r4, sp, #4
 *   0x0800a374  cmp r2, #0
 *   0x0800a376  ble #0x800a38a
 *   0x0800a378  movs r3, #0
 *   0x0800a37a  b #0x800a3bc
 *   0x0800a37c  ldr r3, [r1], #4
 *   0x0800a380  str r3, [r0], #4
 *   0x0800a384  subs r3, r2, r1
 *   0x0800a386  cmp r3, #0
 *   0x0800a388  bgt #0x800a37c
 *   0x0800a38a  add sp, #0xc
 *   0x0800a38c  pop {r4, r5, pc}
 *   0x0800a38e  add r2, r1
 *   0x0800a390  b #0x800a384
 *   0x0800a392  ldrh r3, [r1, #-0x4]
 *   0x0800a396  strh.w r3, [sp, #4]
 *   0x0800a39a  ldrh r3, [r1, #-0x2]
 *   0x0800a39e  strh.w r3, [sp, #6]
 *   0x0800a3a2  ldr r3, [sp, #4]
 *   0x0800a3a4  str r3, [r0], #4
 *   0x0800a3a8  subs r2, #4
 *   0x0800a3aa  cmp r2, #0
 *   0x0800a3ac  add.w r1, r1, #4
 *   0x0800a3b0  bgt #0x800a392
 *   0x0800a3b2  b #0x800a38a
 *   0x0800a3b4  ldrb r5, [r1], #1
 *   0x0800a3b8  strb r5, [r3, r4]
 *   0x0800a3ba  adds r3, #1
 *   0x0800a3bc  cmp r3, #4
 *   0x0800a3be  beq #0x800a3c4
 *   0x0800a3c0  cmp r3, r2
 *   0x0800a3c2  bne #0x800a3b4
 *   0x0800a3c4  ldr r3, [sp, #4]
 *   0x0800a3c6  str r3, [r0], #4
 *   0x0800a3ca  subs r2, #4
 *   0x0800a3cc  b #0x800a374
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
__attribute__((section(".text.func_0800a360"), used))
uint32_t boot_0800a360(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800a360;
L0800a360:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = r0 + 0xA0000000u;
    r4 = sh_lsl(r1, 0x0000001Eu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r0 + 0x00070800u;
    if (fZ) goto L0800a38e;
L0800a36e:
    r3 = sh_lsl(r1, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800a3aa;
L0800a372:
    r4 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
L0800a374:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L0800a38a;
L0800a378:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800a3bc;
L0800a37c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r0 += 4;
L0800a384:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L0800a37c;
L0800a38a:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800a38e:
    r2 = r2 + r1;
    goto L0800a384;
L0800a392:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + -2));
    *(volatile uint16_t *)((_frame + 1006)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 1004));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r0 += 4;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L0800a3aa:
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x00000004u;
    if ((!fZ && (fN == fV))) goto L0800a392;
L0800a3b2:
    goto L0800a38a;
L0800a3b4:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L0800a3bc:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800a3c4;
L0800a3c0:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800a3b4;
L0800a3c4:
    r3 = *(volatile uint32_t *)((_frame + 1004));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    r0 += 4;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0800a374;
    return r0;
}
