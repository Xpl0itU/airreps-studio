/*
 * app_fn_0835b230 -- S865 stock function at 0x0835B230.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 10/10 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_0835b230__0835b230.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08345c6a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345c7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345c7e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08347650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ade4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366288(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366a98(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0835b230(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835b230;
L0835b230:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x14245CF6u;
    r3 = 0x04025B98u;
    r4 = 0xB0010000u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 336)) = (uint16_t)r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 268)) = (uint16_t)r5;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 24));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 24)) = (uint16_t)r3;
    r3 = 0x142423EAu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x042900B4u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 552)) = (uint32_t)r3;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = 0x00000025u;
    }
    if (!fZ) {
        r6 = 0x0000005Bu;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 556)) = (uint32_t)r3;
    r0 = r5;
    r1 = 0x0000000Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08347650(r0, r1, r2, r3);
    r0 = r6;
    r1 = 0x00000028u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0835ade4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 528));
    r2 = 0xB10000FCu;
    r6 = 0x14245AC8u;
    r3 = (r3 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 528)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r3 = (r3 | 0x0000000Cu);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r3 = (r3 | 0x00000001u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r5;
    r0 = ext_08345c7e(r0, r1, r2, r3);
    r5 = r4;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r0;
L0835b29c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 546));
    r3 = (r3 & 0x0000001Fu);
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835b30e;
L0835b2a8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1684));
    r3 = sh_lsl(r3, 0x00000012u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835b2a8;
L0835b2b0:
    r2 = 0xB1000280u;
    r4 = 0xB0010000u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r6 = 0x14245C28u;
    r3 = (r3 & ~0x00002000u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1792));
    r3 = (r3 | 0x00100000u);
    r3 = (r3 | 0x00000400u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1792)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1797));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1797)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1798));
    r3 = (r3 | 0x00000010u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1798)) = (uint8_t)r3;
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366288(r0, r1, r2, r3);
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835b2ee:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 546));
    r3 = (r3 & 0x0000001Fu);
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835b33e;
L0835b2fa:
    r0 = ext_08345c6a(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 548)) = (uint32_t)r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 260));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r0 = ext_08345c7a(r0, r1, r2, r3);
    goto L0835b2ee;
L0835b30e:
    r0 = ext_08345c7e(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)((_frame + 996));
    r1 = *(volatile uint32_t *)((_frame + 1000));
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = ext_08366a98(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1004));
    { int64_t _d = (int64_t)(r3) - (0x00000064u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000064u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0835b29c;
L0835b324:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 546));
    r3 = (r3 & 0x0000001Fu);
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835b29c;
L0835b330:
    r1 = 0x060CDCBDu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
L0835b33e:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
