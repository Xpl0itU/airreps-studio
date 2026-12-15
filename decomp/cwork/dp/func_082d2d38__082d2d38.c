/*
 * func_082d2d38 — S865 CM4 image, flash 0x082D2D38, 102 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d2d38  push {r3, r4, r5, lr}
 *   0x082d2d3a  ldrh r3, [r1, #8]
 *   0x082d2d3c  mov r5, r0
 *   0x082d2d3e  mov r4, r1
 *   0x082d2d40  cbz r3, #0x82d2d72
 *   0x082d2d42  ldr r3, [r1, #0xc]
 *   0x082d2d44  cbz r3, #0x82d2d52
 *   0x082d2d46  ldr r1, [pc, #0x58]
 *   0x082d2d48  ldr r0, [pc, #0x58]
 *   0x082d2d4a  mov.w r2, #0x338
 *   0x082d2d4e  bl #0x8267dd4
 *   0x082d2d52  ldrh r0, [r4, #8]
 *   0x082d2d54  movs r1, #1
 *   0x082d2d56  bl #0x8309bb0
 *   0x082d2d5a  str r0, [r4, #0xc]
 *   0x082d2d5c  cbnz r0, #0x82d2d62
 *   0x082d2d5e  movs r0, #0
 *   0x082d2d60  pop {r3, r4, r5, pc}
 *   0x082d2d62  ldrh r2, [r4, #8]
 *   0x082d2d64  lsrs r2, r2, #2
 *   0x082d2d66  lsls r2, r2, #2
 *   0x082d2d68  movs r1, #0
 *   0x082d2d6a  bl #0x82665c0
 *   0x082d2d6e  movs r3, #0
 *   0x082d2d70  strh r3, [r4, #8]
 *   0x082d2d72  ldrb r3, [r4, #0x10]
 *   0x082d2d74  cbz r3, #0x82d2d9a
 *   0x082d2d76  ldr r3, [r4, #0x24]
 *   0x082d2d78  cbz r3, #0x82d2d86
 *   0x082d2d7a  ldr r1, [pc, #0x24]
 *   0x082d2d7c  ldr r0, [pc, #0x24]
 *   0x082d2d7e  movw r2, #0x343
 *   0x082d2d82  bl #0x8267dd4
 *   0x082d2d86  ldrb.w r1, [r4, #0x20]
 *   0x082d2d8a  mov r0, r5
 *   0x082d2d8c  bl #0x82d189e
 *   0x082d2d90  str r0, [r4, #0x24]
 *   0x082d2d92  cmp r0, #0
 *   0x082d2d94  beq #0x82d2d5e
 *   0x082d2d96  movs r3, #0
 *   0x082d2d98  strb r3, [r4, #0x10]
 *   0x082d2d9a  movs r0, #1
 *   0x082d2d9c  b #0x82d2d60
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d189e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082d2d38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d2d38;
L082d2d38:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    r5 = r0;
    r4 = r1;
    if (r3 == 0) goto L082d2d72;
L082d2d42:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    if (r3 == 0) goto L082d2d52;
L082d2d46:
    r1 = 0x08330730u;
    r0 = 0x0832E881u;
    r2 = 0x00000338u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d2d52:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309bb0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r0;
    if (r0 != 0) goto L082d2d62;
L082d2d5e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d2d60:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d2d62:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = sh_lsr(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r3;
L082d2d72:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    if (r3 == 0) goto L082d2d9a;
L082d2d76:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    if (r3 == 0) goto L082d2d86;
L082d2d7a:
    r1 = 0x08330730u;
    r0 = 0x0832E881u;
    r2 = 0x0343u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d2d86:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = r5;
    r0 = ext_082d189e(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint32_t)r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d2d5e;
L082d2d96:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r3;
L082d2d9a:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d2d60;
    return r0;
}
