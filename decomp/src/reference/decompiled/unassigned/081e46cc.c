/* opcode_dispatch__081e46cc — flash 0x081E46CC, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Dispatches on arg2 (opcode): cases 4, 5, 6, 9, 10, 0xD, 0xE call small handlers; cases 9/10 fetch a struct field (+0x38 / +0x14) through func_0x08309840 into *out_value. Returns 1 immediately when arg1 is non-zero, else a status code (0, or 0x15 in case 0xE).
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. The body calls unproven callees (func_0x...) and reads absolute globals, so the semantic harness faults on the original itself (INCONCLUSIVE by design, never a pass); its shared-case goto (code_r0x081e4722) is Ghidra's shape for a real shared tail and stays until the callees are identified.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x081E46CC (opcode_dispatch__081e46cc) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 opcode_dispatch__081e46cc(int arg1,undefined4 opcode,undefined4 *out_value)

{
  int i32_1;
  undefined4 *extraout_r2;
  undefined4 u32_2;
  undefined4 stack_u32_14;
  undefined4 *stack_uptr_10;
  
  i32_1 = g_i32_081e4744;
  if (arg1 != 0) {
    return 1;
  }
  stack_u32_14 = opcode;
  stack_uptr_10 = out_value;
  switch(opcode) {
  case 4:
    func_0x081e4590();
    break;
  case 5:
    func_0x081e45a4();
    break;
  case 6:
    i32_1 = func_0x081e45d8();
    if (i32_1 == 0) {
      *extraout_r2 = 0;
      return 0;
    }
    *extraout_r2 = 1;
    break;
  case 9:
    func_0x08309840(&stack_u32_14);
    u32_2 = *(undefined4 *)(i32_1 + 0x38);
    goto code_r0x081e4722;
  case 10:
    func_0x08309840(&stack_u32_14);
    u32_2 = *(undefined4 *)(i32_1 + 0x14);
code_r0x081e4722:
    *out_value = u32_2;
    func_0x08309270(stack_u32_14);
    break;
  case 0xd:
    func_0x081e45e8(0);
    break;
  case 0xe:
    if (*g_iptr_081e4748 != 0) {
      return 0x15;
    }
    return 0;
  }
  return 0;
}

