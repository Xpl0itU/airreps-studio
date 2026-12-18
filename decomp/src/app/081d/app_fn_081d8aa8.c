/*
 * app_fn_081d8aa8 -- S865 stock function at 0x081d8aa8 (ledger extent 618 bytes).
 *
 * C conversion (Task EI, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ei.py, 2026-12-16): span 618; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 22 cases, zero failures; block coverage 34/34. Task EG's single 'unsatisfiable' edge (0x081d8aec) is a SOLVER PROVENANCE LOSS, not a truly unsatisfiable edge: the synthesiser constant-folded entry r1's provenance through its valid-object seed. The actual entry gate chain is entry r1 <= 3 (bls at 0x081d8aba), entry r2 in {1,2} (subs/cmp/bls at 0x081d8ad4..d8), entry r3 bit 7 clear (lsls/bpl at 0x081d8ae2..e4) -- all entry-register state, hand-formed in a 12-case sweep (which also covers 0x081d8bfa's neighbours). The downstream blocks are gated on a RAM record table at 0x1420a14e (literal at 0x081d8d30), stride 6, formed by pokes in 7 targeted cases: byte0 gates 0x081d8c1c / 0x081d8d00, byte4 is compared with entry r2, byte5 with entry r3, the halfword at +2 drives 0x081d8c70 / ccc / cda / cec through its minus-one value, and the 0x081d8ca6 halfword reads are the table's own +2 slots for records 0..3 (r8 is the table base, watch-verified; the driver's own slot is zeroed by the strh at 0x081d8c92 before the reads).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_082263f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309710(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_081d8aa8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d8aa8;
L081d8aa8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    r4 = r1;
    r7 = r2;
    r5 = r3;
    if ((!fC || fZ)) goto L081d8ad4;
L081d8abc:
    r3 = r1;
    r1 = 0x0600D24Au;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d8ac2:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ~0x00000001u;
L081d8acc:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d8ad4:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081d8ae2;
L081d8ada:
    r1 = 0x0600D282u;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8ac2;
L081d8ae2:
    r2 = sh_lsl(r3, 0x00000018u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d8aec;
L081d8ae6:
    r1 = 0x0600D2B4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8ac2;
L081d8aec:
    r2 = 0x000001F8u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 456) + 0x00000018u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x1420A14Eu;
    r1 = r4 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0xBB80u;
    r2 = 0xAC44u;
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r2;
    }
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r6 = r8 + r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r1));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8c54;
L081d8b20:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8c1c;
L081d8b24:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 456) + 0x00000018u;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 476)) = (uint32_t)r3;
    r0 = ext_082263f0(r0, r1, r2, r3);
    r2 = 0xA202030Cu;
    r1 = 0xA2020308u;
    r10 = 0xA2020304u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r8 = r1;
    }
    if ((fC && !fZ)) {
        r8 = r2;
    }
    r0 = sh_lsl(r4, 0x00000003u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _res = (r4 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    r9 = 0x00000003u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (!fZ) {
        r2 = 0x00000010u;
    }
    r3 = r1 << (r0 & 0xFFu);
    r9 = r9 << (r0 & 0xFFu);
    { int64_t _d = (int64_t)(r7) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r1)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 472)) = (uint32_t)r3;
    r11 = ~r9;
    r3 = *(volatile uint32_t *)((_frame + 476));
    *(volatile uint32_t *)((_frame + 476)) = (uint32_t)r2;
    if (!fZ) goto L081d8bfa;
L081d8b6a:
    r1 = r3;
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r3 = (r3 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint8_t)r7;
L081d8b80:
    r2 = *(volatile uint32_t *)((_frame + 476));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = 0x017Fu;
    r3 = sh_lsl(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r5 << (r2 & 0xFFu);
    r0 = (r0 & r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & ~r3);
    r1 = (r1 | r0);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r1;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = (r5 | 0x00000100u);
    r2 = r1 << (r2 & 0xFFu);
    r2 = (r2 & r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r6 & ~r3);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = *(volatile uint32_t *)((_frame + 472));
    r3 = (r2 & ~r3);
    r3 = (r3 | r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0xA2020300u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x1420A14Eu;
    r3 = (r3 & ~r1);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r2)) = (uint8_t)r1;
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    r1 = 0x0600D2E9u;
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 460)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 460)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
L081d8bf0:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081d8bf6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8acc;
L081d8bfa:
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r11 = (r3 & r11);
    r3 = *(volatile uint32_t *)((_frame + 472));
    r9 = (r9 & r3);
    r3 = (r11 | r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint8_t)r3;
    goto L081d8b80;
L081d8c1c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8c3e;
L081d8c24:
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8c3e;
L081d8c28:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r1 = 0x0600D33Au;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 460)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 460)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r2;
    r3 = r4;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8bf0;
L081d8c3e:
    *(volatile uint32_t *)((_frame + 464)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 464)) + 4) = r5;
    r1 = 0x0600D391u;
    *(volatile uint32_t *)((_frame + 456)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 456)) + 4) = r3;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d8c4c:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d8ce6;
L081d8c54:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8d00;
L081d8c58:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8cf0;
L081d8c60:
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8cf0;
L081d8c64:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r7 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r7;
    if (!fZ) goto L081d8ccc;
L081d8c70:
    r12 = 0xA2020300u;
    lr_ = r4 << (0x00000003u & 0xFFu);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 << (lr_ & 0xFFu);
    r2 = (r2 & ~r0);
    r2 = (r2 | r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r2;
    r0 = 0x08339318u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r1)) = (uint8_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint16_t)r7;
    r1 = 0x0600D40Du;
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 460)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 460)) + 4) = r7;
    r3 = r4;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    if (r4 != 0) goto L081d8d0e;
L081d8cc0:
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 456) + 0x00000018u;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082263f0(r0, r1, r2, r3);
    goto L081d8bf6;
L081d8ccc:
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 460)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 460)) + 4) = r7;
    r3 = r4;
    r2 = 0x00000004u;
    if ((fN == fV)) goto L081d8cec;
L081d8cda:
    r1 = 0x0600D45Fu;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r9;
L081d8ce6:
    r0 = 0xFFFFFFFFu;
    goto L081d8acc;
L081d8cec:
    r1 = 0x0600D4C0u;
    goto L081d8bf0;
L081d8cf0:
    *(volatile uint32_t *)((_frame + 456)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 456)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 464)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 464)) + 4) = r5;
    r1 = 0x0600D518u;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8c4c;
L081d8d00:
    r1 = 0x0600D5A0u;
    r0 = 0x08339318u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d8ce6;
L081d8d0e:
    r0 = r7;
    goto L081d8acc;
    return r0;
}
