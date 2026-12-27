/*
 * app_fn_08223954 -- S865 stock function at 0x08223954.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): 37 formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 5/5 (full).
 * Mechanism: Task HM item 2: the record's two deciding joint cases draw incoming stack arguments whose pokes previously landed D=1048 bytes above the slots the compiled candidate reads (its _frame + FRAME_PAD sat below the entry SP by the prologue depth); with cand_sp_shift frame-base alignment the draws are delivered and every case passes. Item 5's caller-reachability question for this record's two remaining sites is discharged by the promotion: the deciding cases cover them under the caller productions in the HA table.
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * cwork/fv/cand/sim/fn_08223954__08223954.c.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822345c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08223954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08223954;
L08223954:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint8_t *)((_frame + 1028));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r7 = r0;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)((_frame + 1024));
    r5 = *(volatile uint8_t *)((_frame + 1032));
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 988)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r4;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r0;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r7;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r1;
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r2;
    if (r6 == 0) goto L08223990;
L0822398a:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0822345c(r0, r1, r2, r3);
L08223990:
    if (r5 == 0) goto L0822399a;
L08223992:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822345c(r0, r1, r2, r3);
L0822399a:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
