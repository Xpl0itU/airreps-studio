/*
 * app_fn_082BAB2C -- S865 stock function at 0x082BAB2C.
 *
 * C conversion (Task GH, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (Task GH re-adjudication, 2026-12-23): this record
 * was one of the 54 Task GE candidate-nontermination stays.
 * Task GH convicted the class (RESULTS-GH S1): every one of
 * the 54 candidates was built by cprobe.section_bytes
 * extraction, which carries NO relocations, so each ext_
 * call in the candidate kept the assembler's placeholder --
 * a branch to the call's own address -- and the candidate
 * looped there forever. The section bytes were never
 * evidence for such a candidate. Under the fixed machinery
 * the candidate is the same object linked at the real VMA
 * (cprobe.linked_bytes binds each ext_<addr> to the true
 * target), and this record was re-adjudicated through the
 * full chain. Deciding proof: verify_band extended differential, 128 seeded cases PASS, block coverage 3/3 (full).
 * Candidate of record from Task GE's probe (winning source:
 * cwork/fp-band1/sim/fn_082bab2c__082bab2c.c); the proof runs the linked build of that
 * source (gcc13@-Os).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5f4e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5f84(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082bab2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082bab2c;
L082bab2c:
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 320));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r7 = r1;
    if (!fZ) goto L082bac4e;
L082bab44:
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    r0 = r9;
    r0 = ext_082b5f84(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 6));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 5));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    r3 = sh_lsl(r1, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | sh_lsl(r0, 8u));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r6 = r2 + sh_lsl(r2, 2u);
    r1 = sh_lsl(r1, 0x00000018u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | r0);
    r6 = r2 + sh_lsl(r6, 1u);
    r6 = r6 + r8;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 | 0xFF000000u);
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 334));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 328));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 26)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 329));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27)) = (uint8_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 330));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 38)) = (uint16_t)r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 332));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint16_t)r3;
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r3 * r2 + r8;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 337));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 335));
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7 + 7));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44)) = (uint16_t)r3;
    r0 = ext_082b5f4e(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 40));
    r5 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 27));
    r0 = ext_082b5f4e(r0, r1, r2, r3);
    r0 = r0 + r5;
    r0 = r0 + 0x0000012Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r0;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 52));
    r3 = 0x04E2u;
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 334));
    r1 = 0x00000064u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3 * r0;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r1 * r0 + r3;
    r3 = r2 ? (r3 / r2) : 0;
    r3 = r3 & 0xFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5));
    r3 = r3 + r2;
    r2 = 0x14242404u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 5)) = (uint8_t)r3;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1028));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    r3 = r3 + r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 1028)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 337));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 335));
    r1 = 0x060C735Cu;
    r3 = r3 + sh_lsl(r2, 16u);
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 334));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 332));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 330));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 329));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 328));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 52));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r1 = 0x060C73C4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082bac4e:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
