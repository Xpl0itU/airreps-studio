/*
 * app_fn_08274a30 -- S865 stock function at 0x08274a30 (ledger extent 392 bytes).
 *
 * C conversion (Task EJ, 2026-12-16) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * Proof (verify_ej.py, 2026-12-16): span 392; standard seeded differential PASS (128 cases); generic directed corpora 148+96 compared, zero failures; bespoke corpus 6 hand-built cases, zero failures; block coverage 26/26. Task EA figure was 11/26. The function's last four parameters arrive as CALLER stack arguments: at entry [SP0] = arg5 (a config struct pointer), [SP0+4] = arg6, [SP0+8] = arg7, byte [SP0+0xc] = arg8, read by the body at [sp+0x70] / [sp+0x74] / [sp+0x78] / [sp+0x7c] after push.w + vpush + sub sp, 0x44. The bespoke corpus forms them through the frame-poke caller region (Task EI model; the record is in verify_ej.py's FP_RECORDS): arg6 != 0 opens block 0x08274a8a, arg7 != 0 block 0x08274a9a, and arg5 != 0 the 0x08274b3c arm, swept over byte [arg5+4] = 0..5 (0 also reaching 0x08274b7e with entry r2 == 0; 1..4 their orr variants at 0x08274b90 / 0x08274b9a / 0x08274ba4 / 0x08274bae; 5 the default exit 0x08274bb4).
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t app_fn_08274a30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08274a30;
L08274a30:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r9 = r1;
    r6 = r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    s16 = r3;
    r5 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000010u;
    r11 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000001Cu;
    r4 = *(volatile uint32_t *)((_frame + 1024));
    r10 = *(volatile uint8_t *)((_frame + 1036));
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = r7;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4)) + 4) = r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = r7;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r11 + 4)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r7;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r5;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r11;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1028));
    if (r3 == 0) goto L08274af6;
L08274a8a:
    r7 = r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 1;
    *(volatile uint16_t *)((_frame + 928)) = (uint16_t)r2;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r7;
L08274a96:
    r3 = *(volatile uint32_t *)((_frame + 1032));
    if (r3 == 0) goto L08274b00;
L08274a9a:
    r2 = r3;
    r7 = r11;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    *(volatile uint16_t *)((_frame + 940)) = (uint16_t)r1;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
L08274aa8:
    if (r4 == 0) goto L08274b0c;
L08274aaa:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)((_frame + 952));
    r2 = 0x00000001u;
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r9 = 0x0000007Fu;
    }
    if (!fZ) {
        r3 = 0x00000040u;
    }
    if (fZ) {
        r3 = 0x00000000u;
    }
    *(volatile uint8_t *)((_frame + 971)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r9;
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r2;
    if (r4 != 0) goto L08274b3c;
L08274ad0:
    r3 = (r3 | 0x00000013u);
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r3;
    r3 = 0x00000800u;
    *(volatile uint16_t *)((_frame + 954)) = (uint16_t)r3;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 958)) = (uint16_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 957)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r3;
    goto L08274b88;
L08274af6:
    { int64_t _d = (int64_t)(r10) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000001u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = 0x00000000u;
    }
    goto L08274a96;
L08274b00:
    { int64_t _d = (int64_t)(r10) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000001u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = r11;
    }
    if (!fZ) {
        r7 = 0x00000000u;
    }
    goto L08274aa8;
L08274b0c:
    r3 = 0x14241518u;
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 312));
    r2 = r8;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274aaa;
L08274b1e:
    *(volatile uint32_t *)((_frame + 916)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4) = r7;
    r2 = s16;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r4;
    r3 = r6;
    r1 = r10;
    r0 = r8;
    r0 = ext_08274788(r0, r1, r2, r3);
L08274b32:
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08274b3c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r2 != 0) goto L08274b8c;
L08274b40:
    r3 = (r3 | 0x00000013u);
L08274b44:
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)((_frame + 954)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 957)) = (uint8_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r3, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r2;
    *(volatile uint16_t *)((_frame + 958)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)((_frame + 961)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000032u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint8_t *)((_frame + 969)) = (uint8_t)r3;
    if (r6 != 0) goto L08274b88;
L08274b7e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = 0x14241532u;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r3;
    }
L08274b88:
    r4 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    goto L08274b1e;
L08274b8c:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274b96;
L08274b90:
    r3 = (r3 | 0x0000001Du);
    goto L08274b44;
L08274b96:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274ba0;
L08274b9a:
    r3 = (r3 | 0x00000012u);
    goto L08274b44;
L08274ba0:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274baa;
L08274ba4:
    r3 = (r3 | 0x00000010u);
    goto L08274b44;
L08274baa:
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274bb4;
L08274bae:
    r3 = (r3 | 0x00000015u);
    goto L08274b44;
L08274bb4:
    r0 = 0x03FFFFF1u;
    goto L08274b32;
    return r0;
}
