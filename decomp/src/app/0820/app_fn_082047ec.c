/*
 * app_fn_082047ec -- S865 stock function at 0x082047EC.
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
 * instruction stream (5 pointer-arg accesses, 4 arg fields, 0 global fields); 99 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 17/17 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082047ec__082047ec.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082046bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c078(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1e6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c214(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082718e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082719ec(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_082047ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082047ec;
L082047ec:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 107));
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r6 = r0 + 0x00000007u;
    if (fZ) goto L082048fe;
L082047fe:
    r1 = r0 + 0x0000006Cu;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830FE9Fu;
    r0 = ext_0820c214(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082048fe;
L0820480e:
    r7 = r5;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r7 + 107));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r7 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r1;
    r2 = r0;
    r1 = (r2 >> 8) & 0x000000FFu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r1;
    r1 = (r2 >> 16) & 0x000000FFu;
    r2 = sh_lsr(r2, 0x00000018u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)((_frame + 964));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r2;
    r0 = r0 & 0xFFu;
    r2 = *(volatile uint8_t *)((_frame + 965));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r1;
    r0 = 0x08338C6Cu;
    r1 = 0x060644FDu;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r2;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 966)) = (uint8_t)r3;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_0820c078(r0, r1, r2, r3);
    r3 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08204868;
L08204858:
    r1 = r5;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082046bc(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08204862:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08204868:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x0000005Bu;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000027u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5 + 0x00000021u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000037u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = 0x2027u;
    r0 = ext_082718e4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082048a8;
L08204892:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082048a8;
L08204898:
    r1 = 0x0606456Du;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r0;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082048a0:
    r0 = 0x08338C6Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08204862;
L082048a8:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082719ec(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082048c2;
L082048b2:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082048c2;
L082048b8:
    r1 = 0x060645BEu;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r0;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082048a0;
L082048c2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 143));
    *(volatile uint8_t *)((_frame + 959)) = (uint8_t)r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000018u;
    r0 = ext_0820c1e6(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r3 - 0x00000002u;
    }
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000018u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint8_t *)((_frame + 952)) = (uint8_t)r3;
    }
    r0 = ext_08271984(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L08204900;
L082048ee:
    r3 = 0x03FFFFF9u;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08204900;
L082048f4:
    r1 = 0x0606461Du;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r0;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082048a0;
L082048fe:
    r4 = 0x03FFFFF1u;
L08204900:
    r1 = 0x06064679u;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r4;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082048a0;
    return r0;
}
