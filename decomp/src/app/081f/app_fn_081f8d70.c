/*
 * app_fn_081F8D70 -- S865 stock function at 0x081f8d70.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame cells at +1000/+1004 are the log
 * call's stack-passed payload, written immediately
 * before the call, so the frame and its stores
 * stay.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
/* The seven key handlers below the record (Task OZ P1-L2 fix:
 * stock exits on an accepted key by frame teardown + tail
 * branch to the key's handler entry, with (r0, r1) = (a0, a2);
 * the IJ2 render's `return a0` never reached any handler.
 * Each handler is a full function entry that takes the record
 * in r0 and the payload pointer in r1 (r2/r3 are dead at
 * entry: every handler overwrites both before any use) and
 * returns its own result, which is the dispatcher's result. */
uint32_t ext_081f8a94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8afe(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8bba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8bfa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8c54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8c94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081f8cc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081f8d70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a3;
    static volatile uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    *(volatile uint32_t *)(_frame + 1004) = a2;
    uint32_t key = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    *(volatile uint32_t *)(_frame + 1000) = key;
    ext_08309260(0x083393DCu, 0x06026258u, 3u,
                 *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 1));
    switch (key) {
    case 0x200u: return ext_081f8a94(a0, a2, 0u, 0u);
    case 0x201u: return ext_081f8afe(a0, a2, 0u, 0u);
    case 0x20Eu: return ext_081f8bba(a0, a2, 0u, 0u);
    case 0x20Fu: return ext_081f8bfa(a0, a2, 0u, 0u);
    case 0x220u: return ext_081f8c54(a0, a2, 0u, 0u);
    case 0x240u: return ext_081f8c94(a0, a2, 0u, 0u);
    case 0x250u: return ext_081f8cc4(a0, a2, 0u, 0u);
    default:
        return 0;
    }
}
