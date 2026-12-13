/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * apple_mode_gate — 0x08263B0C (S865 CM4 image), span 88: 70 bytes
 * of code + 2 bytes pad + 16 bytes literal pool. ULTRA stock form
 * (the gate unlock replaces this getter's behaviour).
 *
 * Stock Apple-mode gate getter for NVKEY 0xFC04. A RAM cache byte
 * at 0x142082F0 starts at 0xFF (unread). On the first call the
 * function reads NVKEY 0xFC04 via the NVKEY reader at 0x081E63E0
 * (destination = the cache byte, length 1 passed by pointer) and
 * logs through 0x08309260. In this build every path returns 0 and
 * leaves the cache byte 0 — the cached fast path (cache != 0xFF)
 * also stores 0 and returns 0 — so the gate never passes: its only
 * caller, popup_is_enabled at 0x0825CDB4, bails out immediately.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes (the verified asm form and its
 * behavioural header live at decomp/src/ultra/865/stock/
 * func_08263b0c.S). Status: STAGED-UNVERIFIED until the cprobe
 * ladder runs on it.
 */
#include <stdint.h>
#include <stddef.h>

extern int ext_081e63e0(uint32_t key, void *buf, uint32_t *len);
extern int ext_08309260(const char *tag, uint32_t id, int level, ...);

#define GATE_CACHE ((uint8_t *)0x142082F0u)

int apple_mode_gate(void)
{
    if (*GATE_CACHE != 0xFF) {
        *GATE_CACHE = 0;
        return 0;
    }
    {
        uint32_t len = 1;
        int rc = ext_081e63e0(0xFC04, GATE_CACHE, &len);
        if (rc != 0) {
            *GATE_CACHE = 0;
            (void)ext_08309260((const char *)0x08338C18u, 0x060C0307u, 0);
            return 0;
        }
        (void)ext_08309260((const char *)0x08338C18u, 0x060C02D2u, 1);
        *GATE_CACHE = (uint8_t)rc;
        return 0;
    }
}
