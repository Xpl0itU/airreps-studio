/*
 * app_fn_081e8c34 -- S865 stock function at 0x081e8c34.
 *
 * C conversion (Task FD, 2026-12-18) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FD run,
 * 2026-12-18): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * bespoke 22 compared, zero failures; block coverage 99/99.
 * The function is a global-state table builder over the
 * struct at 0x14230368: it fetches a context
 * (ext_081e62b0), allocates the item array and walks the
 * items, gating each on [item+0xc] <= 0x800, running a
 * 0xff fill loop, allocating the per-item field table
 * ([item+8] fields), and classifying each field through
 * the record ext_081e8568 writes at [sp+0x24] (class
 * byte at [sp+0x2c]). Task FD formed the globals, the
 * allocation chain (ext_081e6234 occurrences) and the
 * item fields on the context object, and closed every
 * arm (HAND builder _cases_081e8c34 in verify_ej.py):
 * the finish arm, the size-error and allocation-failure
 * exits, the field classes 0xf8/0xf0/0xc0 (via
 * ext_081e8474), 0xe0, 0xfc, 0xfe and plain, the
 * post-loop index walks and the r7/r8 sign chains.
 * ext_081e8568 is called twice per field on the joined
 * arms, so its class specs are issued in pairs.
 * Callees are external symbols (ext_*), resolved by the
 * link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e5f40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e608c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e60a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e616c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e6234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e62b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e7d54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e83bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e843c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8458(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e84ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8568(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e85e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8600(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8680(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e87d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8a50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e9326(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e933c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_081e8c34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081e8c34;
L081e8c34:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14230368u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e8d1e;
L081e8c42:
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_081e62b0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r0 = 0x0000001Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e6234(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8)) = (uint32_t)r0;
    r0 = ext_081e60a4(r0, r1, r2, r3);
    r0 = ext_081e616c(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e8c60:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    { int64_t _d = (int64_t)(r3) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r4)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e8c82;
L081e8c66:
    r3 = 0x1423038Cu;
    r0 = 0x0601BA9Cu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 36)) = r3;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 36)) + 4) = r3;
    r1 = r4;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 44)) = r4;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 44)) + 4) = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = ext_081e5f40(r0, r1, r2, r3);
    r0 = r4;
    goto L081e8cb0;
L081e8c82:
    r3 = 0x0000001Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 964));
    r10 = r3 * r4;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = r2 + r10;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r10)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    { int64_t _d = (int64_t)(r2) - (0x00000800u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000800u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081e8cb6;
L081e8ca0:
    r0 = 0x0601C9AFu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f68(r0, r1, r2, r3);
    r0 = ext_081e608c(r0, r1, r2, r3);
    r0 = ~0x00000004u;
L081e8cb0:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081e8cb6:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r0 = 0x0601B7B4u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r6 = r3 + sh_lsl(r3, 2u);
    r3 = r6;
    r2 = r4;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f40(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = r6;
    r7 = r3 + r10;
    r0 = ext_081e6234(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 16)) = (uint32_t)r0;
    r3 = r3 + r10;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    if (r0 != 0) goto L081e8cea;
L081e8ce0:
    r1 = r0;
    r0 = 0x0601C979u;
L081e8ce4:
    r0 = ext_081e5f68(r0, r1, r2, r3);
    goto L081e8d1e;
L081e8cea:
    r2 = r6;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e8cf6:
    r2 = 0x14230368u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r6 = r2 + r10;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r10));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e8d24;
L081e8d08:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r7;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e8d30;
L081e8d12:
    r0 = 0x0601BAF7u;
    r1 = r7;
L081e8d16:
    r0 = ext_081e5f68(r0, r1, r2, r3);
    r0 = ext_081e608c(r0, r1, r2, r3);
L081e8d1e:
    r0 = 0xFFFFFFFFu;
    goto L081e8cb0;
L081e8d24:
    r2 = r3 + sh_lsl(r3, 2u);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint8_t)r0;
    goto L081e8cf6;
L081e8d30:
    r0 = sh_lsl(r0, 0x00000002u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081e6234(r0, r1, r2, r3);
    r3 = 0x14230368u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r0 = r3 + r10;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    if (r1 != 0) goto L081e8d48;
L081e8d44:
    r0 = 0x0601C2FCu;
    goto L081e8d16;
L081e8d48:
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 4));
    r2 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r12 + 4)) + 4);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 12));
    r6 = r1 - 0x00000024u;
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 16));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12 + 20));
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = 0x00000050u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r6 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r2 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 - 0x000003C0u;
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 ? (r2 / r1) : 0;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r3;
    }
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r2;
    }
    r2 = 0x14230368u;
    r0 = 0x0601B76Bu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = r3 + r10;
    r8 = 0x0000000Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r6 = r8 * r3;
    r3 = r6;
    r2 = r4;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f40(r0, r1, r2, r3);
    r2 = 0x14230368u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r0 = r6;
    r9 = r3 + r10;
    r0 = ext_081e6234(r0, r1, r2, r3);
    r2 = 0x14230368u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 20)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = r3 + r10;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    if (r0 != 0) goto L081e8dca;
L081e8dc4:
    r1 = r0;
    r0 = 0x0601BACAu;
    goto L081e8ce4;
L081e8dca:
    r2 = r6;
    r1 = r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x14230368u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    r6 = r3 + r10;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r7;
    r0 = r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0xFFFFFFFFu;
L081e8df4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e8e68;
L081e8dfc:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0xFFFFFFFFu;
    r7 = r8;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r9 = r3;
L081e8e08:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    { int64_t _d = (int64_t)(r1) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r9)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e8e74;
L081e8e10:
    r9 = 0x00000000u;
    r3 = r9;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e8e18:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e9008;
L081e8e1e:
    r3 = r3 ? (r9 / r3) : 0;
    r9 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
L081e8e28:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e901c;
L081e8e32:
    r9 = 0x00000000u;
L081e8e36:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081e905e;
L081e8e40:
    r3 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L081e90a4;
L081e8e48:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L081e90aa;
L081e8e50:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e8e5c;
L081e8e54:
    r1 = r7;
    r0 = r4;
    r0 = ext_081e8600(r0, r1, r2, r3);
L081e8e5c:
    r2 = *(volatile uint32_t *)((_frame + 948));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4);
    r0 = r4;
    r0 = ext_081e8680(r0, r1, r2, r3);
    goto L081e90d0;
L081e8e68:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r3 = r8 * r7 + r3;
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    goto L081e8df4;
L081e8e74:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r1 = r9;
    r0 = r4;
    r0 = ext_081e8568(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r3) - (0x000000F8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e8f12;
L081e8e86:
    if ((fC && !fZ)) goto L081e8ea0;
L081e8e88:
    { int64_t _d = (int64_t)(r3) - (0x000000E0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000E0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e8fce;
L081e8e8e:
    { int64_t _d = (int64_t)(r3) - (0x000000F0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e8f12;
L081e8e92:
    { int64_t _d = (int64_t)(r3) - (0x000000C0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e8f12;
L081e8e96:
    r1 = r9;
    r0 = r4;
    r0 = ext_081e8a50(r0, r1, r2, r3);
    goto L081e8fc2;
L081e8ea0:
    { int64_t _d = (int64_t)(r3) - (0x000000FCu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FCu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e8ebe;
L081e8ea4:
    { int64_t _d = (int64_t)(r3) - (0x000000FEu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FEu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e8e96;
L081e8ea8:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_081e8474(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e8fee;
L081e8eb6:
    r0 = 0x0601BD9Du;
    r2 = r9;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e8f26;
L081e8ebe:
    r1 = r9;
    r0 = r4;
    r0 = ext_081e933c(r0, r1, r2, r3);
    r1 = r9;
    r0 = r4;
    r0 = ext_081e843c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = r9;
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    r0 = r4;
    r0 = ext_081e9326(r0, r1, r2, r3);
    r1 = r9;
    r0 = r4;
    r0 = ext_081e8458(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r1 = *(volatile uint32_t *)((_frame + 976));
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r9;
    r2 = r2 + r3;
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r1;
    r2 = 0x000000FEu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_081e85e6(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r3 = *(volatile uint32_t *)((_frame + 956));
L081e8f0a:
    r3 = r3 + r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    goto L081e8fc2;
L081e8f12:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_081e8474(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 956));
    if (r0 != 0) goto L081e8f64;
L081e8f20:
    r0 = 0x0601BEB4u;
    r2 = r9;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081e8f26:
    r0 = ext_081e5f68(r0, r1, r2, r3);
    r1 = r9;
    r0 = r4;
    r0 = ext_081e8a50(r0, r1, r2, r3);
    goto L081e8f8c;
L081e8f64:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 * r9 + r1;
    { int64_t _d = (int64_t)(r3) - (0x000000F8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F8u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r1;
    if (!fZ) goto L081e8f92;
L081e8f74:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e9000;
L081e8f78:
    r0 = 0x0601BE63u;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r9;
    r2 = r7;
    r0 = ext_081e5f68(r0, r1, r2, r3);
    r1 = r9;
    r0 = r4;
    r0 = ext_081e8600(r0, r1, r2, r3);
L081e8f8c:
    r9 = r9 + 0x00000001u;
    goto L081e8e08;
L081e8f92:
    { int64_t _d = (int64_t)(r3) - (0x000000F0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000F0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081e8fb4;
L081e8f96:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e9004;
L081e8f9c:
    r2 = r8;
    r0 = 0x0601BE13u;
    r3 = r9;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f68(r0, r1, r2, r3);
    r2 = 0x000000E0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r4;
    r0 = ext_081e85e6(r0, r1, r2, r3);
    goto L081e8f8c;
L081e8fb4:
    r2 = *(volatile uint32_t *)((_frame + 948));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 2))) = (uint32_t)r9;
    r3 = r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
L081e8fc2:
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r1 = r9;
    r0 = r4;
    r0 = ext_081e8568(r0, r1, r2, r3);
    goto L081e8f8c;
L081e8fce:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_081e8474(r0, r1, r2, r3);
    if (r0 != 0) goto L081e8fe0;
L081e8fd8:
    r0 = 0x0601BDD8u;
    r2 = r9;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e8f26;
L081e8fe0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r9 + r2;
    r2 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    goto L081e8fc2;
L081e8fee:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r1 = *(volatile uint32_t *)((_frame + 976));
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r9;
    r2 = r2 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    goto L081e8f0a;
L081e9000:
    r7 = r9;
    goto L081e8fc2;
L081e9004:
    r8 = r9;
    goto L081e8fc2;
L081e9008:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r2 = r0 * r3 + r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    { int64_t _d = (int64_t)(r2) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0xFFFFFFFFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r9 = r9 + r2;
    }
    goto L081e8e18;
L081e901c:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r9;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 960));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r3 = r3 + r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L081e9058;
L081e9030:
    r3 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    r1 = r9;
    r0 = r4;
    r0 = ext_081e9326(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r2 = *(volatile uint32_t *)((_frame + 960));
    r3 = r3 + r2;
    r2 = *(volatile uint32_t *)((_frame + 956));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    r1 = r9;
    r2 = 0x000000FEu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081e85e6(r0, r1, r2, r3);
L081e9058:
    r9 = r9 + 0x00000001u;
    goto L081e8e28;
L081e905e:
    { int64_t _d = (int64_t)(r7) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r9)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e9094;
L081e9062:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e907e;
L081e9068:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e9078;
L081e906c:
    r2 = *(volatile uint32_t *)((_frame + 952));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r3 << 2)));
    { int64_t _d = (int64_t)(r9) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r2)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081e9094;
L081e9076:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L081e9078:
    r2 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081e906c;
L081e907e:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r2 = r3 * r9;
    { uint64_t _s = (uint64_t)(r1) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 != 0) goto L081e909a;
L081e908c:
    r1 = r9;
    r0 = r4;
    r0 = ext_081e7d54(r0, r1, r2, r3);
L081e9094:
    r9 = r9 + 0x00000001u;
    goto L081e8e36;
L081e909a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r2)) = (uint16_t)r3;
    goto L081e9094;
L081e90a4:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e9104;
L081e90aa:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L081e9104;
L081e90ae:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081e90c0;
L081e90b2:
    r3 = *(volatile uint32_t *)((_frame + 952));
    r0 = r4;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r7 << 2)));
    r0 = ext_081e8600(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L081e90c0:
    r3 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081e90b2;
L081e90c6:
    r2 = 0x000000E0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r4;
    r0 = ext_081e85e6(r0, r1, r2, r3);
L081e90d0:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint32_t)r2;
    r12 = 0x0000000Cu;
L081e90d8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 8));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L081e9140;
L081e90e0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r10));
    r0 = r4;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r0 = ext_081e83bc(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L081e90fa;
L081e90f2:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081e87d8(r0, r1, r2, r3);
L081e90fa:
    r0 = r4;
    r0 = ext_081e84ac(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L081e8c60;
L081e9104:
    r3 = *(volatile uint32_t *)((_frame + 948));
    if (r3 != 0) goto L081e9110;
L081e9108:
    r3 = (r7 & r8);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (fZ) goto L081e90d0;
L081e9110:
    r2 = *(volatile uint32_t *)((_frame + 948));
    r0 = 0x0601BB85u;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r3 = r8;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081e5f68(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081e912e;
L081e9124:
    r2 = 0x000000E0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r4;
    r0 = ext_081e85e6(r0, r1, r2, r3);
L081e912e:
    r3 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L081e8e50;
L081e9136:
    r1 = r7;
    r0 = r4;
    r0 = ext_081e8600(r0, r1, r2, r3);
    goto L081e90d0;
L081e9140:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 20));
    r1 = r12 * r2;
    { int64_t _d = (int64_t)(r3) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r7;
    lr_ = r0 + r1;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + 2));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L081e90d8;
    return r0;
}
