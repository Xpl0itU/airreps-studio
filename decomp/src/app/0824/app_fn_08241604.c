/*
 * app_fn_08241604 -- S865 stock function at 0x08241604.
 *
 * C conversion (Task FY, 2026-12-21) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FY run, 2026-12-21): this record was one of the 84
 * Task FX formed-input divergence stays. Task FY convicted
 * the class (RESULTS-FY) and this record was re-adjudicated
 * under the fixed machinery: the candidate is built with
 * the Task FW fixes (GCC udf-trap suppression flags, the
 * 2-mod-4 literal-pool prefix surgery where the address
 * requires it, and the VMA link build), and the compare
 * runs under the Task FY environment -- the std chain's Task DY frame-pointer relativization is applied in the formed compare (a case passes iff SP matches exactly and every differing compared register / non-stack memory word is a pointer into the stack window on both sides, translated by one constant delta), and the entry APSR is declared 0 on both sides. This record's convicted shape is the frame-delta shape: in Task FX its exit state differed from the candidate's only by stack-window pointers translated by the single delta 0x418 (the compiled candidate's frame sits deeper than the original's); FX's formed compare never applied the DY rule.
 * Formed-input generation (tools/ft_formed.py): the input
 * structure was derived from the function's own instruction
 * stream (0 pointer-arg accesses, 0 arg fields, 1 global fields); 35 formed cases
 * completed on the original and compared identical on the
 * candidate under that compare (r0, r4-r11, SP, non-stack
 * memory, with the frame-pointer rule above where it
 * applies); cases where the original faulted or did not
 * return were discarded as malformed, never counted.
 * Block coverage 4/4 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_08241604__08241604.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08225ed0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b1b8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_08241604(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08241604;
L08241604:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_08225ed0(r0, r1, r2, r3);
    r4 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_0825b1b8(r0, r1, r2, r3);
    if (r4 != 0) goto L08241644;
L08241614:
    r3 = *(volatile uint8_t *)((_frame + 1012));
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824161a:
    { int64_t _d = (int64_t)(r3) - (0x0000004Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000004Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itete: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = r3 - sh_lsl(r3, 2u);
    }
    if ((fC && !fZ)) {
        r3 = 0x00000064u - r3;
    }
    if ((!fC || fZ)) {
        r3 = r3 + 0x0000012Cu;
    }
    if ((fC && !fZ)) {
        r3 = r3 + sh_lsr(r3, 31u);
    }
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r2 + sh_asr(r3, 1u);
    }
    if ((!fC || fZ)) {
        r3 = r3 + sh_lsr(r3, 31u);
    }
    r2 = 0x1423A436u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r3 = (uint32_t)((int32_t)r3 >> (0x00000001u & 0xFFu));
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08241644:
    r3 = *(volatile uint8_t *)((_frame + 1013));
    r2 = 0x00000016u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824161a;
    return r0;
}
