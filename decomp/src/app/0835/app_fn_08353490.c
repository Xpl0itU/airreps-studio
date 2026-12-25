/*
 * app_fn_08353490 -- S865 stock function at 0x08353490.
 *
 * C conversion (Task GJ, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GJ run, 2026-12-23): semantic PASS
 * (gcc13@-Os, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage 11/11 (full).
 * Candidate generated locally by tools/gen_band.py (sim backend);
 * source of record for the proof is
 * cwork/fp-band1/sim/fn_08353490__08353490.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834714c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08353340(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835eb1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835ebb8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08353490(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08353490;
L08353490:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xB0010000u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1536));
    _res = (r2 & 0x00000001u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r3;
    if (fZ) goto L083534a8;
L083534a0:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 1544));
    r2 = sh_lsl(r2, 0x00000012u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L083534da;
L083534a8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L083534c8;
L083534b0:
    r0 = ext_0835eb1c(r0, r1, r2, r3);
    r0 = ext_0834714c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468));
    r3 = (r3 & 0x00000007u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468)) = (uint8_t)r3;
L083534c4:
    r0 = ext_0835ebb8(r0, r1, r2, r3);
L083534c8:
    r3 = 0x0402445Cu;
    r0 = 0x04025B9Cu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r0 = ext_08353340(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L083534da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 468));
    r0 = sh_lsl(r3, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fZ) goto L083534c8;
L083534e2:
    r0 = ext_0835eb1c(r0, r1, r2, r3);
    r3 = 0x04025B98u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r0;
    r3 = 0xB10001ACu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = sh_lsl(r3, 0x00000011u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08353514;
L083534f2:
    r3 = 0xB1000024u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = sh_lsl(r3, 0x00000006u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itete: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = 0xB1000030u;
    }
    if (!fN) {
        r3 = (r3 >> 16) & 0x000003FFu;
    }
    if (fN) {
        r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    }
    if (!fN) {
        r3 = r3 + sh_lsl(r3, 1u);
    }
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (uint32_t)((int32_t)(r3 << 6) >> 24);
    }
    if (!fN) {
        r3 = (uint32_t)((int32_t)(r3 << 21) >> 24);
    }
L08353510:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10)) = (uint8_t)r3;
    goto L083534c4;
L08353514:
    r3 = 0x0000007Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08353510;
    return r0;
}
