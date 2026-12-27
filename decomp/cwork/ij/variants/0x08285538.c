/*
 * app_fn_08285538 -- S865 stock function at 0x08285538.
 *
 * Task IJ (2026-12-27) readability rewrite of the shipped
 * Task FV Ghidra decompiler output: the Ghidra typedef and
 * macro prelude and the param_N/uVarN names are gone; the
 * entry signature and the ext_082853bc prototype are as
 * the shipped source (and Task IH) left them. The first
 * byte of the record selects the arm; each arm reads a
 * short through the callee at a different offset and
 * scales it into the returned pointer offset. Proof is
 * the driver-route adjudication of this source (see
 * RESULTS-IJ / adjudication-ij.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082853bc(uint32_t);

char * fn_08285538(char *rec)
{
  int16_t n;
  uint16_t off;

  if (*rec == '\x03') {
    n = (int16_t)ext_082853bc((uint32_t)(uintptr_t)(rec + 7));
    off = (uint16_t)(n * 4 + 9);
  }
  else {
    if (*rec != '\x05') {
      return (char *)0x0;
    }
    n = (int16_t)ext_082853bc((uint32_t)(uintptr_t)(rec + 5));
    off = (uint16_t)(n + 7);
  }
  return rec + off;
}
