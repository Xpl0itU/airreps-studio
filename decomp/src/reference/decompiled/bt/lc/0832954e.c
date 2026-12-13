/* fn_0832954e — flash 0x0832954E, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Three-argument void routine; identity not yet established.
 * Naming: [confidence: unresolved] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. Ghidra could not recover this extent's control flow: the body works through unaff_r5/unaff_r8/unaff_r9 (registers Ghidra could not tie to the signature) and an UNRECOVERED_JUMPTABLE. Like fn_0830c4ae, the extent is most plausibly data or a mis-decoded region rather than a sound function body; there is nothing sound to restructure.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x0832954E (fn_0832954e) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void fn_0832954e(uint arg1,int arg2,uint arg3)

{
  undefined1 u32_1;
  undefined2 u32_2;
  uint u32_3;
  undefined4 u32_4;
  uint u32_5;
  int i32_6;
  int i32_7;
  uint unaff_r5;
  int i32_8;
  code *UNRECOVERED_JUMPTABLE;
  int unaff_r8;
  uint unaff_r9;
  
  u32_4 = g_u32_083296d0;
  arg1 = (int)arg1 >> (arg1 & 0xff);
  *(char *)(arg1 + arg2) = (char)arg2;
  arg2 = arg2 + unaff_r8;
  *(char *)(arg1 + arg2) = (char)arg2;
  *(uint *)(arg3 + arg2) = arg3;
  *(char *)(arg1 * 3) = (char)arg1 * '\x02';
  *(char *)(arg1 * 4) = (char)u32_4;
  i32_6 = arg1 * 2;
  u32_1 = (undefined1)i32_6;
  *(undefined1 *)(arg1 * 3) = u32_1;
  u32_2 = (undefined2)unaff_r5;
  *(undefined2 *)(unaff_r5 + arg1) = u32_2;
  u32_3 = g_u32_0832968c;
  arg1 = (int)arg1 >> (arg1 & 0xff);
  *(undefined2 *)(arg1 + unaff_r5) = u32_2;
  *(undefined1 *)(arg1 + i32_6) = u32_1;
  u32_5 = (int)arg1 >> (arg1 & 0xff);
  *(undefined2 *)(u32_5 + i32_6) = u32_2;
  *(undefined1 *)(u32_5 + i32_6) = u32_1;
  i32_8 = unaff_r5 + i32_6 +
          (uint)(0x53 < unaff_r5 + arg1 * 2 + (uint)(0x53 < unaff_r5) + (uint)(unaff_r9 <= u32_3)
                ) + u32_5 + (uint)((arg3 & 0x80000000) != 0);
  i32_6 = i32_6 + unaff_r8;
  *(char *)(u32_5 + i32_6) = (char)i32_6;
  *(short *)(arg3 * 4 + i32_8) = (short)u32_5;
  i32_7 = *(int *)(arg3 * 4 + i32_6);
  *(char *)(u32_5 + i32_6) = (char)i32_6;
  *(short *)(i32_8 + i32_7) = (short)i32_8;
  i32_6 = (int)u32_5 >> (u32_5 & 0xff);
  UNRECOVERED_JUMPTABLE = *(code **)(i32_6 + g_i32_08329708);
  i32_7 = g_i32_08329708 + unaff_r8;
  *(char *)(i32_6 + i32_7) = (char)i32_7;
                    /* WARNING: Could not recover jumptable at 0x083295e0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(i32_6,i32_7,arg3 << 3);
  return;
}

