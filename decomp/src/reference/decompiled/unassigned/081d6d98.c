/* dump_tables_via_log__081d6d98 — flash 0x081D6D98, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * No-argument routine that walks two global tables and passes their entries to log-style callees (func_0x0830a300 / func_0x08309260).
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. The body calls unproven callees and reads absolute globals (a state struct in flash/RAM), so no equivalence proof route exists for a restructured body; the call sequence it documents is the current state of knowledge.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x081D6D98 (dump_tables_via_log__081d6d98) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void dump_tables_via_log__081d6d98(void)

{
  int i32_1;
  undefined1 *uptr_2;
  undefined2 *uptr_3;
  undefined4 *uptr_4;
  
  i32_1 = g_i32_081d6e50;
  uptr_2 = *(undefined1 **)(g_i32_081d6e50 + 4);
  uptr_3 = *(undefined2 **)(g_i32_081d6e50 + 8);
  func_0x0830a300(g_u32_081d6e58,g_u32_081d6e54,0xb,*uptr_3,uptr_3[1],uptr_3[2],uptr_3[3],uptr_3[4],
                  uptr_3[5],uptr_3[6],*uptr_2,uptr_2[1],uptr_2[2],
                  *(undefined1 *)(g_i32_081d6e50 + 0xc));
  uptr_4 = *(undefined4 **)(i32_1 + 0x10);
  func_0x08309260(g_u32_081d6e58,g_u32_081d6e5c,9,*uptr_4,uptr_4[1],uptr_4[2],
                  *(undefined1 *)(i32_1 + 0x19),*(undefined1 *)(i32_1 + 0x18),
                  *(undefined1 *)(i32_1 + 0x1a),(int)*(char *)(i32_1 + 0x1b),
                  (int)*(char *)(i32_1 + 0x1c),(int)*(char *)(i32_1 + 0x1d));
  if (*(char *)(i32_1 + 0x24) != '\a') {
    func_0x08309260(g_u32_081d6e58,g_u32_081d6e60,9,*(char *)(i32_1 + 0x24),
                    *(undefined1 *)(i32_1 + 0x25),(int)*(char *)(i32_1 + 0x26),
                    (int)*(char *)(i32_1 + 0x27),(int)*(char *)(i32_1 + 0x28),
                    (int)*(char *)(i32_1 + 0x29),(int)*(char *)(i32_1 + 0x2a),
                    (int)*(char *)(i32_1 + 0x2b),(int)*(char *)(i32_1 + 0x2c));
  }
  return;
}

