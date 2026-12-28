/*
 * app_fn_0826BBB4 -- S865 stock function at 0x0826bbb4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. Two staged checks
 * gate the outcome: a non-zero ext_08281984 result
 * returns 1, a non-zero ext_08275274 result returns 2,
 * and both passing runs the ext_081fc33c log call and
 * returns 0. a1 is forced to 0 and a2/a3 pass through,
 * so they stay neutral (3 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08275274(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0826bbb4(uint32_t rec, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    if (ext_08281984(rec, 0, a2, a3) != 0)
        return 1;
    if (ext_08275274(rec, 0, a2, a3) != 0)
        return 2;
    ext_081fc33c(0x0830F7B1u, 0x06042F03u, 1, rec);
    return 0;
}
