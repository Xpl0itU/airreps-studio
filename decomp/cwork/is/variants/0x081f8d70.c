/*
 * record_key_accept_check__081f8d70 -- S865 stock function at 0x081f8d70.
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
uint32_t record_key_accept_check__081f8d70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    case 0x200u: case 0x201u: case 0x20Eu: case 0x20Fu:
    case 0x220u: case 0x240u: case 0x250u:
        return a0;
    default:
        return 0;
    }
}
