/* fn_082a35e4 — flash 0x082A35E4, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Two-argument void routine; identity not yet established.
 * Naming: [confidence: unresolved] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. A source-shaped rewrite was attempted and reverted: the semantic check FAILS on the return register — the original leaves r0 = arg1+3 (a leftover write-pointer) while the void-typed rewrite leaves r0 = arg1. Whether any caller uses that r0 is unknown, so the rewrite was not adopted; the r0 behaviour is recorded here for the tranche that identifies this function.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x082A35E4 (fn_082a35e4) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void fn_082a35e4(int arg1,int arg2)

{
  int i32_1;
  
  for (i32_1 = 1; i32_1 != 0x29; i32_1 = i32_1 + 1) {
    if (*(char *)(arg2 + i32_1) != '\x7f') {
      *(char *)(arg1 + 3 + i32_1) = *(char *)(arg2 + i32_1);
    }
  }
  return;
}

