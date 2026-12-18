/*
 * app_fn_0824e3c8 -- S865 stock function at 0x0824e3c8 (ledger extent 692 bytes).
 *
 * C conversion (Task EI, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ei.py, 2026-12-16): span 692; standard seeded differential PASS (128 cases, adjudicated under the declared frame-pointer relativization rule, Task DY class: hand case A's return value is a stack-derived pointer differing by the constant frame delta 0x420); generic directed corpora 148+96 compared, zero failures; bespoke corpus 19 cases, zero failures; block coverage 37/38 = the PROVEN REACHABLE SET. The bespoke corpus is the 17 steering-synthesis cases (15 of which form a LOCAL stack buffer -- unrepresentable under Task EG, excluded there as original-only evidence) converted to the frame-poke harness model (cwork/tools/frame_poke.py: a case's formed local state is declared as frame pokes at render-model frame offsets, applied to the original at the corresponding absolute stack addresses and to the candidate's private _frame immediately after its entry zeroing, before the first body instruction; declared in the case like the other environment models), plus 2 hand-built cases. All 17 synthesis cases now compare clean (18/38 -> 34/38 on the model alone). The one uncovered block, 0x0824e5f6, is PROVEN UNREACHABLE: it is the beq target at 0x0824e51c (r7 == 0), but the ite at 0x0824e510..514 assigns r7 = 2 (r5 != 0) or 1 (r5 == 0) unconditionally, no instruction between writes r7 (the 0x082652f0 call is abstracted in the harness and preserves callee-saved r7 under AAPCS), and there is no fall-through into the block.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08200e04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201074(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824daec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824dc94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824de10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082652f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0824e3c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824e3c8;
L0824e3c8:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r6 = r0;
    r0 = ext_0824daec(r0, r1, r2, r3);
    r7 = 0x0000001Au;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r7;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = r7;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000024u;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r0 = 0xF304u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    r1 = 0x060A920Eu;
    *(volatile uint32_t *)((_frame + 912)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 912)) + 4) = r3;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L0824e534;
L0824e418:
    r2 = r7;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r0 = 0xF304u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r1 = 0x060A925Fu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L0824e432:
    r1 = 0x1423AF82u;
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000024u;
    r0 = 0xF304u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r0 = ext_0824dc94(r0, r1, r2, r3);
    r0 = ext_08221790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e54c;
L0824e44e:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824e452:
    if (r5 == 0) goto L0824e456;
L0824e454:
    if (r3 == 0) goto L0824e482;
L0824e456:
    if (r4 == 0) goto L0824e482;
L0824e458:
    r3 = *(volatile uint8_t *)((_frame + 964));
    r2 = *(volatile uint8_t *)((_frame + 965));
    r3 = r3 + r2;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e482;
L0824e466:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000042u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 966));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000100u;
    }
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
L0824e482:
    r9 = *(volatile uint8_t *)((_frame + 965));
    r8 = *(volatile uint8_t *)((_frame + 964));
    r1 = 0x060A945Du;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r8;
    r3 = r6;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 916)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4) = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 968));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 969));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 970));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 971));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 973));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 967));
    r1 = 0x060A94BFu;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)((_frame + 966));
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 981));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 982));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 983));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 984));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 985));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 979));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x060A9520u;
    r3 = *(volatile uint8_t *)((_frame + 978));
    r0 = 0x08339008u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000002u;
    }
    if (fZ) {
        r7 = 0x00000001u;
    }
    r0 = ext_082652f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e5f6;
L0824e51e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000001u;
    }
    if (!fZ) {
        r4 = 0x00000002u;
    }
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r7;
    if (!fZ) goto L0824e5f8;
L0824e52e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
    goto L0824e5f8;
L0824e534:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e432;
L0824e53a:
    r1 = 0x060A92A6u;
    r0 = 0x08339008u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L0824e546:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824e54c:
    r3 = *(volatile uint8_t *)((_frame + 965));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e44e;
L0824e556:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000044u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e44e;
L0824e566:
    r7 = *(volatile uint8_t *)((_frame + 975));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e582;
L0824e56e:
    r2 = *(volatile uint8_t *)((_frame + 987));
    if (r2 != 0) goto L0824e5c8;
L0824e574:
    r1 = 0x060A92EEu;
    r0 = 0x08339008u;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r4 = r7;
L0824e57e:
    r3 = r4;
    goto L0824e452;
L0824e582:
    if (r7 != 0) goto L0824e5c4;
L0824e584:
    r4 = *(volatile uint8_t *)((_frame + 987));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e5de;
L0824e58c:
    r2 = r7;
    r1 = 0x060A934Cu;
    r0 = 0x08339008u;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000036u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 952)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000042u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000036u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000042u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L0824e57e;
L0824e5c4:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e5de;
L0824e5c8:
    r2 = *(volatile uint8_t *)((_frame + 987));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e5de;
L0824e5d0:
    r1 = 0x060A939Fu;
    r0 = 0x08339008u;
    r3 = r5;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e57e;
L0824e5de:
    r1 = 0x060A9401u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 966));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e452;
L0824e5f6:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824e5f8:
    r1 = 0x060A9581u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r4;
    r3 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x0830AC58u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r2 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = r4;
    r0 = ext_08200e04(r0, r1, r2, r3);
    if (r5 == 0) goto L0824e63c;
L0824e620:
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824e63c;
L0824e626:
    r1 = 0x060A95CEu;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r5;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08201074(r0, r1, r2, r3);
    goto L0824e546;
L0824e63c:
    r3 = (r8 | r9);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e648;
L0824e642:
    r0 = ext_0824e398(r0, r1, r2, r3);
    goto L0824e546;
L0824e648:
    r3 = r6;
    r1 = 0x060A9621u;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 966));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e666;
L0824e65c:
    r1 = *(volatile uint8_t *)((_frame + 974));
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = ext_0824de10(r0, r1, r2, r3);
L0824e666:
    r3 = *(volatile uint8_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e546;
L0824e670:
    r1 = *(volatile uint8_t *)((_frame + 986));
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000044u;
    r0 = ext_0824de10(r0, r1, r2, r3);
    goto L0824e546;
    return r0;
}
