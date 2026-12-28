/*
 * app_fn_0821BF88 -- S865 stock function at 0x0821bf88.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is dropped: its slots
 * only ever held argument spills and a two-word log
 * scratch pair that no call receives by pointer. When the
 * word behind the record's +24 pointer equals 0x02000000,
 * ext_0821bdb0 and ext_08222148 run first; the
 * ext_08309260 log call closes and its result is
 * returned. a0/a2 pass through and a3 is unused, so they
 * stay neutral (3 neutral parameters); a1 is the record.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821bdb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08222148(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0821bf88(uint32_t a0, uint32_t rec, uint32_t a2, uint32_t a3)
{
    (void)a3;
    uint32_t inner = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 24);
    uint32_t head = *(volatile uint32_t *)(uintptr_t)inner;
    if (head == 0x02000000u) {
        ext_0821bdb0(a0, 2, a2, inner);
        uint32_t v = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 24);
        ext_08222148(v, 2, a2, inner);
    }
    uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)rec + 24);
    (void)*(volatile uint32_t *)(uintptr_t)p;
    return ext_08309260(0x08339484u, 0x0607EB04u, 3, p);
}
