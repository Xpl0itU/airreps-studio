/* scatter_copy — flash 0x081CA180, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Word copy loop (src -> dst until end); the Ghidra view of the byte-verified asm leaf of the same name. the leading argument (unused_r0 here) is unused by the real code.
 * Naming: [confidence: known] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 */
/* Ghidra decompilation of flash 0x081CA180 (scatter_copy) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void scatter_copy(undefined4 unused_r0,undefined4 *src,undefined4 *dst,undefined4 *end)

{
  for (; dst < end; dst = dst + 1) {
    *dst = *src;
    src = src + 1;
  }
  return;
}

