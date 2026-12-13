/* process_record__08245650 — flash 0x08245650, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Processes a record struct (arg1) with three key/index arguments; reads record bytes at +6/+7, calls lookup helpers (func_0x08244f34 / func_0x08244e84), returns 0 on success and 0xFFFFFFFF on failure.
 * Naming: [confidence: pattern] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. The body calls unproven callees and reads absolute globals, so no equivalence proof route exists for a restructured body.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x08245650 (process_record__08245650) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

undefined4 process_record__08245650(int arg1,int arg2,uint arg3,uint arg4)

{
  char chr_1;
  int *iptr_2;
  undefined1 *uptr_3;
  int i32_4;
  ushort u32_5;
  uint u32_6;
  uint u32_7;
  uint u32_8;
  uint u32_9;
  
  u32_9 = (uint)*(byte *)(arg1 + 6);
  if (u32_9 == arg4) {
    u32_9 = (uint)*(byte *)(arg1 + 7);
    if (u32_9 == arg3) {
      return 0xffffffff;
    }
    if (*(char *)(arg1 + 8) == '\x01') {
      if (u32_9 < arg3) {
        chr_1 = '\x01';
code_r0x0824566e:
        arg3 = (uint)(byte)(*(byte *)(arg1 + 7) + chr_1);
      }
    }
    else if (arg3 < u32_9) {
      chr_1 = -1;
      goto code_r0x0824566e;
    }
    *(char *)(arg1 + 7) = (char)arg3;
    goto code_r0x08245672;
  }
  u32_5 = *(ushort *)(arg1 + 10);
  u32_6 = (uint)u32_5;
  chr_1 = *(char *)(arg1 + 8);
  if (*(char *)(arg1 + 9) == '\0') {
    u32_5 = u32_5 << 4;
  }
  else if (*(char *)(arg1 + 9) == chr_1) {
    if (u32_6 - 1 < 2) {
      i32_4 = (u32_6 + 1) * 0x10;
    }
    else {
      i32_4 = u32_6 * 0xb;
    }
    u32_5 = (ushort)i32_4;
    if (1 < u32_6 - 1) {
      u32_5 = (ushort)(i32_4 << 1);
    }
  }
  else {
    u32_5 = u32_5 * 0xb;
  }
  u32_6 = (uint)(u32_5 >> 4);
  if (u32_6 == 0) {
    u32_6 = 1;
  }
  if (7 < u32_6) {
    u32_6 = 8;
  }
  *(short *)(arg1 + 10) = (short)u32_6;
  u32_8 = arg4;
  if (chr_1 == '\x01') {
    if ((int)(u32_6 + u32_9) <= (int)arg4) {
      u32_8 = u32_6 + u32_9;
    }
code_r0x08245714:
    *(char *)(arg1 + 6) = (char)u32_8;
  }
  else if (chr_1 == '\x02') {
    u32_7 = arg4;
    if (u32_6 <= u32_9) {
      u32_7 = u32_9 - u32_6 & 0xff;
    }
    if (arg4 < u32_7) {
      u32_8 = u32_7;
    }
    goto code_r0x08245714;
  }
  *(char *)(arg1 + 9) = chr_1;
code_r0x08245672:
  uptr_3 = g_uptr_08245748;
  iptr_2 = g_iptr_08245744;
  i32_4 = func_0x08244f34(arg2,*(undefined1 *)(arg1 + 7),
                          *g_iptr_08245744 == 0 || *g_iptr_08245744 == 10,*g_uptr_08245748,arg4);
  if (i32_4 == 0) {
    uptr_3[arg2 * 0x18c + 0xa3] = *(undefined1 *)(arg1 + 7);
  }
  i32_4 = func_0x08244e84(arg2,*(undefined1 *)(arg1 + 6));
  if (i32_4 == 0) {
    uptr_3[arg2 * 0x18c + 0xa2] = *(undefined1 *)(arg1 + 6);
  }
  func_0x08244ae2(g_uptr_08245748,arg2,*(undefined1 *)((int)iptr_2 + 0xb),
                  *(undefined1 *)((int)iptr_2 + 0xd));
  return 0;
}

