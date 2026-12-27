/*
 * boot_0800533c — boot region, flash 0x0800533C, entry of shared-body
 * unit span [0x0800533C, 0x080053BC).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800533c  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x08005340  sub sp, #0x24
 *   0x08005342  mov r5, r0
 *   0x08005344  add r7, sp, #8
 *   0x08005346  mov r4, r3
 *   0x08005348  mov r8, r2
 *   0x0800534a  mov r6, r1
 *   0x0800534c  uxtb r5, r5
 *   0x0800534e  bl #0x800521e
 *   0x08005352  mov.w sb, #0
 *   0x08005356  add r1, sp, #4
 *   0x08005358  mov r0, r7
 *   0x0800535a  strb.w r5, [sp, #9]
 *   0x0800535e  strb.w sb, [sp, #8]
 *   0x08005362  bl #0x80051ec
 *   0x08005366  ldrh.w r3, [sp, #4]
 *   0x0800536a  strb.w sb, [sp, #8]
 *   0x0800536e  lsl.w r6, r6, r8
 *   0x08005372  bic.w r6, r3, r6
 *   0x08005376  lsl.w r2, r4, r8
 *   0x0800537a  orr.w r4, r2, r6
 *   0x0800537e  strh.w r4, [sp, #0xa]
 *   0x08005382  strb.w r5, [sp, #9]
 *   0x08005386  movs r4, #0x3d
 *   0x08005388  movs r2, #0x14
 *   0x0800538a  movs r1, #0
 *   0x0800538c  add r0, sp, #0xc
 *   0x0800538e  bl #0x8008b38
 *   0x08005392  movs r3, #4
 *   0x08005394  str r3, [sp, #0x14]
 *   0x08005396  add r0, sp, #0xc
 *   0x08005398  movs r3, #0x6b
 *   0x0800539a  str r7, [sp, #0x10]
 *   0x0800539c  strb.w r3, [sp, #0xc]
 *   0x080053a0  bl #0x800c140
 *   0x080053a4  tst.w r0, #0xff
 *   0x080053a8  beq #0x80053b4
 *   0x080053aa  subs r4, #1
 *   0x080053ac  ands r4, r4, #0xff
 *   0x080053b0  bne #0x8005388
 *   0x080053b2  b #0x80053b2
 *   0x080053b4  movs r0, #1
 *   0x080053b6  add sp, #0x24
 *   0x080053b8  pop.w {r4, r5, r6, r7, r8, sb, pc}
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080051ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800521e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c140(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_0800533c"), used))
uint32_t boot_0800533c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800533c;
L0800533c:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r7 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000008u;
    r4 = r3;
    r8 = r2;
    r6 = r1;
    r5 = r5 & 0xFFu;
    r0 = ext_0800521e(r0, r1, r2, r3);
    r9 = 0x00000000u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000004u;
    r0 = r7;
    *(volatile uint8_t *)((_frame + 969)) = (uint8_t)r5;
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r9;
    r0 = ext_080051ec(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 964));
    *(volatile uint8_t *)((_frame + 968)) = (uint8_t)r9;
    r6 = r6 << (r8 & 0xFFu);
    r6 = (r3 & ~r6);
    r2 = r4 << (r8 & 0xFFu);
    r4 = (r2 | r6);
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r4;
    *(volatile uint8_t *)((_frame + 969)) = (uint8_t)r5;
    r4 = 0x0000003Du;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005388:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x0000000Cu;
    r3 = 0x0000006Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r7;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r3;
    r0 = ext_0800c140(r0, r1, r2, r3);
    _res = (r0 & 0x000000FFu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080053b4;
L080053aa:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = (r4 & 0x000000FFu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08005388;
L080053b2:
    goto L080053b2;
L080053b4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
