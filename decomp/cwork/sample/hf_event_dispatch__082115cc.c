/*
 * hf_event_dispatch — 0x082115CC (S865 CM4 image), span 160 covers
 * the prologue, the range check, the pre-dispatch log and the TBH
 * jump table only; the case bodies live beyond the span. Module:
 * BT HFP.
 *
 * The event id arrives offset: the function subtracts 0x30000000
 * and then 2, giving a case index in [0, 0x1B]; out-of-range ids go
 * to the default path, which logs through 0x08309260 (tag
 * 0x08339484, id 0x06075774, level 1) and returns 0. In-range ids
 * first log through 0x08308DB0 (tag 0x08339484, strings at
 * 0x08310D8C / 0x08310D2D / 0x083109E1, line 0x3EF, level 1, with a
 * per-case value loaded from the word table at 0x08310D8C) and then
 * dispatch through the TBH table to the per-event handlers.
 *
 * This C is a SEMANTIC rendering only: the TBH table and the case
 * bodies outside the span cannot be reproduced faithfully from the
 * span alone, so byte-match is not expected; the switch below
 * covers the case bodies that are visible at the span tail and
 * returns 0 for the rest, matching the observable default. It is
 * staged so the ladder can record the honest tier.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: STAGED-UNVERIFIED until
 * the cprobe ladder runs on it.
 */
#include <stdint.h>
#include <stddef.h>

extern int      ext_08308db0(const char *tag, uint32_t id, uint32_t line, int level, ...);
extern int      ext_08309260(const char *tag, uint32_t id, int level, ...);
extern void     ext_08309510(void);
extern void     ext_08288c64(uint32_t a0);
extern void     ext_081fda96(uint32_t a0, uint32_t a1, uint32_t a2);

#define HF_CASE_VALUE_TABLE ((const uint32_t *)0x08310D8Cu)
#define HF_GLOBAL_FLAG      ((const uint32_t *)0x14233008u)

int hf_event_dispatch(uint32_t event, uint32_t arg1, uint32_t *arg2)
{
    uint32_t idx = (event - 0x30000000u) - 2u;

    if (idx > 0x1Bu) {
        (void)ext_08309260((const char *)0x08339484u, 0x06075774u, 1, event);
        return 0;
    }
    (void)ext_08308db0((const char *)0x08339484u, 0x08310D2Du, 0x3EF, 1,
                       (const void *)0x083109E1, HF_CASE_VALUE_TABLE[idx]);
    switch (idx) {
    case 0x1B:
        if (*HF_GLOBAL_FLAG != 0)
            ext_08309510();
        ext_08288c64(*arg2);
        ext_081fda96(0, arg1, 2);
        return 0;
    default:
        return 0;
    }
}
