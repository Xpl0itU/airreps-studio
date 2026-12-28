/*
 * round_robin_dispatch_40__083635d8 -- S865 stock function at 0x083635D8.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. The render builds the four
 * arguments in its frame and passes that address to the
 * call; the local array below is the same construction.
 * The byte at 0x04025C28 (base 0x04025B98 + 0x1030) is read
 * once to form the call address (index * 27) and again
 * after the call for the update the render performs under
 * its IT block: 39 wraps to 0, any other value increments
 * modulo 256. Proof is the fw-opt adjudication of this
 * source (see RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t round_robin_dispatch_40__083635d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t args[4] = { a0, a1, a2, a3 };
    volatile uint8_t *cell =
        (volatile uint8_t *)(uintptr_t)(0x04025B98u + 0x1030u);
    uint32_t idx = *cell;
    uint32_t ret = ext_08342ba0(0x142460A8u + idx * 27u,
                                (uint32_t)(uintptr_t)args, 27u,
                                0x142460A8u);
    uint32_t cur = *cell;
    *cell = (uint8_t)(cur == 39u ? 0u : (cur + 1u) & 0xFFu);
    return ret;
}
