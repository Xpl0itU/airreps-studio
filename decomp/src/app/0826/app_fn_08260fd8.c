/*
 * app_fn_08260fd8 -- S865 stock function at 0x08260fd8.
 *
 * C conversion (Task FI, 2026-12-19) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (verify_ej.py, full chain, fresh Task FI run,
 * 2026-12-19): standard seeded differential PASS (128 cases);
 * generic directed corpora 148+96 compared, zero failures;
 * block coverage 54/54 (full).
 * Two Task FI tooling items meet in this record. (1) It is
 * one of the six FP-arithmetic records: its candidate is
 * built hard-float under the per-record declaration
 * (gen_band.FP_HARD, verify_dn.build_cand mechanism check:
 * no __aeabi_* FP libcalls, candidate disassembly contains
 * VFP arithmetic). (2) Its abs-normalisation loop reads
 * every vcmp's flags one compare late through a delayed
 * vmrs; Task FH's single-flag vmrs model (vmrs a no-op,
 * vcmp writing the APSR image directly) made the
 * candidate negate on the wrong operand's sign. The
 * generator now keeps a separate FPSCR image
 * (fpN/fpZ/fpC/fpV) written by vcmp/vcmpe and copied to
 * the APSR image by vmrs at its own position. Census
 * sweep: the delayed-vmrs pattern occurs in this record
 * only; no promoted record contains a vcmp. Detail in
 * RESULTS-FI sections 1-2.
 * Callees are external symbols (ext_*), resolved by the link map.
 */

#include <stdint.h>
#include <stddef.h>


static inline __attribute__((always_inline)) float _f32(uint32_t b)
{   float f; __builtin_memcpy(&f, &b, 4); return f; }
static inline __attribute__((always_inline)) uint32_t _u32f(float f)
{   uint32_t b; __builtin_memcpy(&b, &f, 4); return b; }
uint32_t app_fn_08260fd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s7 = 0;
    uint32_t s8 = 0;
    uint32_t s9 = 0;
    uint32_t s10 = 0;
    uint32_t s11 = 0;
    uint32_t s12 = 0;
    uint32_t s13 = 0;
    uint32_t s14 = 0;
    uint32_t s15 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08260fd8;
L08260fd8:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    s15 = 0x00000000u;
    r2 = 0x1423EFECu;
    r3 = 0x00000015u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s8 = s15;
    s7 = s15;
    s10 = s15;
    s9 = s15;
    s14 = s15;
L08260ff8:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L08261018;
L08260ffc:
    s13 = _u32f(_f32(s14) + _f32(s9));
    s12 = 0x3F800000u;
    s13 = _u32f(_f32(s13) + _f32(s10));
    { uint32_t _a = s13, _b = s12; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if (!fN) goto L08261088;
L08261012:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08261014:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08261018:
    s11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32));
    s12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36));
    s13 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40));
    { uint32_t _a = s11, _b = 0u; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    { uint32_t _a = s12, _b = 0u; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        s11 = s11 ^ 0x80000000u;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    { uint32_t _a = s13, _b = 0u; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        s12 = s12 ^ 0x80000000u;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    { uint32_t _a = s11, _b = s7; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        s13 = s13 ^ 0x80000000u;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    { uint32_t _a = s12, _b = s8; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        s7 = s11;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    { uint32_t _a = s13, _b = s15; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        s8 = s12;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    s14 = _u32f(_f32(s14) + _f32(s11));
    s9 = _u32f(_f32(s9) + _f32(s12));
    s10 = _u32f(_f32(s10) + _f32(s13));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        s15 = s13;
    }
    { uint64_t _s = (uint64_t)(r2) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L08260ff8;
L08261088:
    { uint32_t _a = s14, _b = s9; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        s14 = s9;
    }
    { uint32_t _a = s14, _b = s10; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = 0x00000001u;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        s14 = s10;
    }
    s12 = _u32f(_f32(s14) / _f32(s13));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = 0x00000002u;
    }
    s14 = 0x3EE66666u;
    { uint32_t _a = s12, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if (fN) goto L08261012;
L082610be:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826113c;
L082610c2:
    s15 = 0x42A00000u;
    { uint32_t _a = s7, _b = s15; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
L082610ca:
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if (fN) goto L08261012;
L082610d0:
    r2 = (uint32_t)(uintptr_t)(_frame + 848);
    r0 = 0x1423EFECu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2;
L082610d8:
    { int64_t _d = (int64_t)(r4) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000014u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08261158;
L082610dc:
    s15 = *(volatile uint32_t *)((_frame + 848));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s13 = s15;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
L082610ea:
    { int64_t _d = (int64_t)(r4) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000014u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08261170;
L082610ee:
    s15 = _u32f(_f32(s15) - _f32(s13));
    s14 = 0x43160000u;
    { uint32_t _a = s15, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if (fN) goto L08261012;
L08261100:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082611ea;
L08261104:
    r2 = 0x1423EFECu;
    r1 = (uint32_t)(uintptr_t)(_frame + 848) + 0x00000050u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826110a:
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r2 + 0x0000000Cu;
    if (!fZ) goto L082611ba;
L08261112:
    s14 = *(volatile uint32_t *)((_frame + 928));
    r2 = (uint32_t)(uintptr_t)(_frame + 848) + 0x00000054u;
    s15 = s14;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826111e:
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082611c6;
L08261122:
    s15 = _u32f(_f32(s15) - _f32(s14));
    s14 = 0x420C0000u;
    { uint32_t _a = s15, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r0 = 0x00000001u;
    }
L08261136:
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fZ || (fN != fV))) {
        r0 = 0x00000000u;
    }
    goto L08261014;
L0826113c:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826114a;
L08261140:
    s15 = 0x42A00000u;
    { uint32_t _a = s8, _b = s15; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    goto L082610ca;
L0826114a:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082610d0;
L0826114e:
    s14 = 0x42A00000u;
    { uint32_t _a = s15, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    goto L082610ca;
L08261158:
    if (r3 != 0) goto L08261166;
L0826115a:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 32));
L0826115c:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L082610d8;
L08261166:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 36));
    }
    if (!fZ) {
        r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 40));
    }
    goto L0826115c;
L08261170:
    s14 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    s12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 0));
    r1 += 4;
    s12 = _u32f(_f32(s14) - _f32(s12));
    { uint32_t _a = s12, _b = 0u; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if ((fZ || (fN != fV))) goto L082611b2;
L08261186:
    { uint64_t _s = (uint64_t)(r0) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826118a:
    { uint32_t _a = s14, _b = s15; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    { uint32_t _a = s14, _b = s13; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        s15 = s14;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        s13 = s14;
    }
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082611ae;
L082611aa:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082610ee;
L082611ae:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    goto L082610ea;
L082611b2:
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r2 = r2 + 0x00000001u;
    }
    if (fN) {
        r0 = 0x00000000u;
    }
    goto L0826118a;
L082611ba:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 264));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r1 += 4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0826110a;
L082611c6:
    s13 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 0));
    r2 += 4;
    { uint32_t _a = s13, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    { uint32_t _a = s13, _b = s15; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        s14 = s13;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        s15 = s13;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0826111e;
L082611ea:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08261012;
L082611f0:
    r0 = (uint32_t)(uintptr_t)(_frame + 848) + 0x00000050u;
    r1 = 0x1423EFECu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
L082611f8:
    { int64_t _d = (int64_t)(r2) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000014u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x0000000Cu;
    if (!fZ) goto L08261238;
L08261200:
    s12 = 0x43340000u;
    s11 = 0xC3340000u;
    s13 = 0x43B40000u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826120e:
    { int64_t _d = (int64_t)(r2) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000014u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08261244;
L08261212:
    s14 = *(volatile uint32_t *)((_frame + 928));
    r2 = (uint32_t)(uintptr_t)(_frame + 848) + 0x00000054u;
    s15 = s14;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0826121e:
    { int64_t _d = (int64_t)(r3) - (0x00000014u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000014u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08261276;
L08261222:
    s15 = _u32f(_f32(s15) - _f32(s14));
    s14 = 0x420C0000u;
    { uint32_t _a = s15, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        r0 = 0x00000002u;
    }
    goto L08261136;
L08261238:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 268));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r4;
    r0 += 4;
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L082611f8;
L08261244:
    s15 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    s14 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 0));
    r3 += 4;
    s14 = _u32f(_f32(s15) - _f32(s14));
    { uint32_t _a = s14, _b = s12; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if ((fZ || (fN != fV))) goto L08261266;
L0826125a:
    s15 = _u32f(_f32(s15) - _f32(s13));
L0826125e:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = s15;
L08261262:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0826120e;
L08261266:
    { uint32_t _a = s14, _b = s11; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    if (!fN) goto L08261262;
L08261270:
    s15 = _u32f(_f32(s15) + _f32(s13));
    goto L0826125e;
L08261276:
    s13 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 0));
    r2 += 4;
    { uint32_t _a = s13, _b = s14; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    { uint32_t _a = s13, _b = s15; int _nan = ((_a & 0x7F800000u) == 0x7F800000u && (_a & 0x7FFFFFu)) || ((_b & 0x7F800000u) == 0x7F800000u && (_b & 0x7FFFFFu)); uint32_t _ka = (_a & 0x80000000u) ? ~_a : (_a | 0x80000000u); uint32_t _kb = (_b & 0x80000000u) ? ~_b : (_b | 0x80000000u); int _eq = (_a == _b) || ((_a & 0x7FFFFFFFu) == 0 && (_b & 0x7FFFFFFFu) == 0); fpN = _nan ? 0 : (_ka < _kb); fpZ = _nan ? 0 : _eq; fpC = _nan ? 1 : (_ka >= _kb); fpV = _nan; }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        s14 = s13;
    }
    fN = fpN; fZ = fpZ; fC = fpC; fV = fpV; /* vmrs apsr_nzcv, fpscr (Task FI) */
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fZ && (fN == fV))) {
        s15 = s13;
    }
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0826121e;
    return r0;
}
