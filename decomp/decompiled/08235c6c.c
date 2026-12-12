/* struct_init_fields__08235c6c — flash 0x08235C6C, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Initialises fields of the struct at arg1: zeroes +0xC, +0x10 and +0x18, stores arg2 at +4 and (arg3 & ~1) at +8. Byte-verified as an asm leaf under the same stem.
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 */
/* Ghidra decompilation of flash 0x08235C6C (struct_init_fields__08235c6c) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void struct_init_fields__08235c6c(int obj,undefined4 field04_value,uint field08_value)

{
  *(undefined4 *)(obj + 0xc) = 0;
  *(undefined4 *)(obj + 0x10) = 0;
  *(undefined4 *)(obj + 4) = field04_value;
  *(uint *)(obj + 8) = field08_value & 0xfffffffe;
  *(undefined2 *)(obj + 0x18) = 0;
  return;
}

