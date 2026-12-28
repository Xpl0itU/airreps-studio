/*
 * app_fn_082404B8 -- S865 stock function at 0x082404b8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A downward table scan: from
 * index 0x27 and base 0x1423A050 it steps the base down
 * by 0x18 per entry while the halfword at base + 956 is
 * nonzero; on a zero halfword it submits the slot at
 * 0x18 * index + 0x1423A050 through ext_082665c0, stores
 * the index at slot + 20 and returns the slot; running
 * out of entries logs through ext_08267e20 and returns
 * 0. Entry arguments are overwritten before they are
 * read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082404b8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
    uint32_t base0 = 0x1423A050u;
    uint32_t base = base0;
    uint32_t i = 0x27u;
    for (;;) {
        if (i == 0) {
            ext_08267e20(0x060A0DA5u + 0x4Cu, 0x060A0DA5u, 0x3Fu, base);
            return 0;
        }
        uint32_t hw = *(volatile uint16_t *)(uintptr_t)(base + 956);
        uint32_t ni = i - 1;
        uint32_t nbase = base - 0x18u;
        if (hw != 0) {
            i = ni;
            base = nbase;
            continue;
        }
        uint32_t slot = 0x18u * i + base0;
        ext_082665c0(slot, hw, 0x14u, nbase);
        *(volatile uint16_t *)(uintptr_t)(slot + 20) =
            (uint16_t)(i & 0xFFFFu);
        return slot;
    }
}
