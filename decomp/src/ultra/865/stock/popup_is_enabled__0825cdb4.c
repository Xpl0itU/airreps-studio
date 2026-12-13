/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 32 case(s) (not gated, see model note)
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * popup_is_enabled — 0x0825CDB4 (S865 CM4 image), span 116 incl.
 * literal pool. ULTRA stock form (the popup patches replace parts
 * of this behaviour).
 *
 * Returns whether the connection popup is enabled. First consults
 * apple_mode_gate (0x08263B0C): a 0 from the gate returns 0 at once
 * (always the case in the stock build, so the rest is dead there
 * but live code in the image). Otherwise it reads the cached mode
 * byte at 0x14207D1D; 0xFF means unread, in which case NVKEY
 * 0xFB03 is read into the cache via 0x081E63E0 (length 1) with a
 * log through 0x08309260 — on read failure the cache is set to 1,
 * the failure is logged and 0 is returned. The cached value then
 * decides: 0 -> enabled (return 1); 2 -> defer to the helper at
 * 0x08259D58 (return its result != 0); anything else -> 0.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern int ext_08263b0c(void);                                 /* apple_mode_gate */
extern int ext_081e63e0(uint32_t key, void *buf, uint32_t *len);
extern int ext_08309260(const char *tag, uint32_t id, int level, ...);
extern int ext_08259d58(void);

#define POPUP_CACHE ((uint8_t *)0x14207D1Du)

int popup_is_enabled(void)
{
    uint8_t v;

    if (ext_08263b0c() == 0)
        return 0;
    if (*POPUP_CACHE == 0xFF) {
        uint32_t len = 1;
        int rc = ext_081e63e0(0xFB03, POPUP_CACHE, &len);
        if (rc != 0) {
            *POPUP_CACHE = 1;
            (void)ext_08309260((const char *)0x08339008u, 0x060B8949u, 0);
            return 0;
        }
        (void)ext_08309260((const char *)0x08339008u, 0x060B890Cu, 1);
    }
    v = *POPUP_CACHE;
    if (v == 0)
        return 1;
    if (v == 2)
        return ext_08259d58() != 0;
    return 0;
}
