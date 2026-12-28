/*
 * app_fn_082A2FCC -- S865 stock function at 0x082a2fcc.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. The field pointer is the
 * record plus its first halfword; ext_082d0ab0 classifies
 * the byte at field-3. On a zero result two listeners are
 * notified with the failure id and 0 is returned; on a
 * nonzero result the byte at result+594 is set to 1, two
 * further calls run, and 0 is returned. The entry a3 is
 * overwritten before it is read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082a2fcc(uint32_t rec, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg3;
    uint32_t field = rec + *(volatile uint16_t *)(uintptr_t)rec;
    uint32_t res = ext_082d0ab0(*(volatile uint8_t *)(uintptr_t)(field - 3),
                                arg1, arg2, field);
    if (res == 0) {
        ext_081fd344(0, 0x060C52D7u, 0, field);
        ext_08309150(rec, 0x060C52D7u, 0, field);
        return 0;
    }
    *(volatile uint8_t *)(uintptr_t)(res + 594) = 1;
    ext_081fd344(0, 0x060C5290u, 0, 1);
    ext_082d0d90(res, 0x47u, rec, 1);
    return 0;
}
