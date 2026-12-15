/*
 * func_08295a08 — S865 CM4 image, flash 0x08295A08, 106 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295a08  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08295a0c  mov r4, r1
 *   0x08295a0e  mov r5, r2
 *   0x08295a10  mov r6, r0
 *   0x08295a12  movs r2, #4
 *   0x08295a14  mov r1, r5
 *   0x08295a16  mov r0, r4
 *   0x08295a18  mov r8, r3
 *   0x08295a1a  bl #0x8283798
 *   0x08295a1e  ldrh r7, [r4, #2]
 *   0x08295a20  subs r2, r7, #4
 *   0x08295a22  uxth r2, r2
 *   0x08295a24  cmp r2, r8
 *   0x08295a26  strh r2, [r4, #2]
 *   0x08295a28  bls #0x8295a3a
 *   0x08295a2a  ldr r2, [pc, #0x48]
 *   0x08295a2c  movw r3, #0x23a
 *   0x08295a30  add.w r1, r2, #0x5e
 *   0x08295a34  movs r0, #0
 *   0x08295a36  bl #0x81fc7fc
 *   0x08295a3a  ldrb r3, [r4]
 *   0x08295a3c  cmp r3, #0x81
 *   0x08295a3e  beq #0x8295a58
 *   0x08295a40  adds r1, r5, #4
 *   0x08295a42  ldrb r3, [r4, #1]
 *   0x08295a44  ldrh r2, [r4, #2]
 *   0x08295a46  str r1, [r4, #4]
 *   0x08295a48  ubfx r3, r3, #2, #2
 *   0x08295a4c  strb r3, [r4, #1]
 *   0x08295a4e  subs r3, r2, r3
 *   0x08295a50  strh r3, [r4, #2]
 *   0x08295a52  adds r0, r5, r7
 *   0x08295a54  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08295a58  ldrb r2, [r5, #5]
 *   0x08295a5a  ldrb r3, [r5, #4]
 *   0x08295a5c  orr.w r3, r3, r2, lsl #8
 *   0x08295a60  ldrh r2, [r6, #8]
 *   0x08295a62  cmp r2, r3
 *   0x08295a64  it ne
 *   0x08295a66  strh r3, [r6, #8]
 *   0x08295a68  ldrh r3, [r4, #2]
 *   0x08295a6a  subs r3, #2
 *   0x08295a6c  adds r1, r5, #6
 *   0x08295a6e  strh r3, [r4, #2]
 *   0x08295a70  b #0x8295a42
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08295a08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295a08;
L08295a08:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r5 = r2;
    r6 = r0;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r4;
    r8 = r3;
    r0 = ext_08283798(r0, r1, r2, r3);
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r8);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r8)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r2;
    if ((!fC || fZ)) goto L08295a3a;
L08295a2a:
    r2 = 0x060E2F0Bu;
    r3 = 0x023Au;
    r1 = r2 + 0x0000005Eu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08295a3a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000081u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000081u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295a58;
L08295a40:
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L08295a42:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint32_t)r1;
    r3 = (r3 >> 2) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
    { uint64_t _s = (uint64_t)(r5) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295a58:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = (r3 | sh_lsl(r2, 8u));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint16_t)r3;
    }
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
    goto L08295a42;
    return r0;
}
