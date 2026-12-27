/*
 * boot_080086b4 — boot region, flash 0x080086B4, entry of shared-body
 * unit span [0x080086B4, 0x080087E0).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x080086b4  push.w {r4, r5, r6, r7, r8, lr}
 *   0x080086b8  movs r2, #0x40
 *   0x080086ba  mov r5, r1
 *   0x080086bc  mov r6, r0
 *   0x080086be  movs r1, #0
 *   0x080086c0  ldr r0, [pc, #0x100]
 *   0x080086c2  bl #0x8008b38
 *   0x080086c6  cmp r5, #1
 *   0x080086c8  beq #0x80086d6
 *   0x080086ca  cmp r5, #2
 *   0x080086cc  bne #0x8008786
 *   0x080086ce  movs r5, #0
 *   0x080086d0  movs r7, #8
 *   0x080086d2  mov r8, r7
 *   0x080086d4  b #0x80086ea
 *   0x080086d6  ldr r3, [pc, #0xf0]
 *   0x080086d8  ldrb r1, [r3]
 *   0x080086da  cmp r1, #1
 *   0x080086dc  bne #0x800878c
 *   0x080086de  movs r2, #0
 *   0x080086e0  strb r2, [r3]
 *   0x080086e2  mov r5, r1
 *   0x080086e4  movs r7, #7
 *   0x080086e6  mov.w r8, #8
 *   0x080086ea  ldr r4, [pc, #0xe0]
 *   0x080086ec  ldr r0, [pc, #0xe0]
 *   0x080086ee  mov.w r3, #0x106
 *   0x080086f2  str r3, [r4]
 *   0x080086f4  bl #0x8004db0
 *   0x080086f8  str r0, [r4, #0xc]
 *   0x080086fa  ldr r0, [pc, #0xc8]
 *   0x080086fc  bl #0x8004db0
 *   0x08008700  str r0, [r4, #0x1c]
 *   0x08008702  ldr.w r2, [r6, #0xc8]
 *   0x08008706  cmp r2, #0x3f
 *   0x08008708  bls #0x8008790
 *   0x0800870a  ldr.w r1, [r6, #0xc4]
 *   0x0800870e  ldr r0, [pc, #0xc0]
 *   0x08008710  bl #0x8008b1c
 *   0x08008714  ldr.w r3, [r6, #0xc8]
 *   0x08008718  lsrs r3, r3, #6
 *   0x0800871a  lsls r3, r3, #4
 *   0x0800871c  str r3, [r4, #8]
 *   0x0800871e  movs r3, #0
 *   0x08008720  adds r1, r3, #1
 *   0x08008722  uxtb r3, r3
 *   0x08008724  cmp r8, r3
 *   0x08008726  bhi #0x80087a0
 *   0x08008728  ldr r2, [pc, #0xa8]
 *   0x0800872a  str r5, [r2]
 *   0x0800872c  ldr r3, [r2]
 *   0x0800872e  orr r3, r3, #0x10
 *   0x08008732  str r3, [r2]
 *   0x08008734  ldr r3, [pc, #0xa0]
 *   0x08008736  movs r1, #0x80
 *   0x08008738  str.w r1, [r3, #0x80]
 *   0x0800873c  str.w r1, [r3, #0x180]
 *   0x08008740  ldr r1, [r4]
 *   0x08008742  orr r1, r1, #0x10
 *   0x08008746  str r1, [r4]
 *   0x08008748  ldr.w r1, [r3, #0x100]
 *   0x0800874c  lsls r1, r1, #0x18
 *   0x0800874e  bpl #0x8008748
 *   0x08008750  ldr r0, [pc, #0x88]
 *   0x08008752  ldr r5, [pc, #0x70]
 *   0x08008754  ldr r1, [r0]
 *   0x08008756  orr r1, r1, #0x10000
 *   0x0800875a  str r1, [r0]
 *   0x0800875c  movs r1, #0x80
 *   0x0800875e  str.w r1, [r3, #0x180]
 *   0x08008762  movs r3, #0
 *   0x08008764  adds r0, r3, #1
 *   0x08008766  uxtb r3, r3
 *   0x08008768  cmp r7, r3
 *   0x0800876a  bhi #0x80087b4
 *   0x0800876c  ldr r3, [r2]
 *   0x0800876e  bic r3, r3, #0x10
 *   0x08008772  str r3, [r2]
 *   0x08008774  ldr r3, [r4]
 *   0x08008776  bic r3, r3, #0x10
 *   0x0800877a  str r3, [r4]
 *   0x0800877c  movs r3, #0
 *   0x0800877e  str.w r3, [r6, #0xc8]
 *   0x08008782  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08008786  movs r5, #2
 *   0x08008788  movs r7, #5
 *   0x0800878a  b #0x80086d2
 *   0x0800878c  movs r7, #7
 *   0x0800878e  b #0x80086d2
 *   0x08008790  ldr.w r1, [r6, #0xc4]
 *   0x08008794  ldr r0, [pc, #0x38]
 *   0x08008796  movs r2, #0x80
 *   0x08008798  bl #0x8008b1c
 *   0x0800879c  movs r3, #0x10
 *   0x0800879e  b #0x800871c
 *   0x080087a0  lsls r2, r3, #4
 *   0x080087a2  add.w r2, r2, #-0x60000000
 *   0x080087a6  add.w r2, r2, #0x23000
 *   0x080087aa  ldr.w r3, [r6, r3, lsl #2]
 *   0x080087ae  str r3, [r2]
 *   0x080087b0  mov r3, r1
 *   0x080087b2  b #0x8008720
 *   0x080087b4  ldr.w r1, [r5, r3, lsl #2]
 *   0x080087b8  rev r1, r1
 *   0x080087ba  str.w r1, [r6, r3, lsl #2]
 *   0x080087be  mov r3, r0
 *   0x080087c0  b #0x8008764
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08004db0(uint32_t, uint32_t, uint32_t, uint32_t);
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
__attribute__((section(".text.func_080086b4"), used))
uint32_t boot_080086b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L080086b4;
L080086b4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1;
    r6 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x04021D6Cu;
    r0 = ext_08008b38(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L080086d6;
L080086ca:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08008786;
L080086ce:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000008u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L080086d2:
    r8 = r7;
    goto L080086ea;
L080086d6:
    r3 = 0x04021A70u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800878c;
L080086de:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r5 = r1;
    r7 = 0x00000007u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x00000008u;
L080086ea:
    r4 = 0xA0020004u;
    r0 = 0x04021DACu;
    r3 = 0x00000106u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = ext_08004db0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r0;
    r0 = 0x04021D6Cu;
    r0 = ext_08004db0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint32_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 200));
    { int64_t _d = (int64_t)(r2) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000003Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08008790;
L0800870a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 196));
    r0 = 0x04021DACu;
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 200));
    r3 = sh_lsr(r3, 0x00000006u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
L0800871c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08008720:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r8) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r3)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080087a0;
L08008728:
    r2 = 0xA0023200u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = 0xE000E100u;
    r1 = 0x00000080u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 128)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 384)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = (r1 | 0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r1;
L08008748:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 256));
    r1 = sh_lsl(r1, 0x00000018u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08008748;
L08008750:
    r0 = 0xA0020008u;
    r5 = 0x04021D6Cu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = (r1 | 0x00010000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r1;
    r1 = 0x00000080u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 384)) = (uint32_t)r1;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08008764:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r7) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r3)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L080087b4;
L0800876c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 & ~0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0x00000010u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 200)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08008786:
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = 0x00000005u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080086d2;
L0800878c:
    r7 = 0x00000007u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L080086d2;
L08008790:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 196));
    r0 = 0x04021DACu;
    r2 = 0x00000080u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800871c;
L080087a0:
    r2 = sh_lsl(r3, 0x00000004u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r2 + 0xA0000000u;
    r2 = r2 + 0x00023000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r3 << 2)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = r1;
    goto L08008720;
L080087b4:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r3 << 2)));
    r1 = __builtin_bswap32(r1);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r3 << 2))) = (uint32_t)r1;
    r3 = r0;
    goto L08008764;
    return r0;
}
