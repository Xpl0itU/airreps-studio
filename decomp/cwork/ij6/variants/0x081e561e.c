/*
 * app_fn_081E561E -- S865 stock function at 0x081e561e.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the record at _frame + 1008 is a real call buffer: its
 * fields are stored before the first call and the byte at
 * _frame + 1015 is read, OR-ed with 0x10, stored back and
 * passed to the second call. Parameter roles are not
 * establishable from the data flow, so a0..a3 stay neutral
 * (4 neutral parameters).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ddb54(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ddb8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081e561e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame;
    *(uint32_t *)(_frame + 1008) = a0;
    *(uint32_t *)(_frame + 1012) = a1;
    *(uint32_t *)(_frame + 1016) = a2;
    ext_081ddb8c(0, (uint32_t)(uintptr_t)(_frame + 1015), 1, a3);
    uint32_t flag_byte = (uint32_t)(*(volatile uint8_t *)(_frame + 1015)) | 0x10u;
    *(volatile uint8_t *)(_frame + 1015) = (uint8_t)flag_byte;
    return ext_081ddb54(0, (uint32_t)(uintptr_t)(_frame + 1015), 1, flag_byte);
}
