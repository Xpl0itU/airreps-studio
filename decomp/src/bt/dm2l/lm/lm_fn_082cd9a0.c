/*
 * lm_fn_082cd9a0 -- S865 stock function at 0x082cd9a0.
 *
 * C conversion (Task FD, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FD run,
 * 2026-12-18): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke 20 compared, zero failures; block coverage 62/62.
 * The function is a three-selector message handler (entry r0
 * 0x40 / 0x41 / 0x87) over a formed message buffer (r1), an
 * offset halfword pointer (r2) and the SYSRAM context at
 * 0x14242dcc. Task FC formed the 0x40 entry gates and the
 * 0x87 arm; Task FD closed the residuals by per-block hand
 * formation (HAND builder _cases_082cd9a0 in verify_ej.py):
 * the 0x40 arm's per-entry loop arms via per-occurrence
 * callee models (ext_082d05f8 returning 0 takes the
 * per-entry log and, by skipping the loop-1 store that
 * clobbers [ctx+0x64], lets a poked context word survive
 * into the phase-2 select; ext_082d17e0's first return 0
 * is the [obj+0x2a8] gate; ext_082d068c returning 0 forms
 * the NULL-object log path, whose following [r6+8] store
 * lands on a seeded demand page on both sides), and the
 * whole 0x41 table walk (entry halfwords at
 * [record + 0xbd + 2*i]) via formed objects returned by
 * ext_082d0314 / ext_082d17e0 with ext_082d16cc modelled
 * both ways.
 * Callees are external symbols (ext_*), resolved by the
 * link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cd4d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cd7f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0314(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d05f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d068c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d16cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d17e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t lm_fn_082cd9a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082cd9a0;
L082cd9a0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14242DCCu;
    r4 = r1;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 116));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r0;
    r11 = r3;
    if (r2 == 0) goto L082cd9c0;
L082cd9b4:
    r1 = 0x083305ECu;
    r0 = 0x0832E881u;
    r2 = 0x0BB3u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cd9c0:
    r3 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000041u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000041u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cdc84;
L082cd9c8:
    { int64_t _d = (int64_t)(r3) - (0x00000087u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000087u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cdd7a;
L082cd9ce:
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cda60;
L082cd9d2:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 976));
    r3 = *(volatile uint32_t *)((_frame + 960));
    r3 = r3 + r2;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 968));
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r6;
    r3 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082cdc5a;
L082cd9f8:
    r3 = *(volatile uint32_t *)((_frame + 964));
    r8 = 0x083305ECu;
    r9 = 0x0832E881u;
    r4 = r3 + 0x0000000Au;
L082cda06:
    r3 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r7 = r6 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082cda6c;
L082cda10:
    r3 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082cda24;
L082cda18:
    r1 = 0x083305ECu;
    r0 = 0x0832E881u;
    r2 = 0x0BF3u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cda24:
    r7 = 0x083305ECu;
    r8 = 0x0832E881u;
    r10 = 0x00000000u;
L082cda2e:
    r3 = *(volatile uint32_t *)((_frame + 964));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r3 = r10 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082cdb3a;
L082cda3a:
    r3 = *(volatile uint32_t *)((_frame + 968));
    r1 = *(volatile uint32_t *)((_frame + 976));
    r2 = r3;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint8_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 960));
    r3 = 0x00000033u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r1)) = (uint8_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0605C7B6u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082cda60:
    r3 = *(volatile uint32_t *)((_frame + 960));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 116)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082cda6c:
    r0 = ext_082d05f8(r0, r1, r2, r3);
    r10 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cdb2c;
L082cda76:
    r5 = r7 + 0x00000018u;
    r3 = r11 + sh_lsl(r5, 2u);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_082d17e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 680)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 680));
    if (r3 != 0) goto L082cdaa2;
L082cda96:
    r2 = 0x0BCBu;
    r1 = r8;
    r0 = r9;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cdaa2:
    if (r7 != 0) goto L082cdaba;
L082cdaa4:
    r3 = r11 + sh_lsl(r5, 2u);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 680));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 680));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
L082cdaba:
    r5 = r11 + sh_lsl(r5, 2u);
    r1 = r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 680));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082cd4d8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    r2 = 0x000000A2u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2 * r7 + r3;
    r1 = r4 + 0x00000137u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x060C9FFFu;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x00000147u;
    r0 = r0 + r2;
    r0 = ext_083056a8(r0, r1, r2, r3);
    if (r0 == 0) goto L082cdb24;
L082cdb18:
    r2 = 0x0BE3u;
    r1 = r8;
    r0 = r9;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cdb24:
    r4 = r4 + 0x000001D9u;
L082cdb28:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082cda06;
L082cdb2c:
    r2 = 0x0BEAu;
    r1 = r8;
    r0 = r9;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082cdb28;
L082cdb3a:
    r0 = ext_082d068c(r0, r1, r2, r3);
    r6 = r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 100));
    if (r0 != 0) goto L082cdb60;
L082cdb46:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 104));
    if (r0 != 0) goto L082cdb74;
L082cdb4c:
    r9 = 0x00000002u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082cdb52:
    r2 = 0x0C05u;
    r1 = r7;
    r0 = r8;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082cdb92;
L082cdb60:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000004Cu;
    r0 = r0 + r2;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cdb46;
L082cdb70:
    r9 = r0;
    goto L082cdb88;
L082cdb74:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 + 0x0000004Cu;
    r0 = r0 + r2;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cdb4c;
L082cdb84:
    r9 = 0x00000001u;
L082cdb88:
    r3 = r11 + sh_lsl(r9, 2u);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 100));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cdb52;
L082cdb92:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r1 = 0x060CA047u;
    r3 = r9;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    if (r6 != 0) goto L082cdbc4;
L082cdbb8:
    r2 = 0x0C0Fu;
    r1 = r7;
    r0 = r8;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cdbc4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082cdbd8;
L082cdbcc:
    r2 = 0x00000C10u;
    r1 = r7;
    r0 = r8;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cdbd8:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_082d16cc(r0, r1, r2, r3);
    if (r0 == 0) goto L082cdbec;
L082cdbe0:
    r2 = 0x0C14u;
    r1 = r7;
    r0 = r8;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cdbec:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r0 = r6;
    r0 = ext_082d17e0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r3;
    r9 = r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9)) = (uint8_t)r3;
    r9 += 12;
    { uint64_t _s = (uint64_t)(r4) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = r4 + 0x0000000Fu;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    r2 = 0x0000002Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10 & 0xFFu;
    r0 = r2 * r0 + r3;
    r9 = 0x00000001u;
    r1 = r4 + 0x00000023u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 49)) = (uint8_t)r9;
    r0 = r0 + 0x00000148u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 684)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 680));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x060CA08Fu;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r0 = r9;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000052u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000052u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r10 = r10 + r9;
    goto L082cda2e;
L082cdc5a:
    r2 = 0x0C36u;
L082cdc5e:
    r1 = 0x083305ECu;
    r0 = 0x0832E881u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082cda60;
L082cdc84:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r4 = r4 + r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082cdd74;
L082cdc8e:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r6 = 0x14242404u;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r10 = r4 + 0x0000000Au;
    r7 = r3 + r9;
    r8 = 0x00000000u;
L082cdca2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r5 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082cdcbe;
L082cdcac:
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r2 = *(volatile uint32_t *)((_frame + 960));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r3;
    r3 = 0x00000033u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r9)) = (uint8_t)r3;
    goto L082cda60;
L082cdcbe:
    r3 = sh_lsl(r5, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = r4 + sh_lsl(r5, 1u);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 189));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082cdd6a;
L082cdcce:
    r0 = ext_082d0314(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 2052)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    if (r0 == 0) goto L082cdd24;
L082cdcda:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d17e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 424)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 2052));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 424));
    if (r3 != 0) goto L082cdcfc;
L082cdcf0:
    r1 = 0x083305ECu;
    r0 = 0x0832E881u;
    r2 = 0x0C48u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082cdcfc:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 189));
    r0 = ext_082d16cc(r0, r1, r2, r3);
    if (r0 != 0) goto L082cdd14;
L082cdd06:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 2052));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 189));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 424));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r2;
L082cdd14:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 189));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 190));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 114)) = (uint16_t)r3;
L082cdd24:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 2052));
    r1 = r10;
    r0 = ext_082cd7f4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 2052));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 424));
    r3 = sh_lsl(r5, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + r4;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 189));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r2 = 0x000000B3u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 * r5;
    { uint64_t _s = (uint64_t)(r1) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r7;
    r1 = r1 + r10;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 2052));
    r1 = 0x0605A80Eu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 424));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082cdd64:
    r8 = r8 + 0x00000001u;
    goto L082cdca2;
L082cdd6a:
    r1 = 0x0605A487u;
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082cdd64;
L082cdd74:
    r2 = 0x0C63u;
    goto L082cdc5e;
L082cdd7a:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 56));
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r1 = r1 + r2;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 100));
    if (r3 == 0) goto L082cdda2;
L082cdd94:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000004u;
    }
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
L082cdda2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 104));
    if (r3 == 0) goto L082cddb6;
L082cdda8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 80));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000004u;
    }
    if (!fZ) {
        r3 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
L082cddb6:
    r3 = *(volatile uint32_t *)((_frame + 972));
    r2 = *(volatile uint32_t *)((_frame + 960));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r3 = 0x00000033u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint8_t)r3;
    goto L082cda60;
    return r0;
}
