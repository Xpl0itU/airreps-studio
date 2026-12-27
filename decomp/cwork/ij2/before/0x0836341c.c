/*
 * app_fn_0836341c -- S865 stock function at 0x0836341C.
 *
 * C conversion (Task FS, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FS run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 11/11 (full). Pool-relocation class: the literal-pool word lies outside the census span; the faithful VMA runner's verdict decides (Task FQ conviction, ae2_probe pool retry).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0836341c__0836341c.c.
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t fn_0836341c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0836341c;
L0836341c:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1424603Cu;
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r6 = (r1 >> 7) & 0x000001FFu;
    r6 = (r6 ^ r4);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 ^ sh_lsr(r1, 21u));
    r4 = (r1 >> 16) & 0x0000001Fu;
    r4 = (r4 ^ r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + sh_lsr(r1, 2u);
    r3 = sh_lsl(r1, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = (r2 & 0x0000001Fu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r4 = (r4 ^ 0x0000001Fu);
    }
    r4 = (r6 | sh_lsl(r4, 9u));
    r12 = (r12 ^ r2);
    r6 = (r12 & 0x00000002u);
    _res = (r4 & 0x00002000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r6;
    }
    lr_ = (r12 & 0x00000004u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = lr_;
    }
    r2 = (r12 & 0x00000001u);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        lr_ = r8;
    }
    _res = (r4 & 0x00001000u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r2;
    }
    r3 = (r12 & 0x00000008u);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r3;
    }
    if (!fZ) {
        r3 = r8;
    }
    _res = (r4 & 0x00000800u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r6;
    }
    if (!fZ) {
        r6 = r3;
    }
    if (!fZ) {
        r3 = r8;
    }
    _res = (r4 & 0x00000400u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = lr_;
    }
    r12 = (r12 & 0x00000010u);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        lr_ = r12;
    }
    if (!fZ) {
        r12 = r8;
    }
    _res = (r4 & 0x00000200u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r2;
    }
    if (!fZ) {
        r2 = r3;
    }
    if (!fZ) {
        r3 = r8;
    }
    _res = (r4 & 0x00000100u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r6;
    }
    if (!fZ) {
        r6 = r12;
    }
    if (!fZ) {
        r12 = r8;
    }
    _res = (r4 & 0x00000080u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r3;
    }
    if (!fZ) {
        r3 = r12;
    }
    if (!fZ) {
        r12 = r8;
    }
    _res = (r4 & 0x00000040u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r2;
    }
    if (!fZ) {
        r2 = lr_;
    }
    if (!fZ) {
        lr_ = r8;
    }
    _res = (r4 & 0x00000020u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r6;
    }
    if (!fZ) {
        r6 = r3;
    }
    if (!fZ) {
        r3 = r8;
    }
    _res = (r4 & 0x00000010u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r2;
    }
    if (!fZ) {
        r2 = r12;
    }
    if (!fZ) {
        r12 = r8;
    }
    _res = (r4 & 0x00000008u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r3;
    }
    if (!fZ) {
        r3 = r12;
    }
    if (!fZ) {
        r12 = r8;
    }
    _res = (r4 & 0x00000004u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = r6;
    }
    if (!fZ) {
        r6 = lr_;
    }
    if (!fZ) {
        lr_ = r8;
    }
    _res = (r4 & 0x00000002u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r8 = lr_;
    }
    if (!fZ) {
        lr_ = r3;
    }
    if (!fZ) {
        r3 = r8;
    }
    r4 = sh_lsl(r4, 0x0000001Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r4 = r2;
    }
    if (fN) {
        r2 = r6;
    }
    if (fN) {
        r6 = r4;
    }
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r7 = r1 >> (0x00000007u & 0xFFu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000001u;
    }
    if (r6 == 0) goto L08363526;
L08363522:
    r2 = (r2 | 0x00000002u);
L08363526:
    { int64_t _d = (int64_t)(lr_) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x00000000u)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08363530;
L0836352c:
    r2 = (r2 | 0x00000004u);
L08363530:
    if (r3 == 0) goto L08363536;
L08363532:
    r2 = (r2 | 0x00000008u);
L08363536:
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08363540;
L0836353c:
    r2 = (r2 | 0x00000010u);
L08363540:
    r3 = sh_lsl(r1, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & 0x00000020u);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13));
    r3 = r3 + sh_lsl(r7, 4u);
    r3 = r3 + r1;
    r3 = r3 + r2;
    r1 = 0x0000004Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 ? (r3 / r1) : 0;
    r2 = r3 - r1 * r2;
    r2 = sh_lsl(r2, 0x00000001u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 93));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = r2 - 0x0000004Fu;
    }
    if (r1 == 0) goto L08363588;
L0836356a:
    r0 = r0 + sh_lsr(r2, 3u);
    r4 = (r2 & 0x00000007u);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 38));
    r0 = sh_asr(r0, r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r0, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r2 = r1 ? (r3 / r1) : 0;
    }
    if (!fN) {
        r3 = r3 - r1 * r2;
    }
    if (!fN) {
        r5 = r5 + r3;
    }
    if (!fN) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    }
L08363588:
    r0 = r2 & 0xFFu;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
