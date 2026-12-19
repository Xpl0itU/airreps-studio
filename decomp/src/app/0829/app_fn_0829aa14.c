/*
 * app_fn_0829aa14 -- S865 stock function at 0x0829aa14.
 *
 * C conversion (Task FI, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI run,
 * 2026-12-19): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * block coverage 34/34 (full).
 * This record carried the win_00000000 signature (Task FH
 * section 6, unconvicted). Task FI minimised std case 5 and
 * convicted the harness entry model: the entry push stores
 * the incoming r6 at [sp-0x1c] and a frame table walk at
 * 0x0829abfc reads the pushed slot's high half back as
 * data, storing it to the low RAM window; the candidate's
 * zero-initialised callee-saved locals read back 0. The
 * record is declared for the entry-register model
 * (gen_band.ENTRY_REGS): its r4-r12 locals initialise from
 * the runner-seeded regs_in page (seeded identically for
 * both sides, outside every compared window). Layer:
 * harness, not the candidate. Detail in RESULTS-FI
 * section 2.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309bb0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0829aa14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = *(volatile uint32_t *)(uintptr_t)0x50000000u;
    uint32_t r5 = *(volatile uint32_t *)(uintptr_t)0x50000004u;
    uint32_t r6 = *(volatile uint32_t *)(uintptr_t)0x50000008u;
    uint32_t r7 = *(volatile uint32_t *)(uintptr_t)0x5000000cu;
    uint32_t r8 = *(volatile uint32_t *)(uintptr_t)0x50000010u;
    uint32_t r9 = *(volatile uint32_t *)(uintptr_t)0x50000014u;
    uint32_t r10 = *(volatile uint32_t *)(uintptr_t)0x50000018u;
    uint32_t r11 = *(volatile uint32_t *)(uintptr_t)0x5000001cu;
    uint32_t r12 = *(volatile uint32_t *)(uintptr_t)0x50000020u;
    uint32_t lr_ = *(volatile uint32_t *)(uintptr_t)0x50000024u, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0829aa14;
L0829aa14:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = r2;
    r2 = 0x0830C01Cu;
    r5 = r0;
    r4 = r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    lr_ = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000008u;
    r9 = r2;
    r6 = r3;
    r3 = lr_;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 += 8;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r9 + 10));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r9 = (uint32_t)_ea;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r1;
    r12 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000014u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r10 = r2;
    r3 = r12;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r3 + 4) = r1;
    r3 += 8;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r10 + 20));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r10 = (uint32_t)_ea;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3)) = (uint16_t)r1;
    r8 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000020u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + 4));
    r9 = r8;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 4) = r1;
    r9 += 8;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r2 + 30));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r2 = (uint32_t)_ea;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r1;
    r11 = (uint32_t)(uintptr_t)(_frame + 672) + 0x0000002Cu;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r10 = 0x14241D38u;
    r9 = r11;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r9 + 4) = r1;
    r9 += 8;
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9)) = (uint16_t)r2;
    r9 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000038u;
    if (fZ) goto L0829aa96;
L0829aa8a:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829ab6a;
L0829aa8e:
    r2 = r5 - 0x0000000Bu;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829ab6a;
L0829aa96:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    r11 = 0x00000080u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + (r0 << 1)));
    *(volatile uint32_t *)((_frame + 676)) = (uint32_t)r11;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000004u;
    r1 = r9;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r0 = r0 & 0xFFu;
    *(volatile uint8_t *)((_frame + 675)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    *(volatile uint32_t *)((_frame + 676)) = (uint32_t)r11;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + (r0 << 1)));
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000004u;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B8u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r0 = r0 & 0xFFu;
    *(volatile uint8_t *)((_frame + 675)) = (uint8_t)r0;
L0829aace:
    r3 = *(volatile uint8_t *)((_frame + 675));
    r3 = 0x14245EE4u;
    r10 = 0x1420891Du;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r9 = r3;
    if (r2 == 0) goto L0829aaf2;
L0829aade:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829aaf2;
L0829aae4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r4 >> (0x00000002u & 0xFFu);
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10)) = (uint8_t)r3;
    }
L0829aaf2:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r4;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    r11 = r1 ? (r4 / r1) : 0;
    r11 = r11 + 0x00000001u;
    r11 = r11 & 0xFFu;
    if (r3 == 0) goto L0829ab28;
L0829ab0a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1));
    if (r3 != 0) goto L0829ab28;
L0829ab10:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829ab28;
L0829ab14:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829ab28;
L0829ab18:
    { int64_t _d = (int64_t)(r4) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000010u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r4 = r4 - 0x00000011u;
    }
    if ((fC && !fZ)) {
        r4 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r4 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r4 / (int32_t)r1);
    }
    if ((fC && !fZ)) {
        r4 = r4 + 0x00000002u;
    }
    if ((fC && !fZ)) {
        r11 = r4 & 0xFFu;
    }
L0829ab28:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r0 == 0) goto L0829ab30;
L0829ab2c:
    r0 = ext_08309150(r0, r1, r2, r3);
L0829ab30:
    r3 = *(volatile uint32_t *)((_frame + 1024));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r0 == 0) goto L0829ab3a;
L0829ab36:
    r0 = ext_08309150(r0, r1, r2, r3);
L0829ab3a:
    r3 = r11 << (0x00000001u & 0xFFu);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    r8 = r3;
    r0 = ext_08309bb0(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r0 = r8;
    r0 = ext_08309bb0(r0, r1, r2, r3);
    if (r4 == 0) goto L0829ab58;
L0829ab54:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829abd6;
L0829ab58:
    r1 = 0x060C2F4Eu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L0829ab62:
    r0 = r11;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829ab6a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    r8 = 0x00000080u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + (r0 << 1)));
    *(volatile uint32_t *)((_frame + 676)) = (uint32_t)r8;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000004u;
    r1 = r9;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    r0 = r0 & 0xFFu;
    *(volatile uint8_t *)((_frame + 675)) = (uint8_t)r0;
    r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000004u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r11 + (r3 << 1)));
    *(volatile uint32_t *)((_frame + 676)) = (uint32_t)r8;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x000000B8u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 & 0xFFu;
    *(volatile uint8_t *)((_frame + 675)) = (uint8_t)r0;
    if (!fZ) goto L0829aace;
L0829aba6:
    { int64_t _d = (int64_t)(r4) - (0x00000033u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000033u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x04026C30u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + (r4 << 1)));
    }
    if ((fC && !fZ)) {
        r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 102));
    }
    r1 = 0x1A90u;
    { int64_t _d = (int64_t)(r4) - (0x00000033u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000033u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint32_t)r2;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r2 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000138u;
    }
    if ((!fC || fZ)) {
        r2 = r2 + sh_lsl(r4, 1u);
    }
    r1 = 0x1A94u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = *(volatile uint16_t *)((_frame + 958));
    }
    if ((!fC || fZ)) {
        r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + -128));
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint32_t)r2;
    goto L0829aace;
L0829abd6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 = r11 + 0xFFFFFFFFu;
    r2 = (uint32_t)((int32_t)(r7 << 24) >> 24);
    r12 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000038u;
L0829abe2:
    r1 = sh_lsl(r2, 0x00000018u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0829abee;
L0829abe6:
    r3 = *(volatile uint32_t *)((_frame + 1024));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    goto L0829ab62;
L0829abee:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r12 + (r3 << 1)));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + (r2 << 1))) = (uint16_t)r1;
    r1 = (uint32_t)(uintptr_t)(_frame + 672) + 0x00000138u;
    r1 = r1 + sh_lsl(r3, 1u);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + -128));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + (r2 << 1))) = (uint16_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    if (r1 == 0) goto L0829ac2c;
L0829ac0a:
    lr_ = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
    { int64_t _d = (int64_t)(lr_) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((lr_) ^ (0x00000000u)) & ((lr_) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829ac2c;
L0829ac18:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829ac2c;
L0829ac1c:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0829ac2c;
L0829ac20:
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829ac30;
L0829ac24:
    { int64_t _d = (int64_t)(r3) - (0x00000011u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000011u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
L0829ac26:
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0829abe2;
L0829ac2c:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10));
L0829ac30:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0829ac26;
    return r0;
}
