/*
 * func_0826df18 — S865 CM4 image, flash 0x0826DF18, 104 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826df18  push {r3, r4, r5, r6, r7, lr}
 *   0x0826df1a  ldr r5, [pc, #0x64]
 *   0x0826df1c  ldr r6, [pc, #0x64]
 *   0x0826df1e  ldr r7, [pc, #0x68]
 *   0x0826df20  ldr r4, [r5]
 *   0x0826df22  cbnz r4, #0x826df46
 *   0x0826df24  ldr r3, [pc, #0x64]
 *   0x0826df26  ldr r5, [pc, #0x68]
 *   0x0826df28  strb r4, [r3]
 *   0x0826df2a  ldr r1, [r5]
 *   0x0826df2c  ldr r3, [pc, #0x64]
 *   0x0826df2e  strb r4, [r3]
 *   0x0826df30  cbz r1, #0x826df3e
 *   0x0826df32  ldr r2, [pc, #0x64]
 *   0x0826df34  movs r3, #0xe1
 *   0x0826df36  mov r0, r4
 *   0x0826df38  bl #0x82824b0
 *   0x0826df3c  str r4, [r5]
 *   0x0826df3e  pop.w {r3, r4, r5, r6, r7, lr}
 *   0x0826df42  b.w #0x8283348
 *   0x0826df46  movs r1, #0
 *   0x0826df48  mov r0, r5
 *   0x0826df4a  bl #0x8281eba
 *   0x0826df4e  mov r4, r0
 *   0x0826df50  movs r2, #1
 *   0x0826df52  mov r1, r6
 *   0x0826df54  mov r3, r0
 *   0x0826df56  mov r0, r7
 *   0x0826df58  bl #0x81fc2e4
 *   0x0826df5c  ldrb r3, [r4, #0x12]
 *   0x0826df5e  lsls r2, r3, #0x1f
 *   0x0826df60  itt mi
 *   0x0826df62  bic r3, r3, #1
 *   0x0826df66  strb r3, [r4, #0x12]
 *   0x0826df68  bl #0x829688c
 *   0x0826df6c  ldr r3, [pc, #0x2c]
 *   0x0826df6e  ldr r0, [r3]
 *   0x0826df70  movs r2, #0
 *   0x0826df72  mov r1, r4
 *   0x0826df74  adds r0, #0x20
 *   0x0826df76  bl #0x8281ea4
 *   0x0826df7a  bl #0x82968cc
 *   0x0826df7e  b #0x826df20
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0826df18(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826df18;
L0826df18:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14241415u;
    r6 = 0x06041201u;
    r7 = 0x0830F7B1u;
L0826df20:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r4 != 0) goto L0826df46;
L0826df24:
    r3 = 0x1424141Au;
    r5 = 0x1424141Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = 0x14241419u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r4;
    if (r1 == 0) goto L0826df3e;
L0826df32:
    r2 = 0x0832C050u;
    r3 = 0x000000E1u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082824b0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
L0826df3e:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L0826df46:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08281eba(r0, r1, r2, r3);
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r3 = r0;
    r0 = r7;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 & ~0x00000001u);
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    }
    r0 = ext_0829688c(r0, r1, r2, r3);
    r3 = 0x142416FCu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    { uint64_t _s = (uint64_t)(r0) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = ext_082968cc(r0, r1, r2, r3);
    goto L0826df20;
    return r0;
}
