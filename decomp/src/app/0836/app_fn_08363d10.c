/*
 * app_fn_08363d10 -- S865 stock function at 0x08363D10.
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
 * (8 pointer-arg accesses, 6 arg fields, 0 global fields); 80 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage 5/5 (full). Formed-input route: the flat seeded corpora produced no comparable case; the promotion rests on the formed chain's cases.
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08363d10__08363d10.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08363d10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08363d10;
L08363d10:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 45));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 16));
    r4 = r0;
    r5 = r1;
    if (r3 == 0) goto L08363d2a;
L08363d1e:
    r1 = 0x0833168Bu;
    r0 = 0x0832E881u;
    r2 = 0x039Fu;
    r0 = ext_08366848(r0, r1, r2, r3);
L08363d2a:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    r2 = r3 * r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    r3 = r3 + sh_lsl(r2, 2u);
    r3 = (r3 & ~0xF0000000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17));
    if (r3 != 0) goto L08363d56;
L08363d42:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9));
    r1 = 0x00000025u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5 * r3 + r2;
    r2 = r1 ? (r3 / r1) : 0;
    r3 = r3 - r1 * r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
L08363d56:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10));
    r1 = 0x060D293Au;
    r3 = r3 + r5;
    r3 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 56));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r5;
    *(volatile uint32_t *)((_frame + 996)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r2;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
