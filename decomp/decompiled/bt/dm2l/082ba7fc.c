/* check_with_log__082ba7fc — flash 0x082BA7FC, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Five-argument predicate returning a byte; logs through func_0x08267dd4 (message id 0x6D) on one path.
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. The body calls unproven callees and reads an absolute global, so no equivalence proof route exists for a restructured body. (Its module attribution IS proven — see MODULES.md: its literal pool references src/DM2L/LL/LL_ISO.c.)
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x082BA7FC (check_with_log__082ba7fc) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined1 check_with_log__082ba7fc(uint arg1,uint arg2,int arg3,int arg4,char arg5)

{
  int i32_1;
  undefined1 u32_2;
  int i32_3;
  
  i32_3 = 0x3fb;
  if (arg5 != -0x80) {
    i32_3 = 0xfb;
  }
  if (arg3 == 0) {
    u32_2 = 0;
  }
  else if (arg4 == 0) {
    i32_1 = arg1 - arg2 * (arg1 / arg2);
    if (i32_1 != 0) {
      func_0x08267dd4(g_u32_082ba86c,g_u32_082ba868,0x6d,i32_1,0);
    }
    u32_2 = (undefined1)((arg1 * ((arg3 + i32_3 + -1) / i32_3)) / arg2);
  }
  else {
    u32_2 = (undefined1)
            (((((arg1 * 3 + (arg2 - 1)) / arg2 & 0xffff) - 3) +
              ((arg1 * arg3 + (arg2 - 1)) / arg2 & 0xffff) + i32_3) / (i32_3 - 2U));
  }
  return u32_2;
}

