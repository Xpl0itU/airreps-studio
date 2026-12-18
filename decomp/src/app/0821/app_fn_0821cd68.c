/*
 * app_fn_0821cd68 -- S865 stock function at 0x0821cd68 (ledger extent 758 bytes).
 *
 * C conversion (Task EP, 2026-12-17) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, 2026-12-17): span 758; standard seeded differential PASS (128/128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 2 cases, zero failures; block coverage 38/38 (Task DZ figure was 36/38). The two residual blocks are the wrap arms of two 16-bit counter increments, gates probe-verified against the running original before the corpus was written: type 0x10 with halfword [0x1420733e] poked 0xffff takes 0x0821d040; type 0x40 with halfword [0x1420733c] poked 0xffff takes 0x0821d050. steering_synth produced 0 cases for this record; the --mine step gained 0.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218d7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082192c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c3a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c3f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c4d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822197c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828dcc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6dd4(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_0821cd68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0821cd68;
L0821cd68:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r1;
    r3 = r0;
    r4 = r1;
    r0 = 0x08339484u;
    r1 = 0x0607FF9Eu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d046;
L0821cd84:
    if ((fC && !fZ)) goto L0821cd9a;
L0821cd86:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821cf30;
L0821cd8c:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821cf96;
L0821cd92:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821ce84;
L0821cd96:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821cd9a:
    { int64_t _d = (int64_t)(r5) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000080u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d056;
L0821cda0:
    { int64_t _d = (int64_t)(r5) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000100u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d05a;
L0821cda8:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821cd96;
L0821cdac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    if (r4 != 0) goto L0821cdd4;
L0821cdc6:
    r1 = 0x060801FAu;
    r2 = 0x0654u;
    r0 = r1 + 0x0000004Eu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821cdd4:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_0821c3a8(r0, r1, r2, r3);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0822197c(r0, r1, r2, r3);
    if (r0 == 0) goto L0821cdee;
L0821cde6:
    r3 = 0xFFFFu;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
L0821cdee:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r5 = 0x1420733Cu;
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 1003));
    }
    r0 = r6;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 | 0x00000001u);
    }
    if (fN) {
        *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    }
    r0 = ext_082192c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint8_t *)((_frame + 1003));
    }
    r1 = 0x00000007u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000002u);
    }
    r0 = r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    }
    r0 = ext_0822197c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000002u;
    }
    if (fZ) {
        r3 = 0x00000000u;
    }
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    r0 = ext_0828dcc4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r0;
    r2 = ~sh_lsl(r3, 16u);
    r2 = ~sh_lsr(r2, 16u);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d050;
L0821ce5a:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5)) = (uint16_t)r2;
L0821ce5c:
    r3 = 0x1423315Du;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)((_frame + 976));
    r1 = r4 + 0x0000004Cu;
    r3 = (r3 | sh_lsl(r2, 28u));
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = r6;
    r0 = ext_0821c3f4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x06080251u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821d038;
L0821ce84:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r5 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    if (r4 != 0) goto L0821ceb2;
L0821cea4:
    r1 = 0x0607FFF8u;
    r2 = 0x05BEu;
    r0 = r1 + 0x0000004Eu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821ceb2:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_0821c3a8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r3;
    r0 = ext_08218d7c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = sh_lsl(r3, 0x0000001Au);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 1003));
    }
    r5 = r4 + 0x00000004u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 | 0x00000001u);
    }
    r0 = r5;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    }
    r0 = ext_082192c0(r0, r1, r2, r3);
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = r5;
    r0 = ext_0822197c(r0, r1, r2, r3);
    if (r0 != 0) goto L0821cefa;
L0821cef6:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821cf00;
L0821cefa:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
L0821cf00:
    r3 = 0xBABCu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    r0 = ext_0828dcc4(r0, r1, r2, r3);
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r0;
    r1 = r4 + 0x0000004Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = r5;
    r0 = ext_0821c3f4(r0, r1, r2, r3);
    r1 = 0x0608004Fu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821cf28:
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821cd96;
L0821cf30:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    if (r4 != 0) goto L0821cf58;
L0821cf4a:
    r1 = 0x0608009Cu;
    r2 = 0x05E2u;
    r0 = r1 + 0x0000004Eu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821cf58:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = 0xBABBu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = sh_lsl(r3, 0x0000001Au);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 1003));
    }
    r2 = 0x00000012u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 | 0x00000001u);
    }
    r1 = r4 + 0x0000004Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    }
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0821c3f4(r0, r1, r2, r3);
    r1 = 0x060800F3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821cf28;
L0821cf96:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r4 = r0;
    if (r5 != 0) goto L0821cfc4;
L0821cfb6:
    r1 = 0x06080142u;
    r2 = 0x0604u;
    r0 = r1 + 0x0000004Eu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821cfc4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint16_t *)((_frame + 970));
    r3 = (r3 & ~0x0000FFF0u) | ((r2 << 4) & 0x0000FFF0u);
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r0 = ext_082e6dd4(r0, r1, r2, r3);
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r4 = 0x1420733Eu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = *(volatile uint8_t *)((_frame + 970));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    r2 = (r2 & ~0x0000000Fu) | ((r3 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r2;
    r1 = r5 + 0x0000004Cu;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = ~sh_lsl(r3, 15u);
    r2 = ~sh_lsr(r2, 15u);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    if (r2 == 0) goto L0821d040;
L0821d028:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r2;
L0821d02a:
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0821c3f4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06080199u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821d038:
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821cd96;
L0821d040:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    goto L0821d02a;
L0821d046:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821d048:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_0821c4d8(r0, r1, r2, r3);
    goto L0821cd96;
L0821d050:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5)) = (uint16_t)r3;
    goto L0821ce5c;
L0821d056:
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821d048;
L0821d05a:
    r1 = 0x000000FEu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821d048;
    return r0;
}
