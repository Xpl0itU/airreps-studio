/* fn_0830c4ae — flash 0x0830C4AE, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Ghidra hit bad instruction data here (halt_baddata): this extent is most plausibly data or a mis-split boundary, NOT a real function. Kept verbatim apart from the header; do not rely on the body.
 * Naming: [confidence: unresolved] — see decomp/STYLE.md. Locals use
 * the STYLE.md scheme (argN = AAPCS argument N; u32_N/i32_N/...
 * typed locals; stack_<t>_<off> keeps its stack offset;
 * g_<t>_<addr> keeps its global's address). Address-bearing
 * identifiers (DAT_/LAB_/func_0x callees) are annotations and
 * are never renamed. Cleanup is rename/comment-only, proven by
 * tools/rename_only_check.py; the Ghidra original header and
 * warnings follow below.
 * Structure note (Task Q): the body below keeps its Ghidra-export
 * shape on purpose. Ghidra itself flags this extent as bad instruction data (see the WARNINGs in the body), and the census extent is most plausibly not a real function at all (names.json: fn_0830c4ae, unresolved). There is nothing sound to restructure.
 * Per the gate rule (STYLE.md), a restructured body is adopted only
 * with a passed equivalence proof; until one exists, rename/comment
 * cleanup is as far as this file goes.
 */
/* Ghidra decompilation of flash 0x0830C4AE (fn_0830c4ae) — S865 CM4 app segment.
 * Readable-C tier only: NOT byte-verified. Produced by tools/ghidra_decompile.py. */

/* WARNING: Control flow encountered bad instruction data */

void fn_0830c4ae(undefined1 *arg1)

{
  *(undefined1 **)((int)arg1 * 2) = arg1;
  *arg1 = (char)arg1;
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}

