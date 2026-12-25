/*
 * app_fn_082925a4 -- S865 stock function at 0x082925A4.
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
 * instruction stream (19 pointer-arg accesses, 3 arg fields, 0 global fields); 81 formed
 * cases completed on the original and compared identical
 * on the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage 12/12 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_082925a4__082925a4.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c944(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829179c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082925a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082925a4;
L082925a4:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r1;
    r4 = r0;
    if (r0 == 0) goto L082925b0;
L082925ae:
    if (r1 != 0) goto L082925c0;
L082925b0:
    r1 = 0x06032AC7u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082925b4:
    r0 = 0x0830F7E3u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L082925bc:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082925c0:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082914ac(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L082925d2;
L082925cc:
    r1 = 0x06032A81u;
    r2 = r0;
    goto L082925b4;
L082925d2:
    r1 = r0 + 0x00000024u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x0000000Au;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r3 = sh_lsr(r3, 0x00000003u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 & ~0x00000078u) | ((r3 << 3) & 0x00000078u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 65));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 66));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30));
    r3 = (r3 & ~0x0000000Fu) | ((r2 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 67));
    r3 = (r3 & ~0x000000F0u) | ((r2 << 4) & 0x000000F0u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 67));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 68));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 32)) = (uint16_t)r3;
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34)) = (uint8_t)r6;
    r0 = r4;
    r0 = ext_0827c944(r0, r1, r2, r3);
    r0 = ext_0829179c(r0, r1, r2, r3);
    r1 = 0x060326D2u;
    r5 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F7E3u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    if (r5 != 0) goto L08292648;
L08292644:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082925bc;
L08292648:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r1 = 0x060326D2u;
    r0 = 0x0830F7E3u;
    r3 = (r3 & 0x00000001u);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08292644;
L0829265e:
    r3 = (r3 >> 0) & 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 34)) = (uint8_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082914ac(r0, r1, r2, r3);
    r1 = 0x06032695u;
    r5 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F7E3u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08292644;
L08292680:
    r1 = 0x06032695u;
    r0 = 0x0830F7E3u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 92));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 63));
    r0 = 0x0830F7E3u;
    r3 = (r3 & ~0x00000007u) | ((r2 << 0) & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 63)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 92));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 63));
    r3 = (r3 >> 3) & 0x00000001u;
    r2 = (r2 & ~0x00000008u) | ((r3 << 3) & 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 63)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 93));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 94));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 65)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 95));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 66)) = (uint8_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 93));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 92));
    *(volatile uint32_t *)((_frame + 992)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 94));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 92));
    r1 = 0x060324A0u;
    r2 = (r2 >> 3) & 0x00000001u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r3 = (r3 & 0x00000007u);
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4 + 0x00000023u;
    r0 = ext_0827c944(r0, r1, r2, r3);
    r0 = r6;
    goto L082925bc;
    return r0;
}
