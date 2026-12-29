/*
 * fn_0827f430 — S865 CM4 image, flash 0x0827F430, 192 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0827f430  push {r3, r4, r5, r6, r7, lr}
 *   0x0827f432  ldr r4, [pc, #0xbc]
 *   0x0827f434  ldr r1, [pc, #0xbc]
 *   0x0827f436  mov r5, r0
 *   0x0827f438  movs r2, #0
 *   0x0827f43a  ldr r0, [pc, #0xbc]
 *   0x0827f43c  bl #0x81fc2e4
 *   0x0827f440  ldr r7, [r4, #0x34]
 *   0x0827f442  cbnz r7, #0x827f48e
 *   0x0827f444  ldr r6, [r4, #0x38]
 *   0x0827f446  cmp r6, #0
 *   0x0827f448  it lo
 *   0x0827f44a  movs r6, #0
 *   0x0827f44c  cbnz r5, #0x827f45e
 *   0x0827f44e  ldr r2, [pc, #0xac]
 *   0x0827f450  movw r3, #0x2d2
 *   0x0827f454  add.w r1, r2, #0x44
 *   0x0827f458  mov r0, r5
 *   0x0827f45a  bl #0x81fc7fc
 *   0x0827f45e  cbz r6, #0x827f492
 *   0x0827f460  ldrb r3, [r5, #4]
 *   0x0827f462  ldrb.w r0, [r4, #0x46]
 *   0x0827f466  ands r0, r3
 *   0x0827f468  strb.w r0, [r4, #0x46]
 *   0x0827f46c  ldrb r2, [r5, #5]
 *   0x0827f46e  ldrb.w r3, [r4, #0x47]
 *   0x0827f472  ands r3, r2
 *   0x0827f474  strb.w r3, [r4, #0x47]
 *   0x0827f478  bl #0x827e6c0
 *   0x0827f47c  strb.w r0, [r4, #0x3c]
 *   0x0827f480  ldrb.w r0, [r4, #0x47]
 *   0x0827f484  bl #0x827e6c0
 *   0x0827f488  strb.w r0, [r4, #0x3d]
 *   0x0827f48c  pop {r3, r4, r5, r6, r7, pc}
 *   0x0827f48e  movs r6, #0
 *   0x0827f490  b #0x827f44c
 *   0x0827f492  ldrb r3, [r5, #2]
 *   0x0827f494  ldrb.w r2, [r4, #0x44]
 *   0x0827f498  ands r3, r2
 *   0x0827f49a  lsls r1, r3, #0x1f
 *   0x0827f49c  bpl #0x827f4d8
 *   0x0827f49e  ldrb r3, [r5, #4]
 *   0x0827f4a0  ldrb.w r0, [r4, #0x46]
 *   0x0827f4a4  ands r0, r3
 *   0x0827f4a6  strb.w r0, [r4, #0x46]
 *   0x0827f4aa  ldrb r2, [r5, #5]
 *   0x0827f4ac  ldrb.w r3, [r4, #0x47]
 *   0x0827f4b0  ands r3, r2
 *   0x0827f4b2  strb.w r3, [r4, #0x47]
 *   0x0827f4b6  bl #0x827e6c0
 *   0x0827f4ba  strb.w r0, [r4, #0x3c]
 *   0x0827f4be  ldrb.w r0, [r4, #0x47]
 *   0x0827f4c2  bl #0x827e6c0
 *   0x0827f4c6  strb.w r0, [r4, #0x3d]
 *   0x0827f4ca  ldr r2, [r7, #8]
 *   0x0827f4cc  ldrb.w r3, [r2, #0x83]
 *   0x0827f4d0  orr r3, r3, #0x20
 *   0x0827f4d4  strb.w r3, [r2, #0x83]
 *   0x0827f4d8  ldrb.w r3, [r4, #0x3c]
 *   0x0827f4dc  lsls r2, r3, #0x1a
 *   0x0827f4de  bpl #0x827f48c
 *   0x0827f4e0  ldrb.w r3, [r4, #0x3d]
 *   0x0827f4e4  lsls r3, r3, #0x1a
 *   0x0827f4e6  itt mi
 *   0x0827f4e8  movs r3, #1
 *   0x0827f4ea  strb.w r3, [r7, #0x74]
 *   0x0827f4ee  b #0x827f48c
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827e6c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0827f430(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827f430;
L0827f430:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14241518u;
    r1 = 0x060383C4u;
    r5 = r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F840u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    if (r7 != 0) goto L0827f48e;
L0827f444:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r6 = 0x00000000u;
    }
L0827f44c:
    if (r5 != 0) goto L0827f45e;
L0827f44e:
    r2 = 0x060DC7A4u;
    r3 = 0x02D2u;
    r1 = r2 + 0x00000044u;
    r0 = r5;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827f45e:
    if (r6 == 0) goto L0827f492;
L0827f460:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 70));
    r0 = (r0 & r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 70)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 71));
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 71)) = (uint8_t)r3;
    r0 = ext_0827e6c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 71));
    r0 = ext_0827e6c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 61)) = (uint8_t)r0;
L0827f48c:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827f48e:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0827f44c;
L0827f492:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827f4d8;
L0827f49e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 70));
    r0 = (r0 & r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 70)) = (uint8_t)r0;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 71));
    r3 = (r3 & r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 71)) = (uint8_t)r3;
    r0 = ext_0827e6c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 71));
    r0 = ext_0827e6c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 61)) = (uint8_t)r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 131));
    r3 = (r3 | 0x00000020u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 131)) = (uint8_t)r3;
L0827f4d8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r2 = sh_lsl(r3, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0827f48c;
L0827f4e0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 61));
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = 0x00000001u;
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 116)) = (uint8_t)r3;
    }
    goto L0827f48c;
    return r0;
}
