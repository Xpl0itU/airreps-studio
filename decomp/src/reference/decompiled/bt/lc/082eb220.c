/* field_read__082eb220 — flash 0x082EB220, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Dereferences the int pointer at arg1 and returns a derived u32 value.
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. Ghidra models a stack-passed argument through the invented local in_stack_00000004, which no source-shaped rewrite can express faithfully — the byte-verified set does not include this function, so there is no asm reference to check a guess against either. No equivalence proof route exists.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x082EB220 (field_read__082eb220) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 field_read__082eb220(int *arg1)

{
  undefined4 u32_1;
  int i32_2;
  int *in_stack_00000004;
  
  i32_2 = *in_stack_00000004;
  if ((i32_2 < 1) || (*(int *)(*arg1 + 8) < i32_2)) {
    u32_1 = 0xffffffff;
  }
  else {
    arg1[7] = i32_2;
    u32_1 = 0;
  }
  return u32_1;
}

