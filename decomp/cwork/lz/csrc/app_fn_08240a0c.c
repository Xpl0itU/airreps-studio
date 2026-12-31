/*
 * app_fn_08240A0C -- S865 stock function at 0x08240a0c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's one frame store
 * is a dead save (no frame pointer escapes), so the frame
 * is dropped.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08240890(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082409c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b42c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825b850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08240a0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t = ext_0825b850(a0, a1, a2, a3);
    if (t == 0) {
        t = ext_0825b42c(0u, a1, a2, a3);
        if (t == 0) {
            ext_08240890(1u, a1, a2, a3);
            uint32_t w = *(volatile uint32_t *)(uintptr_t)0x1423A414u;
            uint32_t r = ext_08309850(w, 4u, 0x96u, t);
            /* stock calls the 0x08309850 veneer with a plain
             * bl; keep the compiled form a call, not a sibcall
             * into the veneer */
            __asm__ volatile ("" : "+r"(r));
            return r;
        }
    }
    return ext_082409c8(t, a1, a2, a3);
}
