/*
 * app_fn_0821C0A4 -- S865 stock function at 0x0821c0a4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the blocks at _frame + 952 and _frame + 960 are real
 * call buffers for ext_0820c974 and the closing log. It
 * sizes a node through ext_082186b8 (0 on failure, then
 * only the closing log runs), allocates it through
 * ext_0820e492 with count (a3 ? a3 : 1) + 3, stamps the
 * entry bytes into it, optionally submits it through
 * ext_0820e4aa, registers the frame descriptor through
 * ext_0820c974 and ext_0820e486, logs through
 * ext_08309260 and returns the ext_0820c974 result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820c974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821c0a4(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    uint32_t v = ext_082186b8(0xCu, 3, arg2, arg3);
    uint32_t out = 0;
    if (v != 0) {
        uint32_t cnt = arg3 ? arg3 : 1;
        uint32_t node = ext_0820e492((cnt + 3) & 0xFFFFu, 3, arg2, arg3);
        if (node == 0)
            ext_08267e20(0x0607EF7Cu + 0x4Eu, 0x0607EF7Cu, 0x49Eu, arg3);
        *(volatile uint8_t *)(uintptr_t)node = (uint8_t)arg0;
        *(volatile uint8_t *)(uintptr_t)(node + 1) = 1;
        *(volatile uint8_t *)(uintptr_t)(node + 2) = (uint8_t)arg1;
        uint32_t c1, c2;
        if (arg2 != 0) {
            ext_0820e4aa(arg2, arg2, cnt, 1);
            c1 = arg2;
            c2 = cnt;
        } else {
            c1 = 3;
            c2 = arg2;
        }
        *(volatile uint8_t *)(_frame + 972) = 0x31u;
        *(uint32_t *)(_frame + 980) = cnt + 3;
        *(uint32_t *)(_frame + 988) = node;
        out = ext_0820c974((uint32_t)(uintptr_t)(_frame + 952) + 0x14u,
                           c1, c2, 1);
        ext_0820e486(node, c1, c2, 1);
    }
    *(uint32_t *)(_frame + 960) = arg1;
    *(uint32_t *)(_frame + 964) = 0;
    *(uint32_t *)(_frame + 952) = out;
    *(uint32_t *)(_frame + 956) = arg0;
    ext_08309260(0x08339484u, 0x0607EFD6u, 5, v);
    return out;
}
