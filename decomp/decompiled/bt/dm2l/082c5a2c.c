/* byte_opcode_dispatch__082c5a2c — flash 0x082C5A2C, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Dispatches on the first byte of the buffer at arg1 (switch over *arg1) into per-opcode handlers; returns a status code.
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. The body calls unproven callees and reads absolute globals, so no equivalence proof route exists for a restructured body. (Its module attribution IS proven — see MODULES.md: its literal pool references src/DM2L/LM/LM_Security.c.)
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x082C5A2C (byte_opcode_dispatch__082c5a2c) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 byte_opcode_dispatch__082c5a2c(undefined1 *buf)

{
  int *iptr_1;
  undefined2 u32_2;
  int i32_3;
  uint u32_4;
  uint u32_5;
  ushort *uptr_6;
  undefined4 u32_7;
  int i32_8;
  undefined1 u32_9;
  int i32_10;
  undefined1 stack_u32_1c;
  undefined1 stack_u32_1b;
  undefined1 stack_u32_1a;
  
  iptr_1 = g_iptr_082c5bcc;
  i32_10 = *g_iptr_082c5bcc;
  i32_3 = func_0x082d2d38(*(undefined1 *)(i32_10 + 4),buf);
  if (i32_3 == 0) {
    return 1;
  }
  switch(*buf) {
  case 0:
    u32_4 = func_0x082cf654(0x11);
    u32_5 = func_0x082cf654(3);
    if (u32_5 < u32_4) {
      u32_7 = 0x11;
    }
    else {
      u32_7 = 3;
    }
    u32_2 = func_0x082cf654(u32_7);
    *(undefined2 *)(buf + 8) = u32_2;
    *buf = 1;
    return 1;
  case 1:
    uptr_6 = (ushort *)func_0x082d287c(*iptr_1 + 0x334,buf[1] | 0x10,1);
    if (uptr_6 == (ushort *)0x0) {
      return 0;
    }
    if ((int)((uint)*(byte *)(i32_10 + 0x1d2) << 0x1b) < 0) {
      i32_3 = i32_10 + 0x19c;
      if (*(char *)(g_i32_082c5bd0 + 0x10) == '\x01') {
        func_0x08298fc4(i32_3,0x10);
        func_0x082cf614(*(undefined1 *)(i32_10 + 4),0,0x11,*(undefined4 *)(buf + 0xc));
        u32_9 = buf[1];
        u32_7 = func_0x082d2e18(buf);
        func_0x082c409c(i32_3,u32_9,u32_7);
        u32_9 = 2;
        goto code_r0x082c5ad0;
      }
      func_0x08309de0(i32_3,(int)uptr_6 + *uptr_6 + 1,0x10);
      func_0x082cf614(*(undefined1 *)(i32_10 + 4),1,2,*(undefined4 *)(buf + 0xc));
      stack_u32_1c = buf[1];
      stack_u32_1b = 8;
      u32_7 = func_0x082d2e18(buf);
      func_0x082bb5fc(&stack_u32_1c,u32_7);
    }
    else {
      func_0x082cf614(*(undefined1 *)(i32_10 + 4),1,3,*(undefined4 *)(buf + 0xc));
      stack_u32_1c = buf[1];
      stack_u32_1b = 8;
      stack_u32_1a = 0x18;
      u32_7 = func_0x082d2e18(buf);
      func_0x082bb61c(&stack_u32_1c,u32_7);
    }
    u32_9 = 3;
code_r0x082c5ad0:
    *buf = u32_9;
    func_0x08309150(uptr_6);
    return 0;
  case 2:
    i32_3 = func_0x082d2854(*iptr_1 + 0x334,buf[1],8);
    if (i32_3 != 0) {
      u32_9 = *(undefined1 *)(i32_10 + 0xd2);
      i32_8 = i32_10 + 6;
code_r0x082c5b5e:
      func_0x082c3382(i32_10 + 0x19c,i32_10 + 0x1bc,i32_8,u32_9,i32_10 + 0xd4);
      goto code_r0x082c5b6c;
    }
    i32_3 = func_0x082d2868(*iptr_1 + 0x334,buf[1],8);
    break;
  case 3:
    i32_3 = func_0x082d285e(*iptr_1 + 0x334,buf[1],8);
    if (i32_3 != 0) {
      u32_9 = *(undefined1 *)(i32_10 + 0xd2);
      i32_8 = g_i32_082c5bd4;
      goto code_r0x082c5b5e;
    }
    i32_3 = func_0x082d2872(*iptr_1 + 0x334,buf[1],8);
    break;
  default:
    func_0x08267dd4(g_u32_082c5bdc,g_u32_082c5bd8,0x14f9);
    return 0;
  }
  if (i32_3 == 0) {
    return 0;
  }
code_r0x082c5b6c:
  func_0x08309150(i32_3);
  return 2;
}

