/*
 * app_fn_082BD16C -- S865 stock function at 0x082bd16c.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's IT-block pair
 * is the conditional mark byte (0x81 when a2 != 0, else
 * 0x01); the ~0x7E argument is passed to the tail call
 * untruncated, as the render passes it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082bd16c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t m = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 5) & 0xD0u;
    if (m != 0x10u || a3 != 0)
        return ext_081fd344(0u, 0x0605AF6Du, 0u, m);
    uint32_t buf = ext_082abd14(0xBu, 3u, a2, m);
    if (buf == 0)
        return ext_081fd344(0u, 0x0605AFCDu, 0u, m);
    *(volatile uint16_t *)(uintptr_t)buf = 0xCu;
    uint32_t p = buf + 12u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)buf + 12) = 3u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 1) = 0xBu;
    uint32_t mark = (a2 != 0) ? 0x81u : 0x01u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 2) = (uint8_t)a0;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 3) = (uint8_t)~0x7Eu;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 4) = (uint8_t)a3;
    ext_08309de0(buf + 0x11u, 0x14242F14u, 6u, ~0x7Eu);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 11) = (uint8_t)mark;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)p + 12) = (uint8_t)a3;
    return ext_082abc2c(buf, 0x14242F14u, 6u, ~0x7Eu);
}
