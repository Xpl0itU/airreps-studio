/*
 * app_fn_082867B0 -- S865 stock function at 0x082867b0.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores are
 * dead saves, so the frame is dropped. The final call's
 * second/third arguments are a0/a0 unless the zero-result
 * log call ran, in which case they are its message pair,
 * tracked here as c2/c3. The function returns a0 on every
 * path.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286768(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082867b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    if (a0 == 0)
        ext_081fc7fc(0u, 0x060E10F6u + 0x51u, 0x060E10F6u, 0xF3u);
    uint32_t v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 16);
    if (v == 0)
        ext_081fc7fc(0u, 0x060E1161u + 0x51u, 0x060E1161u, 0xF5u);
    ext_081fc310(0x0830F7BFu, 0x06039ED9u, 2u, a0);
    uint32_t u = ext_08281ef2(v + 0x2Cu, 0x08281EE9u, a0, a0);
    uint32_t c2 = a0, c3 = a0;
    if (u == 0) {
        ext_081fc7fc(u, 0x060E11CCu + 0x51u, 0x060E11CCu, 0xFCu);
        c2 = 0x060E11CCu;
        c3 = 0xFCu;
    }
    ext_08281eba(u, 0u, c2, c3);
    /* P1-L5A: stock exits by tail call to 0x8286768 with
     * r0 = a0 (the target reads r0 only). */
    return ext_08286768(a0, 0u, c2, c3);
}
