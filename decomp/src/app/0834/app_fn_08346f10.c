/*
 * app_fn_08346F10 -- S865 stock function at 0x08346f10.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A list-node insertion: a null
 * record logs through ext_08366848 (id 0x38A); a zero +8
 * word returns 0. The +8 word is decremented and stored
 * back, looked up
 * through ext_083475ec (a miss logs id 0x392 and returns
 * 0), resolved through ext_083661f8, and the node is
 * linked in: the record takes the node's old +4 word,
 * the record's +4 and the node's old +4 back-point to the
 * record, the node's +4 points to the record, its +12 is
 * incremented, and the resolved node + 4 is stored at the
 * record's +12. When the record's +20 halfword is at most
 * 8, the counter word at 0x04024B74 indexed by it is
 * incremented. Returns the record + 0x18.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083475ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083661f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08346f10(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    if (rec == 0)
        ext_08366848(0x0832E881u, 0x0832E917u, 0x38Au, arg3);
    uint32_t w = *(volatile uint32_t *)(uintptr_t)(rec + 8);
    if (w == 0)
        return 0;
    uint32_t wm1 = w - 1;
    *(volatile uint32_t *)(uintptr_t)(rec + 8) = wm1;
    uint32_t node = ext_083475ec(rec, arg1, arg2, wm1);
    if (node == 0) {
        ext_08366848(0x0832E881u, 0x0832E917u, 0x392u, wm1);
        return 0;
    }
    uint32_t v = ext_083661f8(*(volatile uint16_t *)(uintptr_t)(node + 20),
                              arg1, arg2, wm1);
    *(volatile uint32_t *)(uintptr_t)(rec + 12) = v + 4;
    uint32_t n4 = *(volatile uint32_t *)(uintptr_t)(v + 4);
    *(volatile uint32_t *)(uintptr_t)rec = n4;
    *(volatile uint32_t *)(uintptr_t)(rec + 4) = v + 4;
    *(volatile uint32_t *)(uintptr_t)(n4 + 4) = rec;
    uint32_t n12 = *(volatile uint32_t *)(uintptr_t)(v + 12);
    *(volatile uint32_t *)(uintptr_t)(v + 4) = rec;
    *(volatile uint32_t *)(uintptr_t)(v + 12) = n12 + 1;
    uint32_t hw = *(volatile uint16_t *)(uintptr_t)(rec + 20);
    if (hw <= 8u) {
        uint32_t ctr = *(volatile uint32_t *)(uintptr_t)(0x04024B74u + (hw << 2));
        *(volatile uint32_t *)(uintptr_t)(0x04024B74u + (hw << 2)) = ctr + 1;
    }
    return rec + 0x18u;
}
