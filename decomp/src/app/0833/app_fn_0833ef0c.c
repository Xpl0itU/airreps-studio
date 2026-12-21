/*
 * app_fn_0833EF0C -- S865 stock function at 0x0833EF0C.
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
 * runs under the Task FY environment -- the candidate is regenerated with the Task FI ENTRY_REGS declaration (tools/gen_band.py): the render seeds lr_ from the runner's entry-register page, whose tenth word is the entry LR (VMA_SENTINEL|1), instead of initialising it to 0; the Task DY frame-pointer relativization is available in the formed compare and the entry APSR is declared 0 on both sides. This record's convicted shape is the entry-LR escape: the function stores its entry LR into compared memory, where Task FX's candidate stored its render's zero-initialised lr_ (stored word 0x70000001 vs 0x00000000 on the diagnostic case). The regenerated source of record is cwork/fy/cand/fn_0833ef0c__0833ef0c.c (the Task FV source was cwork/fv/cand/sim/fn_0833ef0c__0833ef0c.c).
 * Formed-input generation (tools/ft_formed.py): the input
 * structure was derived from the function's own instruction
 * stream (0 pointer-arg accesses, 0 arg fields, 0 global fields); 35 formed cases
 * completed on the original and compared identical on the
 * candidate under that compare (r0, r4-r11, SP, non-stack
 * memory, with the frame-pointer rule above where it
 * applies); cases where the original faulted or did not
 * return were discarded as malformed, never counted.
 * Block coverage 6/6 (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: gen_band); source of record for the
 * proof is cwork/fy/cand/fn_0833ef0c__0833ef0c.c.
 */#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833fc50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08340040(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0833ef0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0833ef0c;
L0833ef0c:
    r3 = (r0 | r1);
    { int64_t _d = (int64_t)(r3) - (0x00010000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00010000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = lr_;
    if (!fC) goto L0833ef26;
L0833ef1a:
    if (r1 == 0) goto L0833ef26;
L0833ef1c:
    { uint64_t _p = (uint64_t)r1 * (uint64_t)r0; r2 = (uint32_t)_p; r3 = (uint32_t)(_p >> 32); }
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = 0x00000000u;
    }
L0833ef26:
    r2 = r0 * r1;
    r0 = r2;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r2;
    r0 = ext_0833fc50(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0833ef42;
L0833ef36:
    r2 = *(volatile uint32_t *)((_frame + 1004));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + -8)) = (uint32_t)r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08340040(r0, r1, r2, r3);
L0833ef42:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
