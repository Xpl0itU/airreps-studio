/*
 * app_fn_082225E8 -- S865 stock function at 0x082225e8.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The frame is retained: the entry stores
 * seed the buffer at _frame + 992 (a0 at +992, a1 at +996)
 * that ext_08309fb0 is called on, and the word it leaves
 * at +996 is forwarded to ext_0830a390. The register
 * spill slots at +1000.. are dead. The cell at 0x14234FEC
 * is lazily filled by ext_08309760; when the words at
 * 0x1420B108 and 0x14234FD8 differ, the second is synced
 * from the first via ext_08308e10, otherwise the counter
 * byte at 0x14234FF0 is incremented; either way the
 * counter byte is reported through ext_08309260, whose
 * result is returned.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08308e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309760(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082225e8(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(uint32_t *)(_frame + 992) = arg0;
    *(uint32_t *)(_frame + 996) = arg1;
    uint32_t cell = *(volatile uint32_t *)(uintptr_t)0x14234FECu;
    if (cell == 0)
        *(volatile uint32_t *)(uintptr_t)0x14234FECu =
            ext_08309760(1, arg1, arg2, 0);
    ext_08309fb0((uint32_t)(uintptr_t)(_frame + 996), arg1, arg2, cell);
    uint32_t g1 = *(volatile uint32_t *)(uintptr_t)0x1420B108u;
    uint32_t g2 = *(volatile uint32_t *)(uintptr_t)0x14234FD8u;
    ext_0830a390(*(volatile uint32_t *)(_frame + 996), arg1, arg2, cell);
    if (g2 != g1) {
        ext_08308e10(*(volatile uint32_t *)(uintptr_t)0x14234FECu,
                     0xFFFFFFFFu, arg2, cell);
        *(volatile uint32_t *)(uintptr_t)0x14234FD8u =
            *(volatile uint32_t *)(uintptr_t)0x1420B108u;
    } else {
        *(volatile uint8_t *)(uintptr_t)0x14234FF0u =
            (uint8_t)(*(volatile uint8_t *)(uintptr_t)0x14234FF0u + 1);
    }
    return ext_08309260(0x08338908u, 0x06086560u, 1,
                        *(volatile uint8_t *)(uintptr_t)0x14234FF0u);
}
