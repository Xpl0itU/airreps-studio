/*
 * app_fn_08249C34 -- S865 stock function at 0x08249c34.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The two indirect calls through the table at 0x1423AE10
 * keep the render's cast-call form, and the third argument
 * of the final call is whatever the two table stages left
 * in the register; it is tracked explicitly (r3v).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08249c34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t cur = *(volatile uint8_t *)(uintptr_t)a0;
    uint32_t ret = ext_08309260(0x08339008u, 0x060A4902u, 2u, cur);
    uint32_t nb = *(volatile uint8_t *)(uintptr_t)0x1423AE0Eu;
    if (nb == cur) return ret;
    uint32_t r3v = cur;
    if (nb <= 3u) {
        uint32_t ent = *(volatile uint32_t *)
            ((uint8_t *)(uintptr_t)0x1423AE10u + (nb << 2));
        r3v = ent;
        if (ent != 0) {
            uint32_t fp = *(volatile uint32_t *)
                ((uint8_t *)(uintptr_t)ent + 4);
            r3v = fp;
            ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))
                (uintptr_t)fp)(0u, 0x060A4902u, nb, fp);
        }
    }
    if (cur <= 3u) {
        uint32_t ent = *(volatile uint32_t *)
            ((uint8_t *)(uintptr_t)0x1423AE10u + (cur << 2));
        r3v = ent;
        if (ent != 0) {
            uint32_t fp = *(volatile uint32_t *)
                ((uint8_t *)(uintptr_t)ent + 4);
            r3v = fp;
            ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))
                (uintptr_t)fp)(1u, 0x060A4902u, nb, fp);
        }
    }
    uint32_t v = *(volatile uint8_t *)(uintptr_t)0x1423AE0Eu;
    ext_0825380c(v, cur, nb, r3v);
    *(volatile uint8_t *)(uintptr_t)0x1423AE0Eu = (uint8_t)cur;
    return 0xF2EAu;
}
