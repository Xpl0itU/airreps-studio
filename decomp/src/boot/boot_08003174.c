/*
 * boot_08003174 — boot-region function at 0x08003174, promoted to C
 * (Task BY, 2026-12-14). Tier C-semantic: the Unicorn seeded
 * differential against the original extent passes
 * (24 seeded input cases (0 skipped): registers + memory writes identical), but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Proof record: decomp/cwork/results-bootregion-by.json;
 * ledger: decomp/ledger-bootregion.json.
 */
#include <stdint.h>
typedef int32_t (*boot_cb_t)(void *, void *);
__attribute__((section(".text.func_08003174"), used))
int32_t boot_08003174(int32_t keep)
{
    uint8_t *base = (uint8_t *)0x04015000u;
    if (*(uint8_t *)(base + 0x164) == 0) {
        boot_cb_t fn = *(boot_cb_t *)(*(uint32_t *)(base + 0xe8));
        if (fn) {
            keep = fn(*(void **)(base + 0xec), base + 0xf0);
            if (keep >= 0)
                *(uint8_t *)(base + 0x164) = 1;
        }
    }
    return keep;
}
