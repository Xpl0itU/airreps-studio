/*
 * func_0827a8a0 — S865 CM4 image, flash 0x0827A8A0, 258 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827a8a0  push {r4, r5, r6, r7, lr}
 *   0x0827a8a2  sub sp, #0x14
 *   0x0827a8a4  mov r5, r0
 *   0x0827a8a6  str r1, [sp, #4]
 *   0x0827a8a8  ldrh r3, [r0, #0x14]
 *   0x0827a8aa  str r3, [sp]
 *   0x0827a8ac  mov r6, r1
 *   0x0827a8ae  mov r3, r0
 *   0x0827a8b0  ldr r1, [pc, #0xf0]
 *   0x0827a8b2  ldr r0, [pc, #0xf4]
 *   0x0827a8b4  movs r2, #3
 *   0x0827a8b6  bl #0x81fc2e4
 *   0x0827a8ba  ldrh r3, [r5, #0x14]
 *   0x0827a8bc  cmp r3, #4
 *   0x0827a8be  bne #0x827a90c
 *   0x0827a8c0  ldr r3, [r5, #0x3c]
 *   0x0827a8c2  cbz r3, #0x827a8cc
 *   0x0827a8c4  add.w r0, r5, #0x38
 *   0x0827a8c8  bl #0x8281c04
 *   0x0827a8cc  mov r0, r5
 *   0x0827a8ce  ldr r4, [r5, #4]
 *   0x0827a8d0  bl #0x827a87c
 *   0x0827a8d4  cbnz r4, #0x827a8da
 *   0x0827a8d6  add sp, #0x14
 *   0x0827a8d8  pop {r4, r5, r6, r7, pc}
 *   0x0827a8da  ldrb r3, [r4, #0x1e]
 *   0x0827a8dc  cmp r3, #3
 *   0x0827a8de  bls #0x827a8ec
 *   0x0827a8e0  mov r1, r6
 *   0x0827a8e2  mov r0, r4
 *   0x0827a8e4  bl #0x827c750
 *   0x0827a8e8  ldr r4, [r5, #4]
 *   0x0827a8ea  b #0x827a8d4
 *   0x0827a8ec  cbnz r3, #0x827a902
 *   0x0827a8ee  ldrh r3, [r4, #0x14]
 *   0x0827a8f0  lsls r7, r3, #0x1f
 *   0x0827a8f2  bpl #0x827a902
 *   0x0827a8f4  ldr r7, [r4]
 *   0x0827a8f6  mov r0, r4
 *   0x0827a8f8  mov r1, r6
 *   0x0827a8fa  bl #0x827c688
 *   0x0827a8fe  mov r4, r7
 *   0x0827a900  b #0x827a8d4
 *   0x0827a902  mov r1, r6
 *   0x0827a904  mov r0, r4
 *   0x0827a906  bl #0x827c6e8
 *   0x0827a90a  b #0x827a8e8
 *   0x0827a90c  cmp r3, #2
 *   0x0827a90e  ldr r4, [r5, #4]
 *   0x0827a910  beq #0x827a954
 *   0x0827a912  ldr r6, [pc, #0x98]
 *   0x0827a914  cmp r4, #0
 *   0x0827a916  beq #0x827a8d6
 *   0x0827a918  ldrh r3, [r4, #0x14]
 *   0x0827a91a  ldr r7, [r4]
 *   0x0827a91c  ands r2, r3, #2
 *   0x0827a920  beq #0x827a95e
 *   0x0827a922  bic r3, r3, #2
 *   0x0827a926  strh r3, [r4, #0x14]
 *   0x0827a928  ldrsh.w r3, [r5, #0x14]
 *   0x0827a92c  cmp r3, #0
 *   0x0827a92e  bge #0x827a93a
 *   0x0827a930  movs r2, #0
 *   0x0827a932  movs r1, #0x30
 *   0x0827a934  mov r0, r4
 *   0x0827a936  bl #0x827c2b0
 *   0x0827a93a  mov r4, r7
 *   0x0827a93c  b #0x827a914
 *   0x0827a93e  ldrh r3, [r4, #0x14]
 *   0x0827a940  lsls r0, r3, #0x1e
 *   0x0827a942  bpl #0x827a95a
 *   0x0827a944  bic r3, r3, #2
 *   0x0827a948  strh r3, [r4, #0x14]
 *   0x0827a94a  mov r0, r4
 *   0x0827a94c  mov r1, r6
 *   0x0827a94e  bl #0x827c6e8
 *   0x0827a952  ldr r4, [r5, #4]
 *   0x0827a954  cmp r4, #0
 *   0x0827a956  bne #0x827a93e
 *   0x0827a958  b #0x827a8d6
 *   0x0827a95a  ldr r4, [r4]
 *   0x0827a95c  b #0x827a954
 *   0x0827a95e  lsls r1, r3, #0x1d
 *   0x0827a960  bpl #0x827a93a
 *   0x0827a962  bic r3, r3, #4
 *   0x0827a966  strh r3, [r4, #0x14]
 *   0x0827a968  mov r0, r4
 *   0x0827a96a  str r2, [sp, #0xc]
 *   0x0827a96c  bl #0x827a170
 *   0x0827a970  ldrh r1, [r5, #0x14]
 *   0x0827a972  ldrh r3, [r0, #0x10]
 *   0x0827a974  ldr r2, [sp, #0xc]
 *   0x0827a976  cmp r1, r3
 *   0x0827a978  blo #0x827a97e
 *   0x0827a97a  movs r1, #0x34
 *   0x0827a97c  b #0x827a934
 *   0x0827a97e  movs r1, #0x35
 *   0x0827a980  mov r0, r4
 *   0x0827a982  bl #0x827c2b0
 *   0x0827a986  cmp r0, r6
 *   0x0827a988  bne #0x827a93a
 *   0x0827a98a  ldrh r3, [r4, #0x14]
 *   0x0827a98c  orr r3, r3, #2
 *   0x0827a990  strh r3, [r4, #0x14]
 *   0x0827a992  ldr r3, [pc, #0x1c]
 *   0x0827a994  str r3, [r4, #8]
 *   0x0827a996  adds r0, r4, #4
 *   0x0827a998  add sp, #0x14
 *   0x0827a99a  pop.w {r4, r5, r6, r7, lr}
 *   0x0827a99e  b.w #0x8281bd8
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a87c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c688(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c6e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c750(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281c04(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0827a8a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827a8a0;
L0827a8a0:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r6 = r1;
    r3 = r0;
    r1 = 0x0603FE0Au;
    r0 = 0x0830F7B7u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a90c;
L0827a8c0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    if (r3 == 0) goto L0827a8cc;
L0827a8c4:
    r0 = r5 + 0x00000038u;
    r0 = ext_08281c04(r0, r1, r2, r3);
L0827a8cc:
    r0 = r5;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_0827a87c(r0, r1, r2, r3);
L0827a8d4:
    if (r4 != 0) goto L0827a8da;
L0827a8d6:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827a8da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0827a8ec;
L0827a8e0:
    r1 = r6;
    r0 = r4;
    r0 = ext_0827c750(r0, r1, r2, r3);
L0827a8e8:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    goto L0827a8d4;
L0827a8ec:
    if (r3 != 0) goto L0827a902;
L0827a8ee:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r7 = sh_lsl(r3, 0x0000001Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827a902;
L0827a8f4:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = r4;
    r1 = r6;
    r0 = ext_0827c688(r0, r1, r2, r3);
    r4 = r7;
    goto L0827a8d4;
L0827a902:
    r1 = r6;
    r0 = r4;
    r0 = ext_0827c6e8(r0, r1, r2, r3);
    goto L0827a8e8;
L0827a90c:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (fZ) goto L0827a954;
L0827a912:
    r6 = 0x03FFFFF2u;
L0827a914:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a8d6;
L0827a918:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = (r3 & 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827a95e;
L0827a922:
    r3 = (r3 & ~0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r5 + 20)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0827a93a;
L0827a930:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000030u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0827a934:
    r0 = r4;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
L0827a93a:
    r4 = r7;
    goto L0827a914;
L0827a93e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r0 = sh_lsl(r3, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827a95a;
L0827a944:
    r3 = (r3 & ~0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r0 = r4;
    r1 = r6;
    r0 = ext_0827c6e8(r0, r1, r2, r3);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
L0827a954:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a93e;
L0827a958:
    goto L0827a8d6;
L0827a95a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    goto L0827a954;
L0827a95e:
    r1 = sh_lsl(r3, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827a93a;
L0827a962:
    r3 = (r3 & ~0x00000004u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r0 = ext_0827a170(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r2 = *(volatile uint32_t *)((_frame + 996));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0827a97e;
L0827a97a:
    r1 = 0x00000034u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827a934;
L0827a97e:
    r1 = 0x00000035u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0827c2b0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r6)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827a93a;
L0827a98a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = (r3 | 0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r3 = 0x0827C4D5u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
