/*
 * boot_08008880 — boot region, flash 0x08008880, entry of shared-body
 * unit span [0x08008880, 0x08008938).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08008880  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x08008884  mov r5, r1
 *   0x08008886  mov r8, r2
 *   0x08008888  mov r4, r0
 *   0x0800888a  cmp r0, #0
 *   0x0800888c  beq #0x8008932
 *   0x0800888e  cmp r1, #0
 *   0x08008890  beq #0x8008932
 *   0x08008892  cmp r2, #1
 *   0x08008894  beq #0x8008922
 *   0x08008896  cmp r2, #2
 *   0x08008898  itete ne
 *   0x0800889a  movs r7, #0x14
 *   0x0800889c  movs r7, #0x20
 *   0x0800889e  movs r6, #5
 *   0x080088a0  movs r6, #8
 *   0x080088a2  ldr.w r3, [r4, #0xc8]
 *   0x080088a6  adds r2, r4, r3
 *   0x080088a8  movs r1, #0x80
 *   0x080088aa  strb.w r1, [r2, #0x44]
 *   0x080088ae  cmp r3, #0x37
 *   0x080088b0  add.w r2, r4, #0x44
 *   0x080088b4  str.w r2, [r4, #0xc4]
 *   0x080088b8  bls #0x80088ce
 *   0x080088ba  mov r1, r8
 *   0x080088bc  mov r0, r4
 *   0x080088be  bl #0x80086b4
 *   0x080088c2  ldr.w r0, [r4, #0xc4]
 *   0x080088c6  movs r2, #0x40
 *   0x080088c8  movs r1, #0
 *   0x080088ca  bl #0x8008b38
 *   0x080088ce  ldr r2, [r4, #0x40]
 *   0x080088d0  ldr.w r0, [r4, #0xc4]
 *   0x080088d4  lsls r3, r2, #0xb
 *   0x080088d6  ubfx r1, r2, #5, #0x18
 *   0x080088da  and r1, r1, #0xff00
 *   0x080088de  and r3, r3, #0xff0000
 *   0x080088e2  orrs r3, r1
 *   0x080088e4  orr.w r3, r3, r2, lsl #27
 *   0x080088e8  ubfx r2, r2, #0x15, #8
 *   0x080088ec  orrs r3, r2
 *   0x080088ee  movs r2, #0
 *   0x080088f0  strd r2, r3, [sp]
 *   0x080088f4  mov r1, sp
 *   0x080088f6  movs r2, #8
 *   0x080088f8  adds r0, #0x38
 *   0x080088fa  bl #0x8008b1c
 *   0x080088fe  mov r1, r8
 *   0x08008900  mov r0, r4
 *   0x08008902  bl #0x80086b4
 *   0x08008906  add.w r6, r4, r6, lsl #2
 *   0x0800890a  mov r3, r4
 *   0x0800890c  cmp r3, r6
 *   0x0800890e  bne #0x8008928
 *   0x08008910  mov r2, r7
 *   0x08008912  mov r1, r4
 *   0x08008914  mov r0, r5
 *   0x08008916  bl #0x8008b1c
 *   0x0800891a  movs r0, #0
 *   0x0800891c  add sp, #8
 *   0x0800891e  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08008922  movs r7, #0x1c
 *   0x08008924  movs r6, #8
 *   0x08008926  b #0x80088a2
 *   0x08008928  ldr r2, [r3]
 *   0x0800892a  rev r2, r2
 *   0x0800892c  str r2, [r3], #4
 *   0x08008930  b #0x800890c
 *   0x08008932  mov.w r0, #-1
 *   0x08008936  b #0x800891c
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080086b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08008880"), used))
uint32_t boot_08008880(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08008880;
L08008880:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r8 = r2;
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008932;
L0800888e:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008932;
L08008892:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008922;
L08008896:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itete: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000014u;
    }
    if (fZ) {
        r7 = 0x00000020u;
    }
    if (!fZ) {
        r6 = 0x00000005u;
    }
    if (fZ) {
        r6 = 0x00000008u;
    }
L080088a2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 200));
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = 0x00000080u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 68)) = (uint8_t)r1;
    { int64_t _d = (int64_t)(r3) - (0x00000037u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000037u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 + 0x00000044u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint32_t)r2;
    if ((!fC || fZ)) goto L080088ce;
L080088ba:
    r1 = r8;
    r0 = r4;
    r0 = ext_080086b4(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196));
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08008b38(r0, r1, r2, r3);
L080088ce:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196));
    r3 = sh_lsl(r2, 0x0000000Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r2 >> 5) & 0x00FFFFFFu;
    r1 = (r1 & 0x0000FF00u);
    r3 = (r3 & 0x00FF0000u);
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | sh_lsl(r2, 27u));
    r2 = (r2 >> 21) & 0x000000FFu;
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (0x00000038u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000038u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r1 = r8;
    r0 = r4;
    r0 = ext_080086b4(r0, r1, r2, r3);
    r6 = r4 + sh_lsl(r6, 2u);
    r3 = r4;
L0800890c:
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008928;
L08008910:
    r2 = r7;
    r1 = r4;
    r0 = r5;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800891c:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08008922:
    r7 = 0x0000001Cu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x00000008u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080088a2;
L08008928:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = __builtin_bswap32(r2);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 += 4;
    goto L0800890c;
L08008932:
    r0 = 0xFFFFFFFFu;
    goto L0800891c;
    return r0;
}
