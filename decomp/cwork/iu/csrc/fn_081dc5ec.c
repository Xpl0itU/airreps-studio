/*
 * app_fn_081DC5EC -- S865 stock function at 0x081dc5ec.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's one frame store
 * is a dead save (no frame pointer escapes), so the frame
 * is dropped. The two shifts are the render's sh_asr /
 * sh_lsl helpers with a register count, spelled out below
 * with their exact count semantics.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081dbae0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081dc5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

static inline __attribute__((always_inline)) uint32_t asr32(uint32_t v,
                                                            uint32_t n)
{
    n &= 0xFFu;
    if (n == 0)
        return v;
    if (n < 32)
        return (uint32_t)((int32_t)v >> n);
    return (uint32_t)((int32_t)v >> 31);
}

static inline __attribute__((always_inline)) uint32_t lsl32(uint32_t v,
                                                            uint32_t n)
{
    n &= 0xFFu;
    if (n == 0)
        return v;
    if (n < 32)
        return v << n;
    return 0;
}

uint32_t fn_081dc5ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t u = ext_081dbae0(a0, a1, a2, a3);
    uint32_t v = ext_081dc5d8(u, a1, a2, a3);
    uint32_t s = asr32(v, a0);
    uint32_t base = *(volatile uint32_t *)(uintptr_t)0x14206D88u;
    uint32_t sel = (s & 1u)
        ? *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 172)
        : *(volatile uint32_t *)((uint8_t *)(uintptr_t)base + 128);
    uint32_t nib = (sel >> 16) & 0xFu;
    ext_08309260(0x08338DBCu, 0x0600F801u, 2u, a0);
    uint32_t shifted = lsl32(1u, a0);
    return ((shifted & nib) != 0) ? 1u : 0u;
}
