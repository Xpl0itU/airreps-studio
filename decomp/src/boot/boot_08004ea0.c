/*
 * boot_08004ea0 — boot region, flash 0x08004EA0, entry of shared-body
 * unit span [0x08004EA0, 0x08004FE8).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08004ea0  push.w {r3, r4, r5, r6, r7, r8, sb, lr}
 *   0x08004ea4  ldr r4, [pc, #0x134]
 *   0x08004ea6  ldr.w r3, [r4, #0x200]
 *   0x08004eaa  lsls r3, r3, #0x1f
 *   0x08004eac  bmi #0x8004f34
 *   0x08004eae  ldr.w r3, [r4, #0x204]
 *   0x08004eb2  ldr.w sb, [pc, #0x12c]
 *   0x08004eb6  movs r2, #0x61
 *   0x08004eb8  bfi r3, r2, #0x10, #7
 *   0x08004ebc  str.w r3, [r4, #0x204]
 *   0x08004ec0  ldr.w r3, [r4, #0x200]
 *   0x08004ec4  orr r3, r3, #1
 *   0x08004ec8  str.w r3, [r4, #0x200]
 *   0x08004ecc  ldr.w r3, [r4, #0x200]
 *   0x08004ed0  orr r3, r3, #0x100
 *   0x08004ed4  str.w r3, [r4, #0x200]
 *   0x08004ed8  movs r0, #0x14
 *   0x08004eda  bl #0x800b8d4
 *   0x08004ede  ldr r3, [r4, #8]
 *   0x08004ee0  orr r3, r3, #0x1000000
 *   0x08004ee4  str r3, [r4, #8]
 *   0x08004ee6  ldr.w r3, [r4, #0x200]
 *   0x08004eea  movs r5, #0x20
 *   0x08004eec  bfc r3, #0x10, #5
 *   0x08004ef0  str.w r3, [r4, #0x200]
 *   0x08004ef4  mov.w r8, #7
 *   0x08004ef8  mov r6, r5
 *   0x08004efa  subs.w r8, r8, #1
 *   0x08004efe  and r2, r5, #0x3f
 *   0x08004f02  bne #0x8004f38
 *   0x08004f04  ldr.w r3, [r4, #0x200]
 *   0x08004f08  ldr.w sb, [pc, #0xd8]
 *   0x08004f0c  bfi r3, r2, #0x18, #6
 *   0x08004f10  str.w r3, [r4, #0x200]
 *   0x08004f14  movs r5, #0x10
 *   0x08004f16  ldr r4, [pc, #0xc4]
 *   0x08004f18  mov.w r8, #6
 *   0x08004f1c  mov r6, r5
 *   0x08004f1e  subs.w r8, r8, #1
 *   0x08004f22  and r2, r5, #0x1f
 *   0x08004f26  bne #0x8004f8a
 *   0x08004f28  ldr.w r3, [r4, #0x200]
 *   0x08004f2c  bfi r3, r2, #0x10, #5
 *   0x08004f30  str.w r3, [r4, #0x200]
 *   0x08004f34  pop.w {r3, r4, r5, r6, r7, r8, sb, pc}
 *   0x08004f38  ldr r3, [r4, #8]
 *   0x08004f3a  bfc r3, #0x18, #1
 *   0x08004f3e  str r3, [r4, #8]
 *   0x08004f40  ldr.w r3, [r4, #0x200]
 *   0x08004f44  bfi r3, r2, #0x18, #6
 *   0x08004f48  str.w r3, [r4, #0x200]
 *   0x08004f4c  movs r0, #0x14
 *   0x08004f4e  bl #0x800b8d4
 *   0x08004f52  ldr r3, [r4, #8]
 *   0x08004f54  orr r3, r3, #0x1000000
 *   0x08004f58  str r3, [r4, #8]
 *   0x08004f5a  movw r2, #0x7a1
 *   0x08004f5e  movs r1, #0x10
 *   0x08004f60  movs r0, #0
 *   0x08004f62  bl #0x800bab4
 *   0x08004f66  movw r1, #0x6590
 *   0x08004f6a  movw r2, #0x7a2
 *   0x08004f6e  movs r3, #0
 *   0x08004f70  umull r0, r1, r0, r1
 *   0x08004f74  bl #0x80068b0
 *   0x08004f78  lsrs r7, r6, #1
 *   0x08004f7a  cmp r0, sb
 *   0x08004f7c  itte hi
 *   0x08004f7e  subs r6, r7, r6
 *   0x08004f80  adds r5, r5, r6
 *   0x08004f82  adds r5, r5, r7
 *   0x08004f84  uxtb r5, r5
 *   0x08004f86  mov r6, r7
 *   0x08004f88  b #0x8004efa
 *   0x08004f8a  ldr r3, [r4, #8]
 *   0x08004f8c  bfc r3, #0x18, #1
 *   0x08004f90  str r3, [r4, #8]
 *   0x08004f92  ldr.w r3, [r4, #0x200]
 *   0x08004f96  bfi r3, r2, #0x10, #5
 *   0x08004f9a  str.w r3, [r4, #0x200]
 *   0x08004f9e  movs r0, #0x14
 *   0x08004fa0  bl #0x800b8d4
 *   0x08004fa4  ldr r3, [r4, #8]
 *   0x08004fa6  orr r3, r3, #0x1000000
 *   0x08004faa  str r3, [r4, #8]
 *   0x08004fac  movw r2, #0x28a
 *   0x08004fb0  movs r1, #0xf
 *   0x08004fb2  movs r0, #0
 *   0x08004fb4  bl #0x800bab4
 *   0x08004fb8  movw r1, #0x6590
 *   0x08004fbc  movw r2, #0x28b
 *   0x08004fc0  movs r3, #0
 *   0x08004fc2  umull r0, r1, r0, r1
 *   0x08004fc6  bl #0x80068b0
 *   0x08004fca  lsrs r7, r6, #1
 *   0x08004fcc  cmp r0, sb
 *   0x08004fce  itte hi
 *   0x08004fd0  subs r6, r7, r6
 *   0x08004fd2  adds r5, r5, r6
 *   0x08004fd4  adds r5, r5, r7
 *   0x08004fd6  uxtb r5, r5
 *   0x08004fd8  mov r6, r7
 *   0x08004fda  b #0x8004f1e
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_080068b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800bab4(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_08004ea0"), used))
uint32_t boot_08004ea0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08004ea0;
L08004ea0:
    *(uint32_t *)(_frame + 992) = r3;
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0xA2040000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08004f34;
L08004eae:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516));
    r9 = 0x00020787u;
    r2 = 0x00000061u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 & ~0x007F0000u) | ((r2 << 16) & 0x007F0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 516)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 | 0x00000100u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = (r3 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r5 = 0x00000020u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 &= ~0x001F0000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r8 = 0x00000007u;
    r6 = r5;
L08004efa:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    r2 = (r5 & 0x0000003Fu);
    if (!fZ) goto L08004f38;
L08004f04:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r9 = 0x00061697u;
    r3 = (r3 & ~0x3F000000u) | ((r2 << 24) & 0x3F000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r5 = 0x00000010u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = 0xA2040000u;
    r8 = 0x00000006u;
    r6 = r5;
L08004f1e:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    r2 = (r5 & 0x0000001Fu);
    if (!fZ) goto L08004f8a;
L08004f28:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 & ~0x001F0000u) | ((r2 << 16) & 0x001F0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
L08004f34:
    r3 = *(uint32_t *)(_frame + 992);
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08004f38:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 &= ~0x01000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 & ~0x3F000000u) | ((r2 << 24) & 0x3F000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = (r3 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r2 = 0x07A1u;
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bab4(r0, r1, r2, r3);
    r1 = 0x6590u;
    r2 = 0x07A2u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r1; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r0 = ext_080068b0(r0, r1, r2, r3);
    r7 = sh_lsr(r6, 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r9)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r6 = r7 - r6;
    }
    if ((fC && !fZ)) {
        r5 = r5 + r6;
    }
    if ((!fC || fZ)) {
        r5 = r5 + r7;
    }
    r5 = r5 & 0xFFu;
    r6 = r7;
    goto L08004efa;
L08004f8a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 &= ~0x01000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512));
    r3 = (r3 & ~0x001F0000u) | ((r2 << 16) & 0x001F0000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 512)) = (uint32_t)r3;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = (r3 | 0x01000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r2 = 0x028Au;
    r1 = 0x0000000Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800bab4(r0, r1, r2, r3);
    r1 = 0x6590u;
    r2 = 0x028Bu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r1; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r0 = ext_080068b0(r0, r1, r2, r3);
    r7 = sh_lsr(r6, 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r9)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r6 = r7 - r6;
    }
    if ((fC && !fZ)) {
        r5 = r5 + r6;
    }
    if ((!fC || fZ)) {
        r5 = r5 + r7;
    }
    r5 = r5 & 0xFFu;
    r6 = r7;
    goto L08004f1e;
    return r0;
}
