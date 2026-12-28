/*
 * app_fn_081EBBA8 -- S865 stock function at 0x081ebba8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame slots are a
 * write-only staging area (plus dead register spills), so
 * no frame is retained. Walks the record list headed at
 * 0x14230E14 and issues two ext_08309260 log calls per
 * record -- the byte at +4 under id 0x06020497, the word
 * at +44 under id 0x060204F2 -- returning the last call's
 * result, or the entry a0 when the list is empty. Entry
 * a1/a2/a3 are overwritten before they are read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081ebba8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    uint32_t result = arg0;
    uint32_t node = *(volatile uint32_t *)(uintptr_t)0x14230E14u;
    while (node != 0) {
        result = ext_08309260(0x083393DCu, 0x06020497u, 4,
                              *(volatile uint8_t *)(uintptr_t)(node + 4));
        result = ext_08309260(0x083393DCu, 0x060204F2u, 7,
                              *(volatile uint32_t *)(uintptr_t)(node + 44));
        node = *(volatile uint32_t *)(uintptr_t)node;
    }
    return result;
}
