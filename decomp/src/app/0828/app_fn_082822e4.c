/*
 * app_fn_082822e4 -- S865 stock function at 0x082822e4 (ledger extent 414 bytes).
 *
 * C conversion (Task DQ, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_dq.py, 2026-12-15): standard 128-case seeded differential PASS (earlier tranches) at span 414; generic directed corpora 244 compared, zero failures; bespoke corpus (5 cases: allocator slow path: the class-0 entry's block pointer at [T+0x14] with size word 0x1000 and [fp] == 4 (split path incl. the [fp]==4-only blocks), a huge size word for the not-blo [fp]==4 fallthrough, and size == cursor + 0x100 for the blo exit) zero failures; block coverage 28/28.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082821ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t app_fn_082822e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082822e4;
L082822e4:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x142416FCu;
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r5 = r0;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        { uint64_t _s = (uint64_t)(r0) + (0x00000005u);
          _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
          fV = (int)((((r0) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
        fN = (int)(_res >> 31); fZ = (_res == 0);
        r7 = _res;
    }
    r10 = r2;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r0 = r3 + sh_lsl(r0, 2u);
    }
    if (_itfZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
        r8 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3 + 40)) + 4);
    }
    if (_itfZ) {
        r7 = r3 + 0x00000030u;
    }
    if (!_itfZ) {
        r7 = r3 + sh_lsl(r7, 2u);
    }
    r3 = r3 + r5;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 368));
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!_itfZ) {
        r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    }
    if (r3 == 0) goto L08282330;
L0828231a:
    if (r5 != 0) goto L0828232a;
L0828231c:
    r1 = 0x06029A9Bu;
    r2 = r5;
L08282320:
    r0 = 0x0830F7ACu;
    r0 = ext_081fc2b8(r0, r1, r2, r3);
L08282326:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08282468;
L0828232a:
    r1 = 0x06029A64u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08282320;
L08282330:
    r11 = 0x142416F8u;
    r4 = 0x142418A8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + (r5 << 2)));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r1 + r3;
    r6 = r6 + r1;
    r6 = (r6 & ~0x00000003u);
    r0 = ext_0829688c(r0, r1, r2, r3);
    r1 = r6;
    r0 = r5;
    r0 = ext_082821ec(r0, r1, r2, r3);
    r9 = r4;
    if (r0 != 0) goto L08282360;
L0828235a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)((_frame + 980));
    if (r4 != 0) goto L08282396;
L08282360:
    r0 = ext_082968cc(r0, r1, r2, r3);
    if (r5 != 0) goto L08282374;
L08282366:
    r1 = 0x0602998Cu;
    r0 = 0x0830F7ACu;
    r3 = r6;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2b8(r0, r1, r2, r3);
    goto L08282326;
L08282374:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282326;
L08282378:
    r3 = r6;
    r6 = 0x142418B9u;
    r1 = 0x0602993Eu;
    r0 = 0x0830F7ACu;
    r2 = r5;
    r0 = ext_081fc2b8(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282326;
L0828238c:
    r0 = r5;
    r0 = ext_08282288(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r5;
    goto L08282326;
L08282396:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0xC0000000u);
    r3 = r3 + r4;
    r2 = r2 + r8;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082823b2;
L082823a4:
    r2 = 0x060DEF3Bu;
    r3 = 0x01E5u;
    r1 = r2 + 0x00000045u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082823b2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r5 << 2)));
    r3 = (r3 & ~0xC0000000u);
    r12 = r2 + 0x00000004u;
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r0 + r12;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000004u - r2;
    if (!fC) goto L0828246e;
L082823d0:
    { uint64_t _s = (uint64_t)(r6) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r4) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r6)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r0)) = (uint32_t)r3;
    if (!fZ) goto L082823fe;
L082823e6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = (r7 & ~0xC0000000u);
    r3 = r3 + r1;
    r12 = r0 + r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r3)) = (uint16_t)r7;
    r3 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + 2)) = (uint16_t)r3;
L082823fe:
    r0 = 0x142418B9u;
    r3 = (r6 | 0x40000000u);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r6;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r0 = r4 + r1;
    if (!fZ) goto L0828247a;
L08282414:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r1)) = (uint16_t)r3;
    r3 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint16_t)r3;
L0828241c:
    r0 = ext_082968cc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r1 = r3 + sh_lsl(r5, 2u);
    r7 = sh_lsl(r5, 0x00000002u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 64));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 64)) = (uint32_t)r2;
    if (r5 != 0) goto L08282440;
L08282432:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = (r0 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r2) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r0)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52)) = (uint32_t)r2;
L08282440:
    r3 = r3 + r7;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76));
    r2 = r8 - r2;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfC && !_itfZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76)) = (uint32_t)r2;
    }
    if (r5 != 0) goto L08282460;
L08282452:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11));
    r1 = r5;
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0828380c(r0, r1, r2, r3);
L08282460:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r5 << 2)));
    { uint64_t _s = (uint64_t)(r0) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = r0 + r4;
L08282468:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828246e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7)) = (uint32_t)r3;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r6 = (r6 & ~0xC0000000u);
    goto L082823fe;
L0828247a:
    r1 = 0x142416F4u;
    r0 = ext_08283798(r0, r1, r2, r3);
    goto L0828241c;
    return r0;
}
