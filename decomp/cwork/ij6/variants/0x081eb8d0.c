/*
 * app_fn_081EB8D0 -- S865 stock function at 0x081eb8d0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It probes through
 * ext_082832d0, looks a node up through ext_081eb238 and
 * validates it (0 / 0xFFFF / zero first byte all log
 * through ext_08309260 id 0x060201A4, run ext_082832ec
 * and return 0). The submit amount is min(a2, the node's
 * +24 word): zero logs id 0x060200DA, runs ext_082832ec
 * and returns 0; otherwise the node is submitted through
 * ext_08309de0, its +24 word is reduced by the amount
 * through ext_083056c4 when it exceeds the amount, or
 * zeroed with an ext_082665c0 reset when it does not,
 * then it logs id 0x06020140, runs ext_082832ec and
 * returns the amount.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081eb238(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081eb8d0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    ext_082832d0(arg0, arg1, arg2, arg3);
    uint32_t node = ext_081eb238(arg0, arg1, arg2, arg3);
    if (node == 0xFFFFu || node == 0 ||
        *(volatile uint8_t *)(uintptr_t)node == 0) {
        uint32_t v = ext_08309260(0x08338DD8u, 0x060201A4u, 1, arg0);
        ext_082832ec(v, 0x060201A4u, 1, arg0);
        return 0;
    }
    uint32_t w24 = *(volatile uint32_t *)(uintptr_t)(node + 24);
    uint32_t amt = (arg2 >= w24) ? w24 : arg2;
    if (amt == 0) {
        uint32_t v = ext_08309260(0x08338DD8u, 0x060200DAu, amt, w24);
        ext_082832ec(v, 0x060200DAu, amt, w24);
        return 0;
    }
    ext_08309de0(arg1, *(volatile uint32_t *)(uintptr_t)(node + 16), amt, w24);
    uint32_t w24b = *(volatile uint32_t *)(uintptr_t)(node + 24);
    if (w24b > amt) {
        uint32_t diff = w24b - amt;
        ext_083056c4(*(volatile uint32_t *)(uintptr_t)(node + 16),
                     diff, diff, w24);
        *(volatile uint32_t *)(uintptr_t)(node + 24) =
            *(volatile uint32_t *)(uintptr_t)(node + 24) - amt;
    } else {
        *(volatile uint32_t *)(uintptr_t)(node + 24) = 0;
        ext_082665c0(0x142309CCu, 0, 0x400u, w24);
    }
    uint32_t v = ext_08309260(0x08338DD8u, 0x06020140u, 1, amt);
    ext_082832ec(v, 0x06020140u, 1, amt);
    return amt;
}
