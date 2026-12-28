/*
 * app_fn_0829EC98 -- S865 stock function at 0x0829ec98.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead
 * (the +1004 slot is a plain local), so no frame is
 * retained. It resolves the record end (record + its
 * first halfword), reads the byte at end - 3 and looks a
 * node up through ext_082d0ab0 (a miss logs id 0x060C3C82
 * through ext_081fd344 / ext_08309150 and returns 0). It
 * probes the node + 0x2B0 slot through ext_082d2fdc with
 * tags 0x47, 0x1B and 0x32 (any failure logs id
 * 0x060C3C30 the same way and returns 0), then logs id
 * 0x060C3BF9, submits the node through ext_082d0d90,
 * sets its +594 byte and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829ec98(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint32_t end = rec + *(volatile uint16_t *)(uintptr_t)rec;
    uint32_t b = *(volatile uint8_t *)(uintptr_t)(end - 3);
    uint32_t node = ext_082d0ab0(b, arg1, arg2, end);
    if (node == 0) {
        ext_081fd344(0, 0x060C3C82u, 0, end);
        ext_08309150(rec, 0x060C3C82u, 0, end);
        return 0;
    }
    uint32_t slot = node + 0x2B0u;
    if (ext_082d2fdc(0x47u, slot, arg2, end) != 0 ||
        ext_082d2fdc(0x1Bu, slot, arg2, end) != 0 ||
        ext_082d2fdc(0x32u, slot, arg2, end) != 0) {
        ext_081fd344(0, 0x060C3C30u, 0, end);
        ext_08309150(rec, 0x060C3C30u, 0, end);
        return 0;
    }
    ext_081fd344(0, 0x060C3BF9u, 0, end);
    ext_082d0d90(node, 0x46u, rec, end);
    *(volatile uint8_t *)(uintptr_t)(node + 594) = 1;
    return 0;
}
