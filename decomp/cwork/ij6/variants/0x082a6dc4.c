/*
 * app_fn_082A6DC4 -- S865 stock function at 0x082a6dc4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. It probes through
 * ext_082abdb2 (returning 1 on failure); on success it
 * sets the bytes at 0x142422A4 + 23 and 0x14241A41, runs
 * ext_081e4e00 / ext_08309150 / ext_082abc2c and returns
 * 0.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a6dc4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg1;
    uint32_t v = ext_082abdb2(0x1803u, 1, arg2, arg3);
    if (v == 0)
        return 1;
    *(volatile uint8_t *)(uintptr_t)(0x142422A4u + 23) = 1;
    *(volatile uint8_t *)(uintptr_t)0x14241A41u = 1;
    ext_081e4e00(0x0832F209u, 1, 0x14241A41u, 1);
    ext_08309150(arg0, 1, 0x14241A41u, 1);
    ext_082abc2c(v, 1, 0x14241A41u, 1);
    return 0;
}
