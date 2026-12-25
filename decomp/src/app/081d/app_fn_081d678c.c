/*
 * app_fn_081d678c -- S865 stock function at 0x081D678C.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GJ run, 2026-12-23): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs), or
 * left its coverage partial. Formed-input generation
 * (tools/ft_formed.py, with the Task FW build fixes, the
 * Task FY compare fixes, Task FZ joint steering and the
 * Task GI steering-vocabulary extensions enabled): the
 * input structure was derived from the function's own
 * instruction stream (0 pointer-arg accesses, 0 arg fields, 23 global fields); 64 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 6/6 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_081d678c__081d678c.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d4bc8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4c04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4cd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4d40(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081d678c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081d678c;
L081d678c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r0;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000048u;
    r0 = 0x2001u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000018u;
    r0 = 0x2009u;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r2 = 0x00000026u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000020u;
    r0 = r9;
    r0 = ext_081d4cd8(r0, r1, r2, r3);
    r3 = 0x200Au;
    { int64_t _d = (int64_t)(r9) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (r3)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Au;
    if (!fZ) goto L081d692a;
L081d67c4:
    r2 = 0x14209AF6u;
    r8 = *(volatile uint16_t *)((_frame + 894));
    r10 = *(volatile uint16_t *)((_frame + 892));
    r3 = r3 ? (r10 / r3) : 0;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
L081d67d6:
    r11 = 0x14209F30u;
    r5 = 0x14209F12u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 2));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = 0x14209EF1u;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r8;
    r0 = ext_081d4c04(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint32_t *)((_frame + 884)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d68ec;
L081d67fc:
    r3 = *(volatile uint16_t *)((_frame + 960));
    r2 = *(volatile uint16_t *)((_frame + 974));
    r3 = r8 - r3;
    r3 = r3 & 0xFFFFu;
    r2 = r8 - r2;
    *(volatile uint16_t *)((_frame + 900)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 908)) = (uint16_t)r2;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    r0 = ext_081d4c04(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 908));
    *(volatile uint16_t *)((_frame + 902)) = (uint16_t)r0;
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    r6 = 0x14209F06u;
    r0 = ext_081d4c04(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)((_frame + 902));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 2));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r8;
    r7 = 0x03FFu;
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = r7;
    }
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r7;
    }
    *(volatile uint16_t *)((_frame + 902)) = (uint16_t)r3;
    *(volatile uint16_t *)((_frame + 910)) = (uint16_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 6));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_081d4c04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r7;
    }
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r10;
    *(volatile uint16_t *)((_frame + 916)) = (uint16_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 6));
    r0 = ext_081d4c04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = r7;
    }
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r10;
    *(volatile uint32_t *)((_frame + 880)) = (uint32_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_081d4c04(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r7;
    }
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint16_t *)((_frame + 880));
    *(volatile uint32_t *)((_frame + 864)) = (uint32_t)r8;
    r1 = r0 & 0xFFFFu;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = ext_081d4c04(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 884));
    { int64_t _d = (int64_t)(r0) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r7)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r0 = r7;
    }
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN == fV)) {
        r3 = r7;
    }
    *(volatile uint16_t *)((_frame + 924)) = (uint16_t)r0;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + 6));
    r7 = r3 & 0xFFFFu;
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081d4bc8(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 876));
    *(volatile uint16_t *)((_frame + 930)) = (uint16_t)r0;
    r2 = 0x00000026u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 864) + 0x00000020u;
    r0 = r9;
    *(volatile uint16_t *)((_frame + 932)) = (uint16_t)r3;
    r0 = ext_081d4d40(r0, r1, r2, r3);
L081d68ec:
    r3 = 0x14209E00u;
    r1 = *(volatile uint16_t *)((_frame + 902));
    r2 = r4 + 0x00000024u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + (r2 << 1))) = (uint16_t)r1;
    r2 = r3 + sh_lsl(r4, 1u);
    r1 = *(volatile uint16_t *)((_frame + 910));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 102)) = (uint16_t)r1;
    r1 = r3 + sh_lsl(r4, 1u);
    r2 = *(volatile uint16_t *)((_frame + 916));
    r3 = *(volatile uint16_t *)((_frame + 930));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 42)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 52)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 62)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)((_frame + 924));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 22)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 82)) = (uint16_t)r3;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d692a:
    r2 = 0x14209AF4u;
    r10 = *(volatile uint16_t *)((_frame + 888));
    r8 = *(volatile uint16_t *)((_frame + 890));
    r3 = r3 ? (r10 / r3) : 0;
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    goto L081d67d6;
    return r0;
}
