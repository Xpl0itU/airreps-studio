/*
 * app_fn_082b6910 -- S865 stock function at 0x082B6910. Not a census row: a Ghidra-only entry in the CM4 app segment, adjudicated as an out-of-census candidate.
 *
 * C conversion (Task GE, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GE run, 2026-12-22): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py, with the
 * Task FW build fixes, the Task FY compare fixes and
 * Task FZ joint steering enabled): the input structure
 * was derived from the function's own instruction stream
 * (21 pointer-arg accesses, 14 arg fields, 0 global fields); 67 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 12/12 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082b6910__082b6910.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5f34(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082b6910(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b6910;
L082b6910:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 56)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 7));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 88));
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 76)) = (uint32_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 13));
    r5 = r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 11));
    r1 = r1 + sh_lsl(r3, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint32_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 42)) = (uint16_t)r3;
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 84));
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b6980;
L082b694e:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000005Cu;
    r2 = r3;
    lr_ = 0x0000000Bu;
L082b695a:
    { int64_t _d = (int64_t)(r12) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (r3)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x0000000Bu;
    if ((fC && !fZ)) goto L082b69e6;
L082b6962:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L082b6980;
L082b6968:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    *(volatile uint32_t *)((_frame + 984)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C6D2Fu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80)) = (uint32_t)r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    r2 = r2 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint32_t)r2;
L082b6980:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 80));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 47));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 72));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r1 = r7;
    r0 = ext_082b5f34(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r0;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r2 = *(volatile uint32_t *)((_frame + 996));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    r1 = r7;
    r0 = ext_082b5f34(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r0;
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 25));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 60));
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6a06;
L082b69b8:
    r1 = 0x0832FDA8u;
    r0 = 0x0832E881u;
    r2 = 0x0000008Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082b69c2:
    r6 = r6 * r8;
    { int64_t _d = (int64_t)(r6) - (sh_lsr(r7, 1u));
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (sh_lsr(r7, 1u))) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = 0x00000001u;
    }
    if ((!fC || fZ)) {
        r3 = 0x00000000u;
    }
L082b69d0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 45)) = (uint8_t)r3;
    r0 = r5;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 5)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 6)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L082b69e6:
    r6 = lr_ * r3 + r4;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -8));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 93));
    r7 = (r6 | sh_lsl(r7, 16u));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + -11));
    r6 = r7 * r6;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r6)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r2 = r6;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082b695a;
L082b6a06:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b69c2;
L082b6a0c:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082b69d0;
    return r0;
}
