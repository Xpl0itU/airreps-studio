/* fn_08313788 — flash 0x08313788, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Four-argument void routine; identity not yet established.
 * Naming: [confidence: unresolved] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. Ghidra could not recover this extent's control flow: the body works through unaff_r4/unaff_r10 (registers Ghidra could not tie to the signature) and ends in an UNRECOVERED_JUMPTABLE it explicitly warns about. Like fn_0830c4ae, the extent is most plausibly data or a mis-decoded region rather than a sound function body; there is nothing sound to restructure.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x08313788 (fn_08313788) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

void fn_08313788(uint arg1,int arg2,undefined4 arg3,uint arg4)

{
  ushort u32_1;
  short i16_2;
  ushort *uptr_3;
  int i32_4;
  ushort *unaff_r4;
  code *UNRECOVERED_JUMPTABLE;
  short unaff_r10;
  
  u32_1 = *unaff_r4;
  unaff_r4[0x20] = 0;
  unaff_r4[0x21] = 0;
  unaff_r4[0x20] = 0x2c;
  unaff_r4[0x21] = 0;
  unaff_r4[0x20] = 0x2c;
  unaff_r4[0x21] = 0;
  unaff_r4[0x20] = 0x2c;
  uptr_3 = g_uptr_083138f0;
  unaff_r4[0x21] = 0;
  arg1 = (int)arg1 >> (arg1 & 0xff);
  *(short *)(arg4 + (int)*(char *)(g_i32_083138d4 + arg1)) = (short)g_i32_083138d4;
  *(short *)((uint)u32_1 + arg2) = (short)uptr_3;
  u32_1 = *uptr_3;
  uptr_3[0x20] = 0;
  uptr_3[0x21] = 0;
  uptr_3[0x20] = 0x2c;
  uptr_3[0x21] = 0;
  arg1 = (int)arg1 >> (arg1 & 0xff);
  i16_2 = *(short *)((uint)u32_1 + (int)*(char *)(g_i32_083138fc + arg1));
  i32_4 = (int)arg1 >> (arg1 & 0xff);
  *(ushort *)(g_i32_08313910 + i32_4) =
       (short)*(char *)(g_i32_083138fc + arg1) + (short)i32_4 + (ushort)(0x53 < arg4) +
       unaff_r10;
                    /* WARNING: Could not recover jumptable at 0x083137ee. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(i32_4,arg2,(int)i16_2);
  return;
}

