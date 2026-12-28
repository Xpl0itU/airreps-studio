/*
 * app_fn_082D5A9C -- S865 stock function at 0x082d5a9c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame held only dead
 * callee-save spills, so it is dropped. When the mode byte
 * at 0x0402445C + 32 is 1 and the saved pointer at
 * 0x14245CD0 + 8 is non-null, the saved entry is flushed
 * through ext_08309700, the slot is cleared, and a zero
 * flag byte also clears the word at desc + 252; the byte
 * at 0x0402445C + 34 is returned either way. Parameter
 * roles are not establishable from the data flow, so
 * a0..a3 stay neutral (4 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08309700(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082d5a9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2;
    uint32_t *desc = *(volatile uint32_t **)(0x04025B98u + 952);
    uint32_t mode_byte = *(volatile uint8_t *)(0x0402445Cu + 32);
    uint32_t sub = *(volatile uint32_t *)((uint8_t *)desc + 4);
    uint32_t flag_byte = *(volatile uint8_t *)(0x0402445Cu + 35);
    *(volatile uint32_t *)((uint8_t *)sub + 4) = 0;
    if (mode_byte == 1) {
        uint32_t saved = *(volatile uint32_t *)(0x14245CD0u + 8);
        if (saved != 0) {
            ext_08309700(saved, sub, mode_byte, a3);
            *(volatile uint32_t *)(0x14245CD0u + 8) = 0;
            if (flag_byte == 0)
                *(volatile uint32_t *)((uint8_t *)desc + 252) = flag_byte;
        }
    }
    return *(volatile uint8_t *)(0x0402445Cu + 34);
}
