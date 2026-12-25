/*
 * app_fn_08282fd8 -- S865 stock function at 0x08282FD8.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 7/7 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08282fd8__08282fd8.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281a86(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281aa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828379c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08282fd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08282fd8;
L08282fd8:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r1 + 0x0000000Fu;
    *(volatile uint32_t *)((_frame + 928)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 928)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 936)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 944)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 944)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 952)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 960)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 968)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 976)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 984)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r4;
    r7 = sh_lsr(r7, 0x00000004u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r8 = r0;
    r6 = r2;
    r9 = r3;
    r5 = (r1 & 0x0000000Fu);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
L08283012:
    r10 = r4 + 0x00000001u;
    r4 = r4 & 0xFFu;
    { int64_t _d = (int64_t)(r7) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r4)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000010u;
    if ((fC && !fZ)) goto L082830ca;
L08283020:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 928);
    r0 = ext_0828379c(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)((_frame + 928));
    r0 = (uint32_t)(uintptr_t)(_frame + 928);
    r0 = ext_08282fb0(r0, r1, r2, r3);
    r2 = sh_lsl(r4, 0x00000018u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 943));
    }
    r2 = 0x00000010u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 ^ 0x00000087u);
    }
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 928);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)((_frame + 943)) = (uint8_t)r3;
    }
    r0 = ext_08283798(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)((_frame + 944));
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
    r0 = ext_08282fb0(r0, r1, r2, r3);
    r3 = sh_lsl(r4, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 959));
    }
    if (fN) {
        r3 = (r3 ^ 0x00000087u);
    }
    if (fN) {
        *(volatile uint8_t *)((_frame + 959)) = (uint8_t)r3;
    }
    r6 = r6 + sh_lsl(r7, 4u);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082830ea;
L08283082:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = r5;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000040u;
    r5 = r5 + r3;
    r3 = 0x00000080u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + -16)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000010u;
L082830a0:
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r0 = ext_08281aa8(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r0 = ext_08281aa8(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_0828379c(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)((_frame + 1024));
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = r9;
    r0 = ext_08281a86(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L082830ca:
    r1 = r6 + sh_lsl(r4, 4u);
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r0 = ext_08281aa8(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r1 = r8;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000020u;
    r0 = ext_0828379c(r0, r1, r2, r3);
    r4 = r10;
    goto L08283012;
L082830ea:
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 928) + 0x00000030u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 928);
    goto L082830a0;
    return r0;
}
