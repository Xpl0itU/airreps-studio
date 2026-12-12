/* fn_0833d9d2 — flash 0x0833D9D2, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * One-argument void routine; identity not yet established.
 * Naming: [confidence: unresolved] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 */
/* Ghidra decompilation of flash 0x0833D9D2 (fn_0833d9d2) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void fn_0833d9d2(int arg1)

{
  *(undefined4 *)(arg1 + 0x10) = 0;
  return;
}

