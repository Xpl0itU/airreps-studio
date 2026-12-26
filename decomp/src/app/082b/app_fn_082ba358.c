/*
 * app_fn_082ba358 -- S865 stock function at 0x082ba358.
 *
 * C conversion (Task GZ, 2026-12-26) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GZ run, 2026-12-26): this unit's extent was established
 * by the Task GZ extent oracle (fused call-graph / Ghidra /
 * address-taken / reachable-closure evidence, calibrated at
 * 95.6% exact-or-8 agreement against 7,222 proven spans;
 * see RESULTS-GZ) at span 298 B, replacing the census
 * extent. Adjudicated with the full standing fix set (Task
 * FW build fixes, Task FY FRAME_RELATIVIZE + ENTRY_APSR=0,
 * Task FZ joint steering). Formed-input generation
 * (tools/ft_formed.py): the input structure was derived
 * from the function's own instruction stream (5 pointer-arg accesses, 2 arg fields, 5 global fields);
 * 88 formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage
 * 30/30 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend) from the original bytes; see
 * adjudication-gz.json for the full proof record.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829d53c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b9b64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b9bf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d287c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082ba358(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ba358;
L082ba358:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x14242404u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r5 = r0;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ba362:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082ba468;
L082ba368:
    switch (r3) {
    case 0: goto L082ba370;
    case 1: goto L082ba376;
    case 2: goto L082ba394;
    case 3: goto L082ba400;
    default: return r0; }
L082ba370:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ba372:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082ba362;
L082ba376:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000025u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4 + 0x00000190u;
    r0 = ext_082d287c(r0, r1, r2, r3);
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ba462;
L082ba388:
    r1 = r4;
    r0 = ext_082b9b64(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r6;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ba372;
L082ba394:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 114));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ba3ec;
L082ba39c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    r6 = sh_lsl(r3, 0x0000001Fu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ba3c4;
L082ba3a4:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 136)));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
    r0 = r4;
    r0 = ext_082b9bf0(r0, r1, r2, r3);
    if (r0 == 0) goto L082ba3c4;
L082ba3b8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138)) = (uint8_t)r3;
L082ba3c4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    r0 = sh_lsl(r3, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ba3ec;
L082ba3cc:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r4 + 136)));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082b9bf0(r0, r1, r2, r3);
    if (r0 == 0) goto L082ba3ec;
L082ba3e0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    r3 = (r3 & ~0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138)) = (uint8_t)r3;
L082ba3ec:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 114));
    r1 = sh_lsl(r3, 0x0000001Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ba3fc;
L082ba3f4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ba476;
L082ba3fc:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ba372;
L082ba400:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r6 == 0) goto L082ba412;
L082ba404:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = r3 + r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
L082ba412:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ba434;
L082ba41a:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0829d53c(r0, r1, r2, r3);
    if (r0 == 0) goto L082ba434;
L082ba428:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    r3 = (r3 & ~0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138)) = (uint8_t)r3;
L082ba434:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082ba456;
L082ba43c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0829d53c(r0, r1, r2, r3);
    if (r0 == 0) goto L082ba456;
L082ba44a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    r3 = (r3 & ~0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138)) = (uint8_t)r3;
L082ba456:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 138));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = 0x00000002u;
    }
    if (r6 != 0) goto L082ba47a;
L082ba462:
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082ba468:
    r1 = 0x0832FE3Du;
    r0 = 0x0832E881u;
    r2 = 0x0412u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082ba462;
L082ba476:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ba462;
L082ba47a:
    r0 = r6;
    r0 = ext_08309150(r0, r1, r2, r3);
    goto L082ba462;
    return r0;
}
