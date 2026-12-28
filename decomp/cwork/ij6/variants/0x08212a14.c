/*
 * app_fn_08212A14 -- S865 stock function at 0x08212a14.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. When the record is
 * null or its byte at +6 is not 1, the handle is the word
 * at 0x1423300C and the tag is that address; otherwise the
 * handle comes from ext_082114b8 with tag 1. The handle is
 * resolved through ext_08210b1c; a null result returns the
 * constant 0x08339484, otherwise the word at handle + 4 is
 * returned after a ext_0820e4b2 call. Parameter roles
 * beyond the record are not establishable, so a1..a3 stay
 * neutral (3 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082114b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08212a14(uint32_t rec, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t handle;
    uint32_t tag;
    if (rec == 0 || *(volatile uint8_t *)((uint8_t *)(uintptr_t)rec + 6) != 1) {
        handle = *(volatile uint32_t *)(0x1423300Cu);
        tag = 0x1423300Cu;
    } else {
        handle = ext_082114b8(rec, a1, a2, 1);
        tag = 1;
    }
    uint32_t resolved = ext_08210b1c(handle, a1, a2, tag);
    if (resolved == 0)
        return 0x08339484u;
    uint32_t word = *(volatile uint32_t *)((uint8_t *)(uintptr_t)handle + 4);
    ext_0820e4b2(0x08310E70u, a1, resolved, tag);
    return word;
}
