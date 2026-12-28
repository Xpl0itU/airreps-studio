/*
 * app_fn_082E64B4 -- S865 stock function at 0x082e64b4.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. After an
 * ext_0830a250 call, the flag byte at 0x14245373 decides:
 * clear sets the byte at 0x142465FD and makes the value 1,
 * set makes it 0; either way ext_083091c0 runs (with the
 * rendered third argument), the value is stamped at
 * 0x14242DCC + 250 and passed to ext_081fd344, and the
 * value is returned. a1/a2 pass through and a3's slot
 * carries the rendered value, so parameters stay neutral
 * (4 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083091c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a250(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082e64b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r = ext_0830a250(a0, a1, a2, a3);
    uint32_t flag = *(volatile uint8_t *)(0x14245373u);
    uint32_t val;
    uint32_t arg3;
    if (flag == 0) {
        *(volatile uint8_t *)(0x142465FDu) = 1;
        val = 1;
        arg3 = 0x142465FDu;
    } else {
        val = 0;
        arg3 = flag;
    }
    ext_083091c0(r, a1, a2, arg3);
    *(volatile uint8_t *)(0x14242DCCu + 250) = (uint8_t)val;
    ext_081fd344(2, 0x060D2FAFu, 1, val);
    return val;
}
