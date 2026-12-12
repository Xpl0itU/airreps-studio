/* pair_compute__082d55d0 — flash 0x082D55D0, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Combines two u32 arguments and returns the u32 result.
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 */
/* Ghidra decompilation of flash 0x082D55D0 (pair_compute__082d55d0) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

uint pair_compute__082d55d0(uint arg1,uint arg2)

{
  uint u32_1;
  uint u32_2;
  
  u32_1 = 0;
  for (u32_2 = (arg2 ^ arg1) & 0x1f; u32_2 != 0; u32_2 = u32_2 >> 1) {
    u32_1 = u32_1 + (u32_2 & 1) & 0xff;
  }
  return u32_1;
}

