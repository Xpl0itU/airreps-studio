/*
 * app_fn_08233944 -- S865 stock function at 0x08233944.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame record at frame + 992 is
 * written but never read back and no frame address
 * escapes, so no frame is retained. Only the mode-1 path
 * does work; every path returns 0 except the allocation
 * failure, which returns 0xFFFFFFFF.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822b1f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082717c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308db0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08233944(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1; (void)a2; (void)a3;
    uint32_t b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)a0 + 16);
    uint32_t s = ext_08308db0(0x0833905Cu, 0x08314E3Fu, 0x000001EAu,
                              0x00000001u);
    if (b != 1)
        return 0;
    *(volatile uint8_t *)(uintptr_t)0x14235524u = (uint8_t)b;
    uint32_t v = ext_082717c8(s, 0x08314E3Fu, 0x000001EAu, 0x00000001u);
    if (v == 0)
        return 0;
    uint32_t obj = ext_08309830(0x00000408u, 0x08314E3Fu, 0x000001EAu,
                                0x00000001u);
    if (obj == 0)
        return 0xFFFFFFFFu;
    ext_082665c0(obj, 0u, 0x00000408u, 0x00000001u);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 1028) = 0x00000040u;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 1024) = (uint16_t)0u;
    ext_0822b1f4(obj, 0u, 0x00000408u, 0x00000040u);
    *(volatile uint8_t *)(uintptr_t)0x14235524u = (uint8_t)0u;
    ext_08309e90(obj, 0u, 0x00000408u, 0x00000040u);
    return 0;
}
