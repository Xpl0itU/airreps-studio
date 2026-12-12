/* read_pair__0826b9d4 — flash 0x0826B9D4, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Reads a (u32 pointer, s16 pointer) pair and returns a combined u32 result.
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 */
/* Ghidra decompilation of flash 0x0826B9D4 (read_pair__0826b9d4) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

uint read_pair__0826b9d4(uint *arg1,short *arg2)

{
  uint u32_1;
  
  u32_1 = *arg1;
  if (u32_1 != 0) {
    u32_1 = (uint)(*(short *)(u32_1 + 0xc) == *arg2);
  }
  return u32_1;
}

