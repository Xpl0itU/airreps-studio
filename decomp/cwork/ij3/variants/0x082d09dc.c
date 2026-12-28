/*
 * app_fn_082D09DC -- S865 stock function at 0x082d09dc.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render's frame stores
 * are dead saves, so the frame is dropped. The three
 * conditional log calls share their first two arguments;
 * whichever ran last also sets the second and third
 * arguments of the two tail calls, tracked here as l1/l2
 * exactly as the render's registers flow (they keep their
 * entry values when no log call ran).
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af5a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d40a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d09dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t l1 = a1, l2 = a2;
    if (a0 > 7u) {
        ext_08267dd4(0x0832E881u, 0x083306B4u, 0x5A3u, a3);
        l1 = 0x083306B4u;
        l2 = 0x5A3u;
    }
    if (a1 == 0) {
        ext_08267dd4(0x0832E881u, 0x083306B4u, 0x5A4u, a3);
        l1 = 0x083306B4u;
        l2 = 0x5A4u;
    }
    const uint32_t G = 0x14242F8Cu;
    uint32_t slot = G + (a0 << 3);
    uint32_t b = *(volatile uint8_t *)(uintptr_t)slot;
    if (b != 0) {
        ext_08267dd4(0x0832E881u, 0x083306B4u, 0x5A5u, b);
        l1 = 0x083306B4u;
        l2 = 0x5A5u;
    }
    *(volatile uint8_t *)(uintptr_t)slot = 1u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)slot + 4) = a1;
    ext_082d40a4(a1, l1, l2, 1u);
    ext_082af5a8(a0, a1, l2, 1u);
    return ext_081fd344(0u, 0x060CAD60u, 2u, a0);
}
