/*
 * app_fn_0823be6c -- S865 stock function at 0x0823be6c.
 *
 * C conversion (Task FI, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI run,
 * 2026-12-19): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * block coverage 20/20 (full).
 * This record carried the win_00000000 signature (Task FH
 * section 6, unconvicted). Task FI minimised std case 0 and
 * convicted two generator defects, both fixed in gen_band.py:
 * (1) render_ldm_stm addressed every element of an
 * ldm/ldmdb whose base register is in the load list from
 * the already-overwritten base local -- the base is now
 * snapshotted before the loads; (2) the standalone ror
 * amount form (ror.w rd, rm, #imm, decoded by capstone as
 * three operands with no folded shift) rendered as a plain
 * copy, silently dropping the rotate -- it now emits
 * sh_ror. This function is a SHA-256 core; the dropped
 * rotates poisoned every round. Sweep evidence in
 * RESULTS-FI section 2.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bda0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t app_fn_0823be6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823be6c;
L0823be6c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    *(volatile uint32_t *)((_frame + 684)) = (uint32_t)r0;
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = (uint32_t)(uintptr_t)(_frame + 664) + 0x00000120u;
    { uint64_t _s = (uint64_t)(r0) + (0x00000028u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000028u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
L0823be7c:
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823bf34;
L0823be80:
    r2 = (uint32_t)(uintptr_t)(_frame + 664) + 0x00000020u;
    r0 = r1 + 0x00000044u;
L0823be86:
    { uint64_t _s = (uint64_t)(r1) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823bf3e;
L0823be8c:
    r7 = (uint32_t)(uintptr_t)(_frame + 664) + 0x00000130u;
    _ea = (uintptr_t)r7;
    r7 = *(volatile uint32_t *)((uint8_t *)_ea + 0);
    r10 = *(volatile uint32_t *)((uint8_t *)_ea + 4);
    r12 = *(volatile uint32_t *)((uint8_t *)_ea + 8);
    lr_ = *(volatile uint32_t *)((uint8_t *)_ea + 12);
    r0 = *(volatile uint32_t *)((_frame + 952));
    r2 = *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4);
    r3 = *(volatile uint32_t *)((_frame + 960));
    r9 = *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4);
    r5 = *(volatile uint32_t *)((_frame + 688));
    r6 = *(volatile uint32_t *)((uint8_t *)((_frame + 688)) + 4);
    r8 = 0x08315838u;
    r1 = (uint32_t)(uintptr_t)(_frame + 664) + 0x00000018u;
    r11 = (uint32_t)(uintptr_t)(_frame + 664) + 0x00000058u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0823beaa:
    { int64_t _d = (int64_t)(r11) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r1)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r8 + 0x00000020u;
    if (!fZ) goto L0823bf60;
L0823beb2:
    if (r4 == 0) goto L0823beca;
L0823beb4:
    *(volatile uint32_t *)((_frame + 972)) = r10;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r12;
    *(volatile uint32_t *)((_frame + 952)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 960)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r9;
    *(volatile uint32_t *)((_frame + 688)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 688)) + 4) = r6;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)lr_;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r7;
L0823beca:
    r2 = *(volatile uint32_t *)((_frame + 972));
    r1 = *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4);
    r8 = *(volatile uint32_t *)((_frame + 952));
    r12 = *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4);
    r5 = *(volatile uint32_t *)((_frame + 960));
    r4 = *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4);
    r6 = *(volatile uint32_t *)((_frame + 688));
    r9 = *(volatile uint32_t *)((uint8_t *)((_frame + 688)) + 4);
    r7 = *(volatile uint32_t *)((_frame + 980));
    r0 = *(volatile uint32_t *)((_frame + 968));
    lr_ = 0x08315838u;
    r3 = (uint32_t)(uintptr_t)(_frame + 664) + 0x00000018u;
    r10 = 0x00000000u;
L0823bee8:
    r11 = (uint32_t)(uintptr_t)(_frame + 664) + 0x000000D8u;
    { int64_t _d = (int64_t)(r11) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r3)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = lr_ + 0x00000020u;
    if (!fZ) goto L0823c192;
L0823bef6:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823bf10;
L0823befc:
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 952)) = r8;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r12;
    *(volatile uint32_t *)((_frame + 960)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 960)) + 4) = r4;
    *(volatile uint32_t *)((_frame + 688)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 688)) + 4) = r9;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r0;
L0823bf10:
    r3 = *(volatile uint32_t *)((_frame + 684));
    r2 = *(volatile uint32_t *)((_frame + 684));
    { uint64_t _s = (uint64_t)(r3) + (0x00000008u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000008u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = (uint32_t)(uintptr_t)(_frame + 664) + 0x00000120u;
    r0 = r2 + 0x00000028u;
L0823bf1c:
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823c552;
L0823bf22:
    r0 = (uint32_t)(uintptr_t)(_frame + 664) + 0x00000018u;
    r1 = 0x00000128u;
    r0 = ext_0823bda0(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823bf34:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r4;
    r2 += 4;
    goto L0823be7c;
L0823bf3e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -3));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -4));
    r3 = sh_lsl(r3, 0x00000010u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 | sh_lsl(r4, 24u));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -1));
    r3 = (r3 | r4);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -2));
    r3 = (r3 | sh_lsl(r4, 8u));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 += 4;
    goto L0823be86;
L0823bf60:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -32));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 8));
    lr_ = lr_ + r4;
    r6 = sh_ror(r7, 0x0000000Bu);
    r6 = (r6 ^ sh_ror(r7, 6u));
    r5 = r5 + lr_;
    lr_ = (r12 ^ r10);
    r6 = (r6 ^ sh_ror(r7, 25u));
    lr_ = (lr_ & r7);
    lr_ = (lr_ ^ r12);
    r5 = r5 + r6;
    r5 = r5 + lr_;
    r4 = (r0 | r2);
    lr_ = sh_ror(r0, 0x0000000Du);
    r6 = (r0 & r2);
    lr_ = (lr_ ^ sh_ror(r0, 2u));
    r4 = (r4 & r3);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (r4 | r6);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = (lr_ ^ sh_ror(r0, 22u));
    lr_ = lr_ + r4;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -28));
    lr_ = lr_ + r5;
    r9 = r9 + r5;
    r6 = (r7 ^ r10);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    r12 = r12 + r4;
    r6 = (r6 & r9);
    r6 = (r6 ^ r10);
    r5 = r5 + r12;
    r12 = r5 + r6;
    r5 = sh_ror(r9, 0x0000000Bu);
    r5 = (r5 ^ sh_ror(r9, 6u));
    r5 = (r5 ^ sh_ror(r9, 25u));
    r5 = r5 + r12;
    r4 = (lr_ | r0);
    r12 = sh_ror(lr_, 0x0000000Du);
    r6 = (lr_ & r0);
    r12 = (r12 ^ sh_ror(lr_, 2u));
    r4 = (r4 & r2);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (r4 | r6);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r12 = (r12 ^ sh_ror(lr_, 22u));
    r12 = r12 + r4;
    r12 = r12 + r5;
    r3 = r3 + r5;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -24));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16));
    r6 = (r9 ^ r7);
    r5 = r5 + r10;
    r6 = (r6 & r3);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (r6 ^ r7);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r5;
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r4 = sh_ror(r3, 0x0000000Bu);
    r4 = (r4 ^ sh_ror(r3, 6u));
    r4 = (r4 ^ sh_ror(r3, 25u));
    r4 = r4 + r5;
    r6 = (lr_ | r12);
    r5 = sh_ror(r12, 0x0000000Du);
    r10 = (lr_ & r12);
    r5 = (r5 ^ sh_ror(r12, 2u));
    r6 = (r6 & r0);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (r6 | r10);
    r5 = (r5 ^ sh_ror(r12, 22u));
    r5 = r5 + r6;
    r5 = r5 + r4;
    r2 = r2 + r4;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -20));
    r6 = (r9 ^ r3);
    r4 = r4 + r7;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    r6 = (r6 & r2);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (r6 ^ r9);
    r7 = r7 + r4;
    { uint64_t _s = (uint64_t)(r7) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r7 = sh_ror(r2, 0x0000000Bu);
    r7 = (r7 ^ sh_ror(r2, 6u));
    r7 = (r7 ^ sh_ror(r2, 25u));
    r7 = r7 + r4;
    r6 = (r12 | r5);
    r4 = sh_ror(r5, 0x0000000Du);
    r10 = (r12 & r5);
    r4 = (r4 ^ sh_ror(r5, 2u));
    r6 = (r6 & lr_);
    r6 = (r6 | r10);
    r4 = (r4 ^ sh_ror(r5, 22u));
    r4 = r4 + r6;
    r4 = r4 + r7;
    r0 = r0 + r7;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -16));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 24));
    r10 = (r3 ^ r2);
    r6 = r6 + r7;
    r9 = r9 + r6;
    r10 = (r10 & r0);
    r6 = sh_ror(r0, 0x0000000Bu);
    r10 = (r10 ^ r3);
    r6 = (r6 ^ sh_ror(r0, 6u));
    r6 = (r6 ^ sh_ror(r0, 25u));
    r9 = r9 + r10;
    r9 = r9 + r6;
    r7 = (r5 | r4);
    r6 = sh_ror(r4, 0x0000000Du);
    r10 = (r5 & r4);
    r6 = (r6 ^ sh_ror(r4, 2u));
    r7 = (r7 & r12);
    r7 = (r7 | r10);
    r6 = (r6 ^ sh_ror(r4, 22u));
    r6 = r6 + r7;
    lr_ = lr_ + r9;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 28));
    r9 = r9 + r6;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -12));
    r10 = (r2 ^ r0);
    r6 = r6 + r7;
    r3 = r3 + r6;
    r10 = (r10 & lr_);
    r6 = sh_ror(lr_, 0x0000000Bu);
    r10 = (r10 ^ r2);
    r6 = (r6 ^ sh_ror(lr_, 6u));
    r3 = r3 + r10;
    r6 = (r6 ^ sh_ror(lr_, 25u));
    r6 = r6 + r3;
    r7 = (r4 | r9);
    r3 = sh_ror(r9, 0x0000000Du);
    r10 = (r4 & r9);
    r7 = (r7 & r5);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = (r3 ^ sh_ror(r9, 2u));
    r7 = (r7 | r10);
    r3 = (r3 ^ sh_ror(r9, 22u));
    r3 = r3 + r7;
    r3 = r3 + r6;
    r12 = r12 + r6;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 32));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -8));
    r10 = (r0 ^ lr_);
    r6 = r6 + r7;
    r2 = r2 + r6;
    r10 = (r10 & r12);
    r6 = sh_ror(r12, 0x0000000Bu);
    r10 = (r10 ^ r0);
    r6 = (r6 ^ sh_ror(r12, 6u));
    r2 = r2 + r10;
    r6 = (r6 ^ sh_ror(r12, 25u));
    r6 = r6 + r2;
    r10 = r5 + r6;
    r2 = sh_ror(r3, 0x0000000Du);
    r5 = (r9 | r3);
    r5 = (r5 & r4);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = (r9 & r3);
    r2 = (r2 ^ sh_ror(r3, 2u));
    r5 = (r5 | r7);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (r2 ^ sh_ror(r3, 22u));
    r2 = r2 + r5;
    r2 = r2 + r6;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + -4));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 36));
    r7 = (lr_ ^ r12);
    r5 = r5 + r6;
    r5 = r5 + r0;
    r7 = (r7 & r10);
    r0 = sh_ror(r10, 0x0000000Bu);
    r7 = (r7 ^ lr_);
    r0 = (r0 ^ sh_ror(r10, 6u));
    r5 = r5 + r7;
    r0 = (r0 ^ sh_ror(r10, 25u));
    r5 = r5 + r0;
    r6 = sh_ror(r2, 0x0000000Du);
    r0 = (r3 | r2);
    r7 = (r3 & r2);
    r6 = (r6 ^ sh_ror(r2, 2u));
    r0 = (r0 & r9);
    r0 = (r0 | r7);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (r6 ^ sh_ror(r2, 22u));
    r6 = r6 + r0;
    { uint64_t _s = (uint64_t)(r4) + (r5);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    { uint64_t _s = (uint64_t)(r5) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r1) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0823beaa;
L0823c192:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 32));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r9 = sh_ror(r0, 0x0000000Bu);
    r9 = (r9 ^ sh_ror(r0, 6u));
    r9 = (r9 ^ sh_ror(r0, 25u));
    r7 = r7 + r6;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    r7 = r7 + r9;
    r9 = (r1 ^ r2);
    r9 = (r9 & r0);
    r11 = sh_ror(r6, 0x00000013u);
    r9 = (r9 ^ r1);
    r11 = (r11 ^ sh_ror(r6, 17u));
    r9 = r9 + r7;
    r11 = (r11 ^ sh_lsr(r6, 10u));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 44));
    r6 = r6 + r7;
    r7 = sh_ror(r10, 0x00000012u);
    r7 = (r7 ^ sh_ror(r10, 7u));
    r7 = (r7 ^ sh_lsr(r10, 3u));
    r11 = r11 + r6;
    r6 = r11 + r7;
    r7 = r9 + r6;
    { uint64_t _s = (uint64_t)(r7) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint32_t *)((_frame + 668)) = (uint32_t)r4;
    r9 = sh_ror(r8, 0x0000000Du);
    r4 = (r8 | r12);
    *(volatile uint32_t *)((_frame + 680)) = (uint32_t)r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 72)) = (uint32_t)r6;
    r9 = (r9 ^ sh_ror(r8, 2u));
    r6 = (r8 & r12);
    r4 = (r4 & r5);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (r4 | r6);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = (r9 ^ sh_ror(r8, 22u));
    r9 = r9 + r4;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    r6 = sh_ror(r4, 0x00000013u);
    r6 = (r6 ^ sh_ror(r4, 17u));
    r6 = (r6 ^ sh_lsr(r4, 10u));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48));
    r9 = r9 + r7;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r4 = r4 + r10;
    r6 = r6 + r4;
    r4 = sh_ror(r7, 0x00000012u);
    r4 = (r4 ^ sh_ror(r7, 7u));
    r11 = (r4 ^ sh_lsr(r7, 3u));
    r4 = r6 + r11;
    r6 = *(volatile uint32_t *)((_frame + 668));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76)) = (uint32_t)r4;
    r10 = (r0 ^ r2);
    r10 = (r10 & r6);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 36));
    r6 = r6 + r1;
    r6 = r6 + r4;
    r1 = *(volatile uint32_t *)((_frame + 668));
    r10 = (r10 ^ r2);
    r10 = r10 + r6;
    r6 = *(volatile uint32_t *)((_frame + 668));
    r1 = sh_ror(r1, 0x0000000Bu);
    r1 = (r1 ^ sh_ror(r6, 6u));
    r1 = (r1 ^ sh_ror(r6, 25u));
    r6 = r1 + r10;
    r11 = r6 + r5;
    r1 = sh_ror(r9, 0x0000000Du);
    r5 = (r9 | r8);
    r10 = (r9 & r8);
    r1 = (r1 ^ sh_ror(r9, 2u));
    r5 = (r5 & r12);
    r5 = (r5 | r10);
    r1 = (r1 ^ sh_ror(r9, 22u));
    r1 = r1 + r5;
    r1 = r1 + r6;
    r6 = *(volatile uint32_t *)((_frame + 680));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    r10 = sh_ror(r6, 0x00000013u);
    r10 = (r10 ^ sh_ror(r6, 17u));
    r10 = (r10 ^ sh_lsr(r6, 10u));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 52));
    r6 = r6 + r7;
    r7 = r10 + r6;
    r6 = sh_ror(r5, 0x00000012u);
    r6 = (r6 ^ sh_ror(r5, 7u));
    r10 = (r6 ^ sh_lsr(r5, 3u));
    r6 = r7 + r10;
    r7 = *(volatile uint32_t *)((_frame + 668));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r6;
    r10 = (r0 ^ r7);
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 40));
    r10 = (r10 & r11);
    r7 = r7 + r2;
    r2 = sh_ror(r11, 0x0000000Bu);
    r7 = r7 + r6;
    r10 = (r10 ^ r0);
    r2 = (r2 ^ sh_ror(r11, 6u));
    r2 = (r2 ^ sh_ror(r11, 25u));
    r10 = r10 + r7;
    r7 = r2 + r10;
    r2 = r12 + r7;
    *(volatile uint32_t *)((_frame + 672)) = (uint32_t)r2;
    r12 = (r9 | r1);
    r2 = sh_ror(r1, 0x0000000Du);
    r10 = (r9 & r1);
    r2 = (r2 ^ sh_ror(r1, 2u));
    r12 = (r12 & r8);
    r12 = (r12 | r10);
    r2 = (r2 ^ sh_ror(r1, 22u));
    r2 = r2 + r12;
    r2 = r2 + r7;
    r7 = sh_ror(r4, 0x00000013u);
    r7 = (r7 ^ sh_ror(r4, 17u));
    r4 = (r7 ^ sh_lsr(r4, 10u));
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 56));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r5 = r5 + r7;
    r4 = r4 + r5;
    r5 = sh_ror(r12, 0x00000012u);
    r5 = (r5 ^ sh_ror(r12, 7u));
    r10 = (r5 ^ sh_lsr(r12, 3u));
    r5 = r4 + r10;
    r4 = *(volatile uint32_t *)((_frame + 668));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 84)) = (uint32_t)r5;
    r7 = (r4 ^ r11);
    r4 = *(volatile uint32_t *)((_frame + 672));
    r7 = (r7 & r4);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)((_frame + 668));
    r7 = (r7 ^ r4);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 44));
    r4 = r4 + r0;
    r4 = r4 + r5;
    r0 = *(volatile uint32_t *)((_frame + 672));
    r7 = r7 + r4;
    r4 = *(volatile uint32_t *)((_frame + 672));
    r0 = sh_ror(r0, 0x0000000Bu);
    r0 = (r0 ^ sh_ror(r4, 6u));
    r0 = (r0 ^ sh_ror(r4, 25u));
    { uint64_t _s = (uint64_t)(r0) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = r8 + r4;
    *(volatile uint32_t *)((_frame + 676)) = (uint32_t)r0;
    r7 = (r1 | r2);
    r0 = sh_ror(r2, 0x0000000Du);
    r8 = (r1 & r2);
    r0 = (r0 ^ sh_ror(r2, 2u));
    r7 = (r7 & r9);
    r7 = (r7 | r8);
    r0 = (r0 ^ sh_ror(r2, 22u));
    r0 = r0 + r7;
    r0 = r0 + r4;
    r4 = sh_ror(r6, 0x00000013u);
    r4 = (r4 ^ sh_ror(r6, 17u));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
    *(volatile uint32_t *)((_frame + 664)) = (uint32_t)r0;
    r6 = (r4 ^ sh_lsr(r6, 10u));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    r0 = *(volatile uint32_t *)((_frame + 668));
    r4 = r4 + r12;
    r7 = sh_ror(r10, 0x00000012u);
    r6 = r6 + r4;
    r7 = (r7 ^ sh_ror(r10, 7u));
    r4 = *(volatile uint32_t *)((_frame + 672));
    r7 = (r7 ^ sh_lsr(r10, 3u));
    r6 = r6 + r7;
    r7 = (r11 ^ r4);
    r4 = *(volatile uint32_t *)((_frame + 676));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 88)) = (uint32_t)r6;
    r7 = (r7 & r4);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 48));
    r4 = r4 + r6;
    r4 = r4 + r0;
    r0 = *(volatile uint32_t *)((_frame + 676));
    r7 = (r7 ^ r11);
    r7 = r7 + r4;
    r4 = sh_ror(r0, 0x0000000Bu);
    r4 = (r4 ^ sh_ror(r0, 6u));
    r4 = (r4 ^ sh_ror(r0, 25u));
    r0 = *(volatile uint32_t *)((_frame + 664));
    r12 = r4 + r7;
    r8 = (r2 | r0);
    r4 = sh_ror(r0, 0x0000000Du);
    r7 = r9 + r12;
    r4 = (r4 ^ sh_ror(r0, 2u));
    r9 = (r2 & r0);
    r8 = (r8 & r1);
    r8 = (r8 | r9);
    r4 = (r4 ^ sh_ror(r0, 22u));
    r4 = r4 + r8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    r8 = sh_ror(r5, 0x00000013u);
    r4 = r4 + r12;
    r8 = (r8 ^ sh_ror(r5, 17u));
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32));
    r5 = (r8 ^ sh_lsr(r5, 10u));
    r8 = r0 + r10;
    r8 = r8 + r5;
    r5 = sh_ror(r12, 0x00000012u);
    r5 = (r5 ^ sh_ror(r12, 7u));
    r5 = (r5 ^ sh_lsr(r12, 3u));
    r8 = r8 + r5;
    r0 = *(volatile uint32_t *)((_frame + 672));
    r5 = *(volatile uint32_t *)((uint8_t *)((_frame + 672)) + 4);
    r10 = (r0 ^ r5);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 52));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 92)) = (uint32_t)r8;
    r5 = r5 + r8;
    r10 = (r10 & r7);
    r5 = r5 + r11;
    r10 = (r10 ^ r0);
    r10 = r10 + r5;
    r5 = sh_ror(r7, 0x0000000Bu);
    r0 = *(volatile uint32_t *)((_frame + 664));
    r5 = (r5 ^ sh_ror(r7, 6u));
    r5 = (r5 ^ sh_ror(r7, 25u));
    r9 = r5 + r10;
    r10 = (r0 | r4);
    r5 = sh_ror(r4, 0x0000000Du);
    r11 = (r0 & r4);
    r10 = (r10 & r2);
    r5 = (r5 ^ sh_ror(r4, 2u));
    r10 = (r10 | r11);
    r5 = (r5 ^ sh_ror(r4, 22u));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 68));
    r5 = r5 + r10;
    r10 = sh_ror(r6, 0x00000013u);
    r5 = r5 + r9;
    r1 = r1 + r9;
    r10 = (r10 ^ sh_ror(r6, 17u));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36));
    r6 = (r10 ^ sh_lsr(r6, 10u));
    r10 = r0 + r12;
    r10 = r10 + r6;
    r0 = *(volatile uint32_t *)((_frame + 676));
    r6 = sh_ror(r9, 0x00000012u);
    r6 = (r6 ^ sh_ror(r9, 7u));
    r6 = (r6 ^ sh_lsr(r9, 3u));
    r11 = (r0 ^ r7);
    r10 = r10 + r6;
    r11 = (r11 & r1);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 56));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 96)) = (uint32_t)r10;
    r11 = (r11 ^ r0);
    r0 = *(volatile uint32_t *)((_frame + 672));
    r6 = r6 + r10;
    r12 = sh_ror(r1, 0x0000000Bu);
    r6 = r6 + r0;
    r12 = (r12 ^ sh_ror(r1, 6u));
    r0 = *(volatile uint32_t *)((_frame + 664));
    r6 = r6 + r11;
    r12 = (r12 ^ sh_ror(r1, 25u));
    r6 = r6 + r12;
    r10 = (r4 | r5);
    r12 = sh_ror(r5, 0x0000000Du);
    r10 = (r10 & r0);
    r12 = (r12 ^ sh_ror(r5, 2u));
    r11 = (r4 & r5);
    r10 = (r10 | r11);
    r12 = (r12 ^ sh_ror(r5, 22u));
    r12 = r12 + r10;
    r12 = r12 + r6;
    r2 = r2 + r6;
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 40));
    r0 = *(volatile uint32_t *)((_frame + 680));
    r6 = sh_ror(r8, 0x00000013u);
    r6 = (r6 ^ sh_ror(r8, 17u));
    r8 = (r6 ^ sh_lsr(r8, 10u));
    r6 = sh_ror(r10, 0x00000012u);
    r9 = r9 + r0;
    r6 = (r6 ^ sh_ror(r10, 7u));
    r10 = (r6 ^ sh_lsr(r10, 3u));
    r8 = r8 + r9;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)lr_ + 60));
    r0 = *(volatile uint32_t *)((_frame + 676));
    r8 = r8 + r10;
    r9 = (r7 ^ r1);
    r6 = r6 + r8;
    r9 = (r9 & r2);
    r6 = r6 + r0;
    r9 = (r9 ^ r7);
    r9 = r9 + r6;
    r6 = sh_ror(r2, 0x0000000Bu);
    r6 = (r6 ^ sh_ror(r2, 6u));
    r6 = (r6 ^ sh_ror(r2, 25u));
    r6 = r6 + r9;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 100)) = (uint32_t)r8;
    r9 = sh_ror(r12, 0x0000000Du);
    r8 = (r5 | r12);
    r10 = (r5 & r12);
    r9 = (r9 ^ sh_ror(r12, 2u));
    r8 = (r8 & r4);
    r8 = (r8 | r10);
    r0 = *(volatile uint32_t *)((_frame + 664));
    r9 = (r9 ^ sh_ror(r12, 22u));
    r9 = r9 + r8;
    r0 = r0 + r6;
    r8 = r6 + r9;
    { uint64_t _s = (uint64_t)(r3) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r10 = 0x00000001u;
    goto L0823bee8;
L0823c552:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 4;
    r2 = r2 + r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 += 4;
    goto L0823bf1c;
    return r0;
}
