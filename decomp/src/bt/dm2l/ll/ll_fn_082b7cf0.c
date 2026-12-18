/*
 * ll_fn_082b7cf0 -- S865 stock function at 0x082b7cf0.
 *
 * C conversion (Task EQ, 2026-12-17) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, full chain, 2026-12-17): standard seeded differential PASS; generic directed corpora 99+46 compared, zero failures; block coverage 33/33 (band-era baseline 31/33, CQ-era miner reached 32/33 -- the current generic corpora close the last block). No bespoke builder exists for this record.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08298fc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b0074(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7a9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7b28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7bd0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7c30(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7c4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7c76(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b7cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ba7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ba870(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ba8c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083094b0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t ll_fn_082b7cf0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b7cf0;
L082b7cf0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = 0x00000000u;
    r9 = 0x14242404u;
    r4 = r0;
    r6 = r0 + 0x0000001Cu;
    r5 = r8;
    r10 = 0x000003E8u;
L082b7d0a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r7 = sh_lsl(r3, 0x0000001Eu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = r8 + 0x00000001u;
    if (fN) goto L082b802e;
L082b7d16:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r3 = 0x04E2u;
    r2 = r3 ? (r1 / r3) : 0;
    r2 = r1 - r3 * r2;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7fb6;
L082b7d2a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1290));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
L082b7d34:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r7 = 0x04E2u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r0 = r7 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082ba7fc(r0, r1, r2, r3);
    r3 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint8_t)r0;
    if (r0 == 0) goto L082b7d64;
L082b7d52:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r0 = r7 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082ba870(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint16_t)r0;
L082b7d64:
    r0 = r6;
    r0 = ext_082b7bd0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34));
    r1 = 0x060C6E50u;
    r7 = 0xC350u;
    r7 = r3 * r7;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    { uint64_t _s = (uint64_t)(r0) + (0x00000096u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000096u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r0;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000064u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0 ? (r7 / r0) : 0;
    r7 = r7 & 0xFFu;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r11) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r7)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082b8018;
L082b7d9c:
    { int64_t _d = (int64_t)(r11) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r7)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r11;
    r3 = 0x00000000u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r2 = r7;
    }
    *(volatile uint32_t *)((_frame + 968)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r2;
    r1 = 0x060C6E93u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r11;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 35)) = (uint8_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082b7dc2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37)) = (uint8_t)r3;
L082b7dd2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b804a;
L082b7ddc:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37));
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r2;
L082b7de4:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29));
    _res = (r3 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000126u;
    }
    if (fZ) {
        r3 = 0x000000E2u;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint16_t)r3;
    r1 = 0x00000096u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082b7c30(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint32_t)r0;
    { uint64_t _s = (uint64_t)(r0) + (0x00000096u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000096u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint32_t)r0;
    r0 = r6;
    r0 = ext_082b7c4c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000063u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000063u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72)) = (uint32_t)r0;
    if ((!fC || fZ)) goto L082b7e1e;
L082b7e12:
    r1 = 0x0832FDBDu;
    r0 = 0x0832E881u;
    r2 = 0x0256u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b7e1e:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 50));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    r3 = r10 * r3;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b7d0a;
L082b7e2c:
    r0 = ext_083094b0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint16_t)r0;
    r5 = sh_lsl(r3, 0x0000001Eu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b8052;
L082b7e3a:
    r0 = ext_082b7a9c(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r0;
L082b7e40:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 39));
    r7 = r4 + 0x00000068u;
    r5 = r4 + 0x00000070u;
    if (r3 == 0) goto L082b7e82;
L082b7e4e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29));
    r3 = 0x00000020u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(r2 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r2 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r2);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r3 = r3 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 48)) = (uint16_t)r3;
    r0 = r7;
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08298fc4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = sh_lsl(r3, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082b8058;
L082b7e6c:
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08298fc4(r0, r1, r2, r3);
L082b7e74:
    r2 = r4 + 0x00000080u;
    r1 = r5;
    r0 = r4 + 0x00000058u;
    r0 = ext_082b7b28(r0, r1, r2, r3);
L082b7e82:
    r0 = r4;
    r0 = ext_082b7c76(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r1 = 0x04E2u;
    r1 = r3 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37));
    r3 = (uint32_t)((int32_t)(int16_t)(r3 & 0xFFFFu) * (int32_t)(int16_t)(r2 & 0xFFFFu));
    r2 = r3 & 0xFFu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 + r1;
    r0 = 0x00000064u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0 * r3 + r2;
    r0 = r6;
    r3 = r1 ? (r3 / r1) : 0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r0 = ext_082b7cc4(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r8 = (r1 >> 0) & 0x00000FFFu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 160));
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 35));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33));
    r1 = sh_lsl(r1, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r1 | sh_lsl(r8, 15u));
    r8 = (r2 >> 0) & 0x00007FFFu;
    r1 = (r1 | r8);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 160)) = (uint32_t)r1;
    r3 = (r3 & 0x0000001Fu);
    r1 = (lr_ & 0x00000007u);
    r3 = (r3 | sh_lsl(r1, 5u));
    r1 = 0x0FFFFF00u;
    r0 = (r1 & sh_lsl(r0, 8u));
    r3 = (r3 | r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 | sh_lsl(r12, 28u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 164)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 980));
    r2 = (r3 >> 0) & 0x000FFFFFu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 168));
    r6 = (r6 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r6, 20u));
    r3 = (r3 & 0xFF000000u);
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 168)) = (uint32_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 171)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 173)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 177)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 69));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 178)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 70));
    r2 = (r2 & 0x0000000Fu);
    r3 = (r3 & 0x0000000Fu);
    r3 = (r3 | sh_lsl(r2, 4u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 179)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r3 = (r3 >> 4) & 0x000000FFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 180)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 181)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r2) + (r3) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = 0x14242404u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 183)) = (uint32_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18));
    r3 = (r3 & 0x0000001Fu);
    r3 = (r3 | sh_lsl(r2, 5u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 187)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192));
    r3 = (r3 & ~0x00000080u) | ((r2 << 7) & 0x00000080u);
    r1 = r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192)) = (uint8_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x000000C1u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r4 + 0x000000C9u;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309de0(r0, r1, r2, r3);
L082b7fb6:
    r7 = r5 + 0x0000050Au;
    r7 = r7 + r9;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
L082b7fbe:
    { int64_t _d = (int64_t)(r5) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000007u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082b7fee;
L082b7fc2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r1 = *(volatile uint32_t *)((_frame + 980));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 50));
    r11 = r7;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 1;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0x000000FAu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10 * r0;
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r0 = ext_082ba8c4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b7fbe;
L082b7fe8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint16_t)r3;
L082b7fee:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b8008;
L082b7ff2:
    r1 = 0x0832FDBDu;
    r0 = 0x0832E881u;
    r2 = 0x01F1u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1291));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42)) = (uint16_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
L082b8008:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r0 = 0x04E2u;
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082b0074(r0, r1, r2, r3);
    goto L082b7d34;
L082b8018:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r7 = 0x00000001u;
    }
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 33)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 35)) = (uint8_t)r3;
    goto L082b7dc2;
L082b802e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 37));
    r3 = r2 ? (r3 / r2) : 0;
    r0 = r6;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 36)) = (uint8_t)r3;
    r0 = ext_082b7bd0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000096u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000096u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r0;
    goto L082b7dd2;
L082b804a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r3;
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b7de4;
L082b8052:
    r3 = 0x78E52493u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 84)) = (uint32_t)r3;
    goto L082b7e40;
L082b8058:
    r3 = 0x900AFCFBu;
    r2 = 0xEED4E72Au;
    r1 = 0x32F6BB9Au;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 112)) = r2;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 112)) + 4) = r3;
    r3 = 0x55188B3Du;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120)) = r1;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r4 + 120)) + 4) = r3;
    goto L082b7e74;
    return r0;
}
