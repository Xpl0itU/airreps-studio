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
