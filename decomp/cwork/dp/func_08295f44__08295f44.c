/*
 * func_08295f44 — S865 CM4 image, flash 0x08295F44, 132 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295f44  push {r4, r5, lr}
 *   0x08295f46  ldr r4, [pc, #0x80]
 *   0x08295f48  ldrb r2, [r4, #0x10]
 *   0x08295f4a  mov r5, r0
 *   0x08295f4c  cmp r2, r5
 *   0x08295f4e  sub sp, #0x1c
 *   0x08295f50  beq #0x8295fc4
 *   0x08295f52  cmp r2, #1
 *   0x08295f54  bhi #0x8295f6c
 *   0x08295f56  cmp r5, #1
 *   0x08295f58  bhi #0x8295f6c
 *   0x08295f5a  ldrd r0, r1, [r1]
 *   0x08295f5e  mov r2, r5
 *   0x08295f60  bl #0x8295eb0
 *   0x08295f64  mov r4, r0
 *   0x08295f66  mov r0, r4
 *   0x08295f68  add sp, #0x1c
 *   0x08295f6a  pop {r4, r5, pc}
 *   0x08295f6c  bl #0x82832d0
 *   0x08295f70  cbz r5, #0x8295fbc
 *   0x08295f72  lsls r4, r5, #1
 *   0x08295f74  subs r4, #1
 *   0x08295f76  mov r0, r5
 *   0x08295f78  bl #0x82954b4
 *   0x08295f7c  movw r3, #0xfc86
 *   0x08295f80  strh.w r3, [sp, #4]
 *   0x08295f84  movs r3, #9
 *   0x08295f86  strb.w r3, [sp, #6]
 *   0x08295f8a  add r3, sp, #0xc
 *   0x08295f8c  str.w r3, [sp, #7]
 *   0x08295f90  uxtb r4, r4
 *   0x08295f92  movw r3, #0xffff
 *   0x08295f96  movs r2, #6
 *   0x08295f98  movs r1, #0
 *   0x08295f9a  add.w r0, sp, #0xf
 *   0x08295f9e  strh.w r3, [sp, #0xc]
 *   0x08295fa2  strb.w r4, [sp, #0xe]
 *   0x08295fa6  bl #0x828380c
 *   0x08295faa  ldr r2, [pc, #0x20]
 *   0x08295fac  movs r1, #0
 *   0x08295fae  add r0, sp, #4
 *   0x08295fb0  bl #0x826bfb0
 *   0x08295fb4  mov r4, r0
 *   0x08295fb6  bl #0x82832ec
 *   0x08295fba  b #0x8295f66
 *   0x08295fbc  ldrb r4, [r4, #0x10]
 *   0x08295fbe  subs r4, #1
 *   0x08295fc0  lsls r4, r4, #1
 *   0x08295fc2  b #0x8295f76
 *   0x08295fc4  ldr r4, [pc, #8]
 *   0x08295fc6  b #0x8295f66
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082954b4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295eb0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08295f44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295f44;
L08295f44:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x1424193Cu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r5 = r0;
    { int64_t _d = (int64_t)(r2) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r5)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295fc4;
L08295f52:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08295f6c;
L08295f56:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08295f6c;
L08295f5a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1)) + 4);
    r2 = r5;
    r0 = ext_08295eb0(r0, r1, r2, r3);
    r4 = r0;
L08295f66:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295f6c:
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r5 == 0) goto L08295fbc;
L08295f72:
    r4 = sh_lsl(r5, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L08295f76:
    r0 = r5;
    r0 = ext_082954b4(r0, r1, r2, r3);
    r3 = 0xFC86u;
    *(volatile uint16_t *)((_frame + 988)) = (uint16_t)r3;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    *(volatile uint32_t *)((_frame + 991)) = (uint32_t)r3;
    r4 = r4 & 0xFFu;
    r3 = 0xFFFFu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Fu;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r4;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = 0x08295159u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08295f66;
L08295fbc:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = sh_lsl(r4, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    goto L08295f76;
L08295fc4:
    r4 = 0x03FFFFF1u;
    goto L08295f66;
    return r0;
}
