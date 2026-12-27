/*
 * boot_080031fc — boot-region function at 0x080031fc, promoted to C
 * (Task HN, 2026-12-27). Tier C-semantic: the call-stubbing
 * differential against the original extent passes
 * (27 seeded cases (77 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 1/1; stack bytes also identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: hand-written (Task HN).
 * Proof record: decomp/cwork/results-bootregion-hn.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>

__attribute__((section(".text.func_080031fc"), used))
uint32_t boot_080031fc(uint32_t *obj)
{
    typedef uint32_t (*cb_t)(uint32_t, uint32_t);
    cb_t cb = (cb_t)(uintptr_t)*(const uint32_t *)(0x040093B0u + 4);
    uint32_t r = cb(0x040093B0u, obj[2]);
    obj[2] = 0;
    return r;
}

/* Task HO: second routine of the extent, entered at 0x08003216
 * (counter accumulate over the struct at 0x04015000 +0x168),
 * proven as an entry of the parent extent in this tranche. */
__attribute__((section(".text.func_08003216"), used))
uint32_t boot_08003216(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08003216;
L08003216:
    r2 = 0x04015000u;
    r0 = 0x04019A70u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 360));
    r1 = r1 + r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 360)) = (uint32_t)r1;
    r0 = r0 + r3;
    return r0;
    return r0;
}

