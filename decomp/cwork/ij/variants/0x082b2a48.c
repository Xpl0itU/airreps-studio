/*
 * app_fn_082b2a48 -- S865 stock function at 0x082B2A48.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * Task FV Ghidra decompiler output: the Ghidra typedef and
 * macro prelude (kept only for the entry's undefined4) and
 * the iVarN/DAT_ names are gone; the entry signature and
 * the ext_ prototypes are as the shipped source (and Task
 * IH) left them. The two pool words are loaded where the
 * shipped source's DAT_ macros read them. Proof is the
 * driver-route adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

typedef uint32_t undefined4;
uint32_t ext_082d189e(uint32_t, uint32_t);
void ext_082d18d0(int, int, int *);

undefined4 fn_082b2a48(void)
{
  int32_t base = (int32_t)*(uint32_t *)(uintptr_t)0x082B2A74;

  if (*(int *)(base + 0x7f0) == 0) {
    uint32_t v = ext_082d189e(0xff, 5);
    uint32_t w = *(uint32_t *)(uintptr_t)0x082B2A78;
    ext_082d18d0((int)v, (int)(*(uint16_t *)(uintptr_t)(w + 0x7e) * 1000u),
                 (int *)(base + 0x7f0));
  }
  return 1;
}
