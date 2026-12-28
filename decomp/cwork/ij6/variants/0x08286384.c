/*
 * app_fn_08286384 -- S865 stock function at 0x08286384.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It logs through ext_081fc2e4
 * and maps the entry value to a string address: 1 ->
 * 0x08289FF5, 2 -> 0x0828CD15, 5 -> 0x0828A225, 3 or 4
 * -> 0x082862F9, 6..0x1E -> 0x082947F5; any other value
 * logs through ext_081fc33c and returns 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08286384(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1; (void)arg2; (void)arg3;
    ext_081fc2e4(0x0830F7BFu, 0x0603A14Au, 1, arg0);
    switch (arg0) {
    case 1:
        return 0x08289FF5u;
    case 2:
        return 0x0828CD15u;
    case 5:
        return 0x0828A225u;
    case 3:
    case 4:
        return 0x082862F9u;
    default:
        break;
    }
    if (arg0 >= 6u && arg0 <= 0x1Eu)
        return 0x082947F5u;
    ext_081fc33c(0x0830F7BFu, 0x0603A10Fu, 0, arg0 - 3u);
    return 0;
}
