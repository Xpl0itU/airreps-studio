/*
 * Conversion proof (Task FO, 2026-12-19): C-byte — byte-identical:
 * gcc13@-Os, gcc15@-Os (probe_ek ladder, S605 image).
 * fn_08343028 — S605 CM4 image, flash 0x08343028, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 *
 * History: the EU regenerated candidate stored a constant
 * (0xFFFFFFFF) where the original stores the entry LR at [r1-8];
 * the extended differential FAILed on that write
 * (win_00000000) — and verify_ek then segfaulted before it could
 * record any verdict (NO-VERDICT since EU). Task FO convicted the
 * segfault as a runner defect: a seeded case with r1=0 makes the
 * store target the top page 0xFFFFF000, whose demand-map region
 * end wraps 2^32 and corrupts Unicorn's region list (native crash
 * in memory_region_access_valid_arm, layout-dependent). The
 * MEM_INVALID hooks in ae2_probe._run_vma and verify_band._run_cov
 * now refuse to demand-map the wrapping page (deterministic
 * fault), after which the chain runs clean and records the FAIL.
 * This corrected candidate captures the entry LR with
 * __builtin_return_address(0), which compiles to the original's
 * mov r5, lr — byte-identical at -Os on both ladder GCCs.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r4, r1
 *   mov r5, lr
 *   movs r2, #1
 *   bl ext_08342df4
 *   str.w r5, [r4, #-0x8]
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342df4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08343028(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t lr = (uint32_t)(uintptr_t)__builtin_return_address(0);
    uint32_t r0 = ext_08342df4(a0, a1, 1, a3);
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 - 0x8) = lr;
    return r0;
}
