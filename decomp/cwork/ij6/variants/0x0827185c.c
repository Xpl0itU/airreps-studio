/*
 * app_fn_0827185C -- S865 stock function at 0x0827185c.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame is retained because
 * the descriptor at _frame + 992 is a real call buffer
 * and its +996 slot is reloaded for the return value. It
 * probes through ext_082832d0, logs through
 * ext_081fc2e4, and when the entry value exceeds 0x2000
 * also through ext_081fc7fc. It builds the descriptor:
 * bytes +1002..+1006 zeroed, the tag halfword at +1000,
 * and -- only when the entry value differs from 0x2000 --
 * the byte 7 at +1002 and a1 as a word at +1003; the tag
 * argument is 0x2010 when the entry value equals 0x2000,
 * else 7. It submits the descriptor through
 * ext_0826bfb0, keeps the result at +996, runs
 * ext_082832ec and returns the kept result.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0827185c(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg2;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;

    ext_082832d0(arg0, arg1, arg2, arg3);
    ext_081fc2e4(0x0830F803u, 0x0604AA6Au, 0, arg3);
    if (arg0 > 0x2000u)
        ext_081fc7fc(0, 0x060D5D0Fu + 0x49u, 0x060D5D0Fu, 0x267u);
    *(uint8_t *)(_frame + 1002) = 0;
    *(uint8_t *)(_frame + 1003) = 0;
    *(uint8_t *)(_frame + 1004) = 0;
    *(uint8_t *)(_frame + 1005) = 0;
    *(uint8_t *)(_frame + 1006) = 0;
    uint32_t tag = (arg0 == 0x2000u) ? 0x2010u : 7u;
    if (arg0 != 0x2000u) {
        *(uint8_t *)(_frame + 1002) = (uint8_t)tag;
        *(uint32_t *)(_frame + 1003) = arg1;
    }
    *(uint16_t *)(_frame + 1000) = (uint16_t)arg0;
    uint32_t v = ext_0826bfb0((uint32_t)(uintptr_t)(_frame + 992) + 8u,
                              0, 0x08272199u, tag);
    *(uint32_t *)(_frame + 996) = v;
    ext_082832ec(v, 0, 0x08272199u, tag);
    return *(uint32_t *)(_frame + 996);
}
