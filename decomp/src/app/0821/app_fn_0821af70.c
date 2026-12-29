/*
 * app_fn_0821af70 -- S865 stock function at 0x0821AF70.
 *
 * C conversion (Task LN, 2026-12-28) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner via the wired ae2run daemon,
 * formed-input cases, fresh Task LN run, 2026-12-28): re-run of a
 * KZ-poisoned derivation on the fixed derive (standing: Task HM);
 * 67 formed cases completed on the original and
 * compared identical on the candidate, zero failures. Block
 * coverage 31/31 (full).
 * Formed-input generation (tools/ft_formed.py +
 * tools/gi_formed.py, Task GU configuration: frame
 * relativization, joint steering depth 12 / budget 48, GI
 * extensions, firmware build fixes; derive carrying the
 * Task KZ branch-join literal-provenance fix).
 * Joint steering drew 10 case(s); steering drew 1 case(s).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/cwork/fp-band1/sim/fn_0821af70__0821af70.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821a1f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a1f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a27a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821af54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082221a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082654bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0821af70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821af70;
L0821af70:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r0;
    r4 = r1;
    r5 = r2;
    r0 = ext_0821a1f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    if (fZ) goto L0821b032;
L0821af86:
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821b0cc;
L0821af8c:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821b11a;
L0821af92:
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_082221a8(r0, r1, r2, r3);
    r1 = r0;
    r7 = r0;
    r0 = r6;
    r0 = ext_0821a27a(r0, r1, r2, r3);
    r2 = r4;
    r8 = r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    r0 = r6;
    r0 = ext_0821a1f8(r0, r1, r2, r3);
    r1 = 0x0607E02Au;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r4 = r0;
    r3 = r8;
    r0 = 0x08339484u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821b008;
L0821afce:
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r1 = r8;
    r0 = r6;
    r0 = ext_0821af54(r0, r1, r2, r3);
L0821afd8:
    if (r4 == 0) goto L0821b02a;
L0821afda:
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r1 = r4;
    r0 = r6;
    r0 = ext_0821af54(r0, r1, r2, r3);
L0821afe4:
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082654bc(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r4 = r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x0607E090u;
    r0 = 0x08339484u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0821b000:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821b008:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821afd8;
L0821b00c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 8));
    { int64_t _d = (int64_t)(r2) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Bu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0821b01c;
L0821b012:
    r3 = 0x0A0Bu;
    r3 = sh_lsr(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r3, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0821b022;
L0821b01c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0821afd8;
L0821b022:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
    goto L0821afd8;
L0821b02a:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 994)) = (uint16_t)r3;
    goto L0821afe4;
L0821b032:
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = r4;
    r0 = r6;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    r0 = ext_0821a1f8(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r8 = r0;
    r0 = r6;
    r0 = ext_0821a27a(r0, r1, r2, r3);
    r1 = 0x0607E0EDu;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
    r7 = r0;
    r3 = r8;
    r0 = 0x08339484u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821b0a0;
L0821b068:
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r1 = r8;
    r0 = r6;
    r0 = ext_0821af54(r0, r1, r2, r3);
L0821b072:
    if (r7 == 0) goto L0821b0a8;
L0821b074:
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
    r1 = r7;
    r0 = r6;
    r0 = ext_0821af54(r0, r1, r2, r3);
L0821b07e:
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082654bc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r4 = r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x0607E154u;
    r0 = 0x08339484u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821b000;
L0821b0a0:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
    goto L0821b072;
L0821b0a8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821b07e;
L0821b0ae:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    { int64_t _d = (int64_t)(r1) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Bu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0821b0be;
L0821b0b4:
    r2 = 0x0A0Bu;
    r2 = sh_lsr(r2, r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0821b0c4;
L0821b0be:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0821b07e;
L0821b0c4:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 994)) = (uint16_t)r3;
    goto L0821b07e;
L0821b0cc:
    r2 = r4;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 976)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r0 = ext_0821a1f8(r0, r1, r2, r3);
    r1 = 0x0607E1BEu;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 == 0) goto L0821b112;
L0821b0ee:
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r1 = r4;
    r0 = r6;
    r0 = ext_0821af54(r0, r1, r2, r3);
L0821b0f8:
    r2 = r5;
    r1 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000008u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082654bc(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x0607E20Fu;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821b000;
L0821b112:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 982)) = (uint16_t)r3;
    goto L0821b0f8;
L0821b11a:
    r4 = 0x03FFFFF1u;
    goto L0821b000;
    return r0;
}
