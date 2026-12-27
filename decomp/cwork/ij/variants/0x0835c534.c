/*
 * app_fn_0835C534 -- S865 stock function at 0x0835C534.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The one branch is the
 * render's unsigned compare of the halfword at
 * 0x04025C04 against 0xEF; both arms' arithmetic is
 * transcribed literally. Proof is the fw-opt adjudication
 * of this source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0834baf4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e14c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e544(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e598(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0835c534(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a2; (void)a3;
    uint32_t idx = *(volatile uint8_t *)(uintptr_t)0x0402445Cu;
    uint32_t ent = 0x04025B98u + 0x1B4u * idx;
    uint32_t saved = *(volatile uint32_t *)(uintptr_t)(ent + 1412u);
    uint32_t r = ext_0834baf4(0x15u, a1, 0x1B4u, ent);
    uint32_t ctr = *(volatile uint16_t *)(uintptr_t)(0x14245CF6u + 10u);
    *(volatile uint16_t *)(uintptr_t)(0x04025B98u + 538u) = 0u;
    uint32_t ctr1 = ctr + 1u;
    *(volatile uint16_t *)(uintptr_t)(0x14245CF6u + 10u) = (uint16_t)ctr1;
    ext_0835e14c(r, a1, 0x14245CF6u, ctr1);
    volatile uint8_t *hi = (volatile uint8_t *)(uintptr_t)0xB0010000u;
    *(volatile uint32_t *)(hi + 388) = 0x0429770Cu;
    ext_0835e598(saved + 0x48u, a1, 0x14245CF6u, ctr1);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)saved + 36) = 0x0Du;
    hi[1664] = 1u;
    hi[1665] = 1u;
    hi[1672] = 1u;
    hi[1675] = 0x4Du;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(0x0429770Cu + 8u);
    *(volatile uint8_t *)(uintptr_t)(0x0429770Cu + 8u)
        = (uint8_t)((b & ~0x30u) | 0x30u);
    b = hi[1668];
    hi[1668] = (uint8_t)(b | 0x20u);
    b = hi[1668];
    hi[1668] = (uint8_t)(b | 0x40u);
    *(volatile uint32_t *)(hi + 492) = 4u;
    *(volatile uint32_t *)(hi + 496) = 0u;
    *(volatile uint32_t *)(hi + 500) = 4u;
    *(volatile uint32_t *)(hi + 504) = 0x271u;
    uint32_t w0 = *(volatile uint32_t *)(uintptr_t)(0x04025B98u + 260u);
    uint32_t h = *(volatile uint16_t *)(uintptr_t)(0x04025B98u + 264u)
        & 0xFFFFu;
    uint32_t arg0, v1;
    if (h > 0xEFu) {
        v1 = (0xAB0u - h + 4u) & 0xFFFFu;
        arg0 = 0x0FFFFFFCu & ~w0;
    } else {
        uint32_t v0 = w0 & 0x0FFFFFFCu;
        v1 = (0xF0u - h) & 0xFFFFu;
        arg0 = (0u - v0) & ~0xF0000000u;
    }
    uint32_t ret = ext_0835e544(arg0, v1, 0x14245CF6u, 0x0FFFFFFCu);
    *(volatile uint32_t *)(hi + 416) = 0xD7u;
    hi[420] = 1u;
    *(volatile uint32_t *)(uintptr_t)(0x0402445Cu + 28u) = 6u;
    *(volatile uint32_t *)(uintptr_t)(0x0402445Cu + 20u) = 0x040199C9u;
    return ret;
}
