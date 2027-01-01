/*
 * app_fn_08236162 -- S865 stock function at 0x08236162.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The frame is retained: the pair table built at
 * frame + 956 is passed to the callee, so the render's
 * zeroing prelude stays; the dead saves are dropped. The
 * stores are transcribed in the render's order (the +972
 * pair and +984 pair are written before the +980 word).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d96b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082360ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08236162(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    if (a0 == 0) {
        /* Stock calls ext_082360ec with BL and returns
         * (0x0823616e, then the epilogue at 0x08236172).
         * The result is bound and the frame word reloaded
         * after the call so the frame stays live across
         * it and the compiler cannot sibling-call the
         * site (OZ P1-L3, ASM-AUDIT-P1K2 §3; P1-H form). */
        uint32_t res = ext_082360ec(1u, 0u, 1u, a3);
        (void)*(volatile uint32_t *)(_frame + 984);
        return res;
    }
    ext_082360ec(1u, 0u, 0u, a3);
    *(volatile uint32_t *)(_frame + 956) = 3u;
    *(volatile uint32_t *)(_frame + 960) = 1u;
    *(volatile uint32_t *)(_frame + 964) = 0xEu;
    *(volatile uint32_t *)(_frame + 968) = 0x300u;
    *(volatile uint32_t *)(_frame + 984) = 0x258u;
    *(volatile uint32_t *)(_frame + 988) = 0x3E80u;
    *(volatile uint32_t *)(_frame + 972) = 0u;
    *(volatile uint32_t *)(_frame + 976) = 0u;
    *(volatile uint32_t *)(_frame + 980) = 0u;
    uint32_t t = ext_081d96b0((uint32_t)(uintptr_t)(_frame + 956), 0x34u,
                              0xBu, 0x3E80u);
    return ext_081d9428(0x40u, 0u, t, 1u);
}
