/* event_dispatch__08283a08 — flash 0x08283A08, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Dispatches on a byte of the event struct at arg1, with log-style calls (func_0x081fc2e4) on each path; returns a status int.
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. The body calls unproven callees and reads/writes many absolute globals, so no equivalence proof route exists for a restructured body.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x08283A08 (event_dispatch__08283a08) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

int event_dispatch__08283a08(int arg1)

{
  undefined1 u32_1;
  int i32_2;
  int i32_3;
  uint u32_4;
  int i32_5;
  int aiStack_1c [2];
  
  i32_5 = *(int *)(arg1 + 0x30);
  if (i32_5 == 0) {
    func_0x081fc2e4(g_u32_08283b10,g_u32_08283b0c,0);
    if (*(char *)(arg1 + 0x2e) == '\x03') {
      *(undefined1 *)(arg1 + 0x2e) = 4;
      func_0x08279f7c(arg1);
    }
    i32_3 = 0;
  }
  else {
    u32_4 = (uint)*(byte *)(arg1 + 0x2e);
    func_0x081fc2e4(g_u32_08283b10,g_u32_08283b14,2,*(undefined1 *)(i32_5 + 5),u32_4);
    i32_2 = g_i32_08283b24;
    i32_3 = g_i32_08283b2c;
    if (*(byte *)(i32_5 + 5) < 3) {
      u32_1 = *(undefined1 *)(arg1 + 0x2e);
      i32_3 = g_i32_08283b1c;
      switch(u32_1) {
      case 0:
        func_0x081fc2e4(g_u32_08283b10,g_u32_08283b18,0,u32_1,u32_4);
        i32_3 = g_i32_08283b1c;
        break;
      case 1:
        i32_3 = func_0x08279ea8(arg1);
        if (i32_3 == g_i32_08283b2c) {
          *(undefined1 *)(i32_5 + 5) = 1;
          *(undefined1 *)(arg1 + 0x2e) = 2;
        }
        else {
          func_0x08279ea2(arg1);
        }
        break;
      case 2:
        func_0x081fc2e4(g_u32_08283b10,g_u32_08283b28,0,u32_1,u32_4);
        i32_3 = g_i32_08283b2c;
        break;
      case 3:
        i32_3 = func_0x0828381c(arg1,i32_5,0);
        if (i32_3 == 0) {
          *(undefined1 *)(i32_5 + 5) = 3;
          i32_3 = g_i32_08283b2c;
        }
        else if (i32_3 == g_i32_08283b30) {
          func_0x081fc2e4(g_u32_08283b10,g_u32_08283b34,2,*(undefined1 *)(i32_5 + 5),arg1 + 0x24);
          if (*(char *)(i32_5 + 5) != '\x02') {
            *(undefined1 *)(i32_5 + 5) = 2;
            *(undefined4 *)(arg1 + 0x28) = g_u32_08283b38;
            func_0x08281bd8(arg1 + 0x24);
            i32_3 = g_i32_08283b2c;
          }
        }
        else {
          if (*(code **)(i32_5 + 0x10) != (code *)0x0) {
            aiStack_1c[0] = i32_3;
            (**(code **)(i32_5 + 0x10))(2,aiStack_1c,*(undefined4 *)(i32_5 + 0x20));
          }
          func_0x082839d4(arg1 + 0x30,i32_5);
          i32_3 = g_i32_08283b1c;
        }
        break;
      case 4:
        func_0x081fc2e4(g_u32_08283b10,g_u32_08283b20,0,u32_1,u32_4);
        i32_3 = i32_2;
      }
    }
  }
  return i32_3;
}

