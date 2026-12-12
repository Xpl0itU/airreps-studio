/* init_sequence__0820bc84 — flash 0x0820BC84, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Sequenced initialisation: calls a series of setup helpers, checks a status helper's result, and programs fields of a global struct (puRam0820bd34).
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. The body calls unproven callees and reads/writes absolute globals, so no equivalence proof route exists for a restructured body.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x0820BC84 (init_sequence__0820bc84) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 init_sequence__0820bc84(undefined4 arg1)

{
  int i32_1;
  undefined1 *uptr_2;
  undefined4 u32_3;
  int i32_4;
  undefined4 u32_5;
  ushort u32_6;
  
  func_0x0820c178();
  i32_4 = func_0x081fa5c8();
  uptr_2 = g_uptr_0820bd34;
  i32_1 = g_i32_0820bd30;
  if (i32_4 == 1) {
    func_0x0820c17c();
    func_0x08309260(g_u32_0820bd28,g_u32_0820bd2c,0);
    u32_5 = 1;
  }
  else if ((*(ushort *)(g_i32_0820bd30 + 0x24) & 1) == 0) {
    func_0x0820c180(g_uptr_0820bd34,*(ushort *)(g_i32_0820bd30 + 0x24) & 1,8);
    *(undefined4 *)(uptr_2 + 4) = arg1;
    i32_4 = func_0x08209c20();
    if ((i32_4 == 0) && (i32_4 = func_0x08209388(), i32_4 == 0)) {
      func_0x082096c0();
      u32_6 = 0;
    }
    else {
      u32_6 = (*g_uptr_0820bd3c ^ 1) & 1;
    }
    func_0x082096f4(0);
    if (uptr_2[1] != '\0') {
      *uptr_2 = 1;
    }
    u32_3 = g_u32_0820bd40;
    u32_5 = g_u32_0820bd28;
    if ((u32_6 == 0) || (uptr_2[1] != '\0')) {
      *(ushort *)(i32_1 + 0x24) = *(ushort *)(i32_1 + 0x24) | 1;
      func_0x08309260(u32_5,u32_3,0);
      func_0x0820c17c();
      u32_5 = 0xb;
    }
    else {
      func_0x08309260(g_u32_0820bd28,g_u32_0820bd38,0);
      func_0x0820c17c();
      u32_5 = 0;
    }
  }
  else {
    func_0x0820c17c();
    u32_5 = 2;
  }
  return u32_5;
}

