/*
 * app_fn_081FD3F4 -- S865 stock function at 0x081fd3f4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the record at frame + 984
 * is rebuilt in place (saved head word, link word, then
 * the two argument words). The return value is the table
 * dispatch callee's result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267b0a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fd3f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    uint32_t old = *(volatile uint32_t *)(_frame + 1008);
    *(volatile uint32_t *)(_frame + 1004) =
        (uint32_t)(uintptr_t)(_frame + 984) + 0x00000024u + 4u;
    *(volatile uint32_t *)(_frame + 992) = old;
    *(volatile uint32_t *)(_frame + 996) =
        (uint32_t)(uintptr_t)(_frame + 984) + 0x00000024u + 4u;
    *(volatile uint32_t *)(_frame + 984) = a1;
    *(volatile uint32_t *)(_frame + 988) = a2;
    uint32_t v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)0x040243C0u
                                        + (a0 << 2));
    uint32_t res = ext_08267b0a(v, 0x08329610u, 0u, 0x00000001u);
    /* volatile reload after the call: the frame must stay live
       across it or GCC sibling-calls it, and the callee reads
       its stack-passed words from this frame (OZ P1-L; same
       form as OZ P1-H). */
    (void)*(volatile uint32_t *)(_frame + 984);
    return res;
}
