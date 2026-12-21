/*
 * app_fn_08247E88 -- S865 stock function at 0x08247E88.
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
 * stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 35 formed cases
 * completed on the original and compared identical on the
 * candidate under that compare (r0, r4-r11, SP, non-stack
 * memory, with the frame-pointer rule above where it
 * applies); cases where the original faulted or did not
 * return were discarded as malformed, never counted.
 * Block coverage 1/1 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_08247e88__08247e88.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dd994(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dd9a6(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08247e88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08247e88;
L08247e88:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = ext_081dd994(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 992));
    r2 = *(volatile uint8_t *)((_frame + 993));
    r0 = *(volatile uint16_t *)((_frame + 994));
    r1 = *(volatile uint8_t *)((_frame + 998));
    *(volatile uint16_t *)((_frame + 1006)) = (uint16_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000022u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint16_t *)((_frame + 996));
    *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r2;
    *(volatile uint16_t *)((_frame + 1008)) = (uint16_t)r0;
    *(volatile uint8_t *)((_frame + 1010)) = (uint8_t)r1;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r3 = r3 - 0x00000023u;
    }
    r1 = *(volatile uint16_t *)((_frame + 1000));
    *(volatile uint16_t *)((_frame + 1012)) = (uint16_t)r1;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        r2 = r2 + 0x00000001u;
    }
    if ((!fC || fZ)) {
        r3 = r3 + 0x00000019u;
    }
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    }
    if ((fC && !fZ)) {
        *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r2;
    }
    if ((!fC || fZ)) {
        *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    }
    r0 = ext_081dd9a6(r0, r1, r2, r3);
    return r0; /* ldr pc, [sp..] */
    return r0;
}
