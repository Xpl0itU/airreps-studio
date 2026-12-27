/*
 * app_fn_0834B6D0 -- S865 stock function at 0x0834B6D0.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render passes its frame
 * (holding a0, a1) to the second call and reloads the
 * first word afterwards; the local array below is the
 * same construction. The final branch is the render's IT
 * block on the unsigned compare of (a1 - reloaded) with
 * the top nibble masked out, against 2. Proof is the
 * fw-opt adjudication of this source (see RESULTS-IJ /
 * adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834ad7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e814(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834b6d0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t buf[2] = { a0, a1 };
    uint32_t v = ext_0834ad7c(a0, a1, a2, a3);
    ext_0835e814(v, (uint32_t)(uintptr_t)buf, a2, a3);
    uint32_t w = buf[0];
    uint32_t masked = (a1 - w) & ~0xF0000000u;
    if (masked > 2u)
        return (uint32_t)((((w - a1) ^ 0x08000000u) >> 27) & 1u);
    return 1u;
}
