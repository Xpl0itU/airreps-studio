/*
 * app_fn_0829B4E0 -- S865 stock function at 0x0829B4E0.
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
 * stream (0 pointer-arg accesses, 0 arg fields, 2 global fields); 35 formed cases
 * completed on the original and compared identical on the
 * candidate under that compare (r0, r4-r11, SP, non-stack
 * memory, with the frame-pointer rule above where it
 * applies); cases where the original faulted or did not
 * return were discarded as malformed, never counted.
 * Block coverage 1/1 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fv/cand/sim/fn_0829b4e0__0829b4e0.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_08298fe8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082990e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829925c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08299468(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829959c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082995e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08299624(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08299854(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08299b44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08299e98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829a12c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829a3b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b198(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b2b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b4c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829b4e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829b4e0;
L0829b4e0:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_0829a12c(r0, r1, r2, r3);
    r0 = ext_0829a3b0(r0, r1, r2, r3);
    r0 = ext_0829b4c0(r0, r1, r2, r3);
    r0 = ext_08298fe8(r0, r1, r2, r3);
    r0 = ext_082990e8(r0, r1, r2, r3);
    r0 = ext_0829925c(r0, r1, r2, r3);
    r0 = ext_08299468(r0, r1, r2, r3);
    r0 = ext_0829959c(r0, r1, r2, r3);
    r0 = ext_08299624(r0, r1, r2, r3);
    r0 = ext_082995e4(r0, r1, r2, r3);
    r0 = ext_08299854(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x01ADu;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000001AEu;
    r0 = ext_08309c10(r0, r1, r2, r3);
    r3 = 0x04290000u;
    r2 = 0x00000039u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint8_t)r2;
    r0 = ext_0829b2b0(r0, r1, r2, r3);
    r0 = ext_08299b44(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = ext_08299e98(r0, r1, r2, r3);
    r3 = 0x1420891Du;
    r2 = *(volatile uint8_t *)((_frame + 1012));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_0829b198(r0, r1, r2, r3);
    return r0; /* ldr pc, [sp..] */
    return r0;
}
