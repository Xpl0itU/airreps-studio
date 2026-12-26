/*
 * app_fn_0828d720 -- S865 stock function at 0x0828d720.
 *
 * C conversion (Task GY, 2026-12-26) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GY run, 2026-12-26): the row is a 2-block thunk
 * (b.w to 0x082914a0; ldr r0,[pc]; bx lr) whose census span
 * of 15,748 B is a bogus extent containing 116 census rows;
 * the proof covers the thunk's reachable code only and no
 * other census row converts with this promotion (see
 * RESULTS-GY for the accounting rule). Adjudicated with
 * the full standing fix set (Task FW build fixes, Task FY
 * FRAME_RELATIVIZE + ENTRY_APSR=0, Task FZ joint steering).
 * Formed-input generation (tools/ft_formed.py): the input
 * structure was derived from the function's own instruction
 * stream (1 pointer-arg accesses, 0 arg fields, 3 global fields); 79 formed cases
 * completed on the original and compared identical on the
 * candidate (r0, r4-r11, SP, non-stack memory); cases where
 * the original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * 2/2 (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend) from the original bytes; see
 * adjudication-gy.json for the full proof record.
 */

#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828d720(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828d720;
L0828d720:
    goto L082914a0;
L082914a0:
    r0 = 0x0832DF45u;
    return r0;
    return r0;
}
