/*
 * boot_080031fc — boot region, flash 0x080031fc, 52 bytes
 * (the entry routine is the first 18 bytes; a second routine
 * shares the census extent from 0x08003214 — this candidate
 * covers the entry routine only and the extent question is
 * recorded in RESULTS-HN).
 * HAND-WRITTEN candidate (Task HN): invoke the callback at
 * +4 of the firmware context struct (0x040093B0) with the
 * context address and the object's +8 word, then clear the
 * object's +8 word. Tranche 1 left this INCONCLUSIVE (seeded
 * inputs cannot produce a callable target); Task HN adds a
 * directed case that plants a stubbed target at +4.
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-byte or C-semantic for it.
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
