/*
 * lc_fn_082f50a0 -- S865 stock function at 0x082f50a0 (ledger extent 762 bytes).
 *
 * C conversion (Task EC, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ec.py, 2026-12-15): span 762; standard seeded differential PASS; generic directed corpora 8+5 compared, zero failures; bespoke corpus 10 hand-built ring-buffer cases, zero failures; block coverage 47/47. The bespoke corpus forms the two remainder states the seeded corpora never reach: segment-1 length 2-3 (pair count ip == 1, r8 == 0 at the loop-exit compare, block 0x082F50F0) and segment-1 length 4-17 (remainder-switch exit with r6 == -1 exactly, block 0x082F5398), by building the ring in scratch with controlled cursor/end words instead of the corpora's independent seeded pointers. History: the Task DZ standard FAIL was the Unicorn ITSTATE artefact (exonerated in EA/EB); the candidate is unchanged.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>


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
uint32_t lc_fn_082f50a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f50a0;
L082f50a0:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = r9;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r4) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r6)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082f5160;
L082f50ae:
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    _res = (r7 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f50be;
L082f50b6:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L082f50be:
    r12 = (uint32_t)((int32_t)r7 >> (0x00000001u & 0xFFu));
    { int64_t _d = (int64_t)(r12) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000001u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = _res;
    if (fN) goto L082f515e;
L082f50c8:
    r9 = r0;
    r7 = (r8 & 0x00000007u);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r6 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9)) = (uint8_t)r4;
    r9 += 2;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1)) = (uint8_t)r5;
    r5 = r9 + 0x00000002u;
    { uint64_t _s = (uint64_t)(r6) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r6 = r8 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f52d8;
L082f50f0:
    goto L082f515a;
L082f50f2:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r7;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r9;
    r5 += 2;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r7;
    r7 = r5;
    r8 = r4;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8));
    r8 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r9;
    r7 += 2;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -1)) = (uint8_t)r8;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 2)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r6) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0xFFFFFFFFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f50f2;
L082f515a:
    r0 = r0 + sh_lsl(r12, 1u);
L082f515e:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
L082f5160:
    _res = (r2 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f516e;
L082f5166:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L082f516e:
    r2 = sh_asr(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = _res;
    if (fN) goto L082f5208;
L082f5176:
    r4 = r6;
    r7 = (r12 & 0x00000007u);
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r9;
    r0 += 2;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r5 = r12 + 0xFFFFFFFFu;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f5218;
L082f519a:
    goto L082f5204;
L082f519c:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r9;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r12;
    r0 += 2;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    r9 = r0;
    r12 = r4;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12));
    r12 += 2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9)) = (uint8_t)r7;
    r9 += 2;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + -1)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 6)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 9)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10)) = (uint8_t)r7;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x0000000Eu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x0000000Eu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r5) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0xFFFFFFFFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f519c;
L082f5204:
    r6 = r6 + sh_lsl(r2, 1u);
L082f5208:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r6;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    r9 = *(uint32_t *)(_frame + 1020);
    return r0;
L082f5218:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f519c;
L082f521c:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f52b8;
L082f5220:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f52a2;
L082f5224:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f528c;
L082f5228:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5276;
L082f522c:
    { int64_t _d = (int64_t)(r7) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000005u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5260;
L082f5230:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f524a;
L082f5234:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f524a:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r9;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5260:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5276:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r9;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f528c:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f52a2:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r9;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f52b8:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -2)) = (uint8_t)r12;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r5) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0xFFFFFFFFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f519c;
L082f52d6:
    goto L082f5204;
L082f52d8:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f50f2;
L082f52de:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f537a;
L082f52e2:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5364;
L082f52e6:
    { int64_t _d = (int64_t)(r7) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000003u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f534e;
L082f52ea:
    { int64_t _d = (int64_t)(r7) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000004u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5338;
L082f52ee:
    { int64_t _d = (int64_t)(r7) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000005u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f5322;
L082f52f2:
    { int64_t _d = (int64_t)(r7) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000006u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f530c;
L082f52f6:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r9;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f530c:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r7;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5322:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r9;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5338:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r9;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f534e:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r7;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r8;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f5364:
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r9;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r7;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f537a:
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -2)) = (uint8_t)r8;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -1)) = (uint8_t)r9;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { uint64_t _s = (uint64_t)(r5) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r6) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0xFFFFFFFFu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f50f2;
L082f5398:
    goto L082f515a;
    return r0;
}
