#!/usr/bin/env python3
"""Readability cleanup for the readable-C sets (rename/comment-only).

Targets:
  * decomp/src/reference/decompiled/**/*.c — Ghidra exports of the S865 CM4 app
  * dsp-emu/ghidra_out/anc_decomp/*.c — Ghidra exports of the DSP0 ANC set

Method (see decomp/STYLE.md): each file gets a STYLE.md header, its
function gets an evidence-labelled descriptive name, Ghidra placeholder
locals (param_N, uVarN, iVar1, uStack_14, iRam........) are renamed to
the systematic scheme, and the edit is then PROVEN rename-only by
tools/rename_only_check.py (token streams identical modulo the rename
map, comments stripped). Any file failing the check is restored
byte-for-byte and reported as reverted.

Address-bearing identifiers are annotations and are never renamed:
DAT_<addr> (DSP globals), LAB_<addr>, code_r0x<addr>, and func_0x<addr>
callee cross-references.

Nothing here touches hardware; all checks are local text/token work.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
WORK = DECOMP.parent
CHECKER = HERE / "rename_only_check.py"
TMP = Path("/tmp/c-cleanup-backup")
TMP.mkdir(exist_ok=True)

# ---------------------------------------------------------------- CM4 set
# addr -> (name, confidence, summary, {param_N: new_name})
CM4 = {
    0x081CA180: ("scatter_copy", "known",
                 "Word copy loop (src -> dst until end); the Ghidra view of "
                 "the byte-verified asm leaf of the same name. Ghidra's "
                 "leading param_1 is unused by the real code.",
                 {"param_2": "src", "param_3": "dst", "param_4": "end",
                  "param_1": "unused_r0"}),
    0x081D6D98: ("dump_tables_via_log__081d6d98", "pattern",
                 "No-argument routine that walks two global tables and "
                 "passes their entries to log-style callees "
                 "(func_0x0830a300 / func_0x08309260).", {}),
    0x081E4488: ("ret_const_0__081e4488", "pattern",
                 "Returns 0. (Also byte-verified as an asm leaf.)", {}),
    0x081E46CC: ("opcode_dispatch__081e46cc", "pattern",
                 "Dispatches on arg2 (opcode): cases 4, 5, 6, 9, 10, 0xD, "
                 "0xE call small handlers; cases 9/10 fetch a struct field "
                 "(+0x38 / +0x14) through func_0x08309840 into *out_value. "
                 "Returns 1 immediately when arg1 is non-zero, else a "
                 "status code (0, or 0x15 in case 0xE).",
                 {"param_2": "opcode", "param_3": "out_value"}),
    0x081FAE8C: ("ret_const_0__081fae8c", "pattern",
                 "Returns 0. (Also byte-verified as an asm leaf.)", {}),
    0x0820BC84: ("init_sequence__0820bc84", "pattern",
                 "Sequenced initialisation: calls a series of setup "
                 "helpers, checks a status helper's result, and programs "
                 "fields of a global struct (puRam0820bd34).", {}),
    0x0821643C: ("fn_0821643c", "unresolved",
                 "Largest decompiled function in the set (600 B, 3 args). "
                 "Identity not yet established; Ghidra reports many PIC-"
                 "construction warnings, so treat the body as approximate. "
                 "Header records the signature and callees only.", {}),
    0x08235C6C: ("struct_init_fields__08235c6c", "pattern",
                 "Initialises fields of the struct at arg1: zeroes +0xC, "
                 "+0x10 and +0x18, stores arg2 at +4 and (arg3 & ~1) at "
                 "+8. Byte-verified as an asm leaf under the same stem.",
                 {"param_1": "obj", "param_2": "field04_value",
                  "param_3": "field08_value"}),
    0x082423F8: ("ret_const_0__082423f8", "pattern",
                 "Returns 0. (Also byte-verified as an asm leaf.)", {}),
    0x08245650: ("process_record__08245650", "pattern",
                 "Processes a record struct (arg1) with three key/index "
                 "arguments; reads record bytes at +6/+7, calls lookup "
                 "helpers (func_0x08244f34 / func_0x08244e84), returns 0 "
                 "on success and 0xFFFFFFFF on failure.", {}),
    0x0826B9D4: ("read_pair__0826b9d4", "pattern",
                 "Reads a (u32 pointer, s16 pointer) pair and returns a "
                 "combined u32 result.", {}),
    0x0828329A: ("ret_const_0__0828329a", "pattern",
                 "Returns 0. (Also byte-verified as an asm leaf.)", {}),
    0x08283A08: ("event_dispatch__08283a08", "pattern",
                 "Dispatches on a byte of the event struct at arg1, with "
                 "log-style calls (func_0x081fc2e4) on each path; returns "
                 "a status int.", {}),
    0x082961D6: ("ret_const_0__082961d6", "pattern",
                 "Returns 0. (Also byte-verified as an asm leaf.)", {}),
    0x082A35E4: ("fn_082a35e4", "unresolved",
                 "Two-argument void routine; identity not yet established.",
                 {}),
    0x082BA7FC: ("check_with_log__082ba7fc", "pattern",
                 "Five-argument predicate returning a byte; logs through "
                 "func_0x08267dd4 (message id 0x6D) on one path.", {}),
    0x082C5A2C: ("byte_opcode_dispatch__082c5a2c", "pattern",
                 "Dispatches on the first byte of the buffer at arg1 "
                 "(switch over *arg1) into per-opcode handlers; returns a "
                 "status code.", {"param_1": "buf"}),
    0x082D55D0: ("pair_compute__082d55d0", "pattern",
                 "Combines two u32 arguments and returns the u32 result.",
                 {}),
    0x082EB220: ("field_read__082eb220", "pattern",
                 "Dereferences the int pointer at arg1 and returns a "
                 "derived u32 value.", {}),
    0x0830C4AE: ("fn_0830c4ae", "unresolved",
                 "Ghidra hit bad instruction data here (halt_baddata): "
                 "this extent is most plausibly data or a mis-split "
                 "boundary, NOT a real function. Kept verbatim apart "
                 "from the header; do not rely on the body.", {}),
    0x08313788: ("fn_08313788", "unresolved",
                 "Four-argument void routine; identity not yet established.",
                 {}),
    0x083138F8: ("fn_083138f8", "unresolved",
                 "Four-argument void routine; identity not yet established.",
                 {}),
    0x0832954E: ("fn_0832954e", "unresolved",
                 "Three-argument void routine; identity not yet established.",
                 {}),
    0x0833D9D2: ("fn_0833d9d2", "unresolved",
                 "One-argument void routine; identity not yet established.",
                 {}),
}

# ---------------------------------------------------------------- DSP set
# file offset -> (name, confidence, summary, {param_N: new_name})
DSP = {
    0x0AAB8: ("anc_ramp_timer_mutex_give", "evidence",
              "Ramp-timer mutex/semaphore give helper: reads a counter "
              "from the ANC state struct (+0x78); negative -> semaphore-"
              "style give with 4 args, otherwise mutex-style give with a "
              "timeout out-parameter. Logs 'anc_ramp_timer_mutex_give "
              "error' (string at file 0x9EF40). Doc: anc-control-path.md.",
              {}),
    0x29880: ("adap_pt_omix_switch", "evidence",
              "ADAP_PT (adaptive passthrough) OMIX switch in the "
              "hw_vivid_passthru module: selects 1 of 11 config tables "
              "plus a config code and calls the coefficient setter at "
              "runtime; changes are timer-driven and ramped under a "
              "mutex. Doc: anc-control-path.md section 3.", {}),
    0x2B0D8: ("hal_audio_device_set_anc_w1", "evidence",
              "Wrapper 1 of the hal_audio_device_set_anc family: calls "
              "the HAL setter with the per-device descriptor at "
              "table + dev_idx * 0x4C and returns its result.",
              {"param_1": "dev_idx", "param_2": "value"}),
    0x2B0FC: ("hal_audio_device_set_anc_w2", "evidence",
              "Wrapper 2 of the hal_audio_device_set_anc family: same "
              "0x4C-stride descriptor shape as w1, different callee.",
              {"param_1": "dev_idx", "param_2": "value"}),
    0x2B120: ("hal_audio_device_set_anc_w3", "evidence",
              "Wrapper 3 of the hal_audio_device_set_anc family: void "
              "variant of the 0x4C-stride descriptor call.",
              {"param_1": "dev_idx", "param_2": "value"}),
    0x2B148: ("hal_audio_device_set_anc_w4", "evidence",
              "Wrapper 4 of the hal_audio_device_set_anc family: calls "
              "the setter, issues a memw() barrier, and calls a second "
              "setter only while the guard global is zero.",
              {"param_1": "dev_idx", "param_2": "value"}),
    0x322F4: ("audio_ccni_msg_cb_pool_init", "evidence",
              "Initialises the AUDIO CCNI message-callback memory pool: "
              "allocates 0x600 bytes, zeroes it, stores it at ctx+0x24 "
              "with a list head at ctx+0x28; logs 'AUDIO CCNI MSG CB "
              "malloc mem poll failed !!' on failure. This is the "
              "CM4->DSP command path ANC commands travel on.", {}),
    0x3A72C: ("buffer_pool_allocator", "evidence",
              "Buffer-pool allocator (per anc-audio-interface.md): scans "
              "a table for the 0x20 marker to size a block, allocates, "
              "stores the handle at struct +0xA8 (uptr_1[0x2A]) and "
              "zeroes the block. Not the stream task loop.", {}),
    0x46590: ("anc_get_device_by_mic_enum", "evidence",
              "Looks up the ANC device for a microphone enum; the "
              "firmware names this function itself (name string at file "
              "0x9F01E, anc_control.c path at 0x9EFB9 on the error path).",
              {}),
    0x51130: ("anc_init", "evidence",
              "ANC initialisation: creates the ANC_timer and "
              "ANC_mic_switch_timer and zeroes the 796-byte ANC state "
              "struct at 0x04561E7C. Doc: anc-control-path.md section 1.",
              {}),
    0x53368: ("stream_function_hw_vivid_passthru_initialize", "evidence",
              "Full Adapt ANC stream initialiser for hw_vivid_passthru; "
              "names itself via the string at file 0x9F7B4 and emits "
              "'[Full Adapt ANC]Wrong buffer size'. Doc: "
              "anc-control-path.md section 6.", {}),
}

PREFIX = [  # Ghidra local-name prefixes -> systematic replacements
    (r"ppuVar(\d+)", r"upptr_\1"), (r"puVar(\d+)", r"uptr_\1"),
    (r"piVar(\d+)", r"iptr_\1"), (r"pcVar(\d+)", r"str_\1"),
    (r"uVar(\d+)", r"u32_\1"), (r"iVar(\d+)", r"i32_\1"),
    (r"cVar(\d+)", r"chr_\1"), (r"sVar(\d+)", r"i16_\1"),
    (r"bVar(\d+)", r"u8_\1"), (r"lVar(\d+)", r"i64_\1"),
    (r"puStack_([0-9a-f]+)", r"stack_uptr_\1"),
    (r"piStack_([0-9a-f]+)", r"stack_iptr_\1"),
    (r"uStack_([0-9a-f]+)", r"stack_u32_\1"),
    (r"iStack_([0-9a-f]+)", r"stack_i32_\1"),
    (r"cStack_([0-9a-f]+)", r"stack_chr_\1"),
    (r"ppuRam([0-9a-f]+)", r"g_upptr_\1"), (r"puRam([0-9a-f]+)", r"g_uptr_\1"),
    (r"piRam([0-9a-f]+)", r"g_iptr_\1"), (r"uRam([0-9a-f]+)", r"g_u32_\1"),
    (r"iRam([0-9a-f]+)", r"g_i32_\1"), (r"pcRam([0-9a-f]+)", r"g_str_\1"),
    (r"cRam([0-9a-f]+)", r"g_chr_\1"),
]


def build_map(text, fn_old, fn_new, param_names):
    mapping = {}
    if fn_old != fn_new:
        mapping[fn_old] = fn_new
    for p in sorted(set(re.findall(r"\bparam_\d+\b", text)), reverse=True):
        mapping[p] = param_names.get(p, "arg" + p.split("_")[1])
    for pat, rep in PREFIX:
        for match in re.finditer(r"\b" + pat + r"\b", text):
            old = match.group(0)
            new = re.sub(r"\b" + pat + r"\b", rep, old)
            if new != old:
                mapping[old] = new
    return mapping


def apply_map(text, mapping):
    for old in sorted(mapping, key=len, reverse=True):
        text = re.sub(r"\b" + re.escape(old) + r"\b", mapping[old], text)
    return text


def process(path, addr_label, name, conf, summary, param_names, kind):
    text = path.read_text()
    m = re.search(r"\b(FUN_[0-9a-fA-F]+)\b", text)
    fn_old = m.group(1) if m else None
    mapping = build_map(text, fn_old, name, param_names)
    header = (
        f"/* {name} — {addr_label} ({kind}).\n"
        f" *\n"
        f" * {summary}\n"
        f" * Naming: [confidence: {conf}] — see decomp/STYLE.md. Locals use\n"
        f" * the STYLE.md scheme (argN = argument N (AAPCS register order); u32_N/i32_N/...\n"
        f" * typed locals; stack_<t>_<off> keeps its stack offset;\n"
        f" * g_<t>_<addr> keeps its global's address). Address-bearing\n"
        f" * identifiers (DAT_/LAB_/func_0x callees) are annotations and\n"
        f" * are never renamed. Cleanup is rename/comment-only, proven by\n"
        f" * tools/rename_only_check.py; the Ghidra original header and\n"
        f" * warnings follow below.\n"
        f" */\n")
    cleaned = header + apply_map(text, mapping)
    backup = TMP / (path.parent.name + "_" + path.name)
    backup.write_text(text)
    mapfile = TMP / (path.stem + ".map.json")
    mapfile.write_text(json.dumps(mapping))
    path.write_text(cleaned)
    r = subprocess.run([sys.executable, str(CHECKER), str(backup),
                        str(path), str(mapfile)], capture_output=True, text=True)
    if r.returncode != 0:
        path.write_text(text)  # revert
        print(f"{path.name}: REVERTED — {r.stdout.strip().splitlines()[0] if r.stdout else r.stderr}")
        return "reverted"
    print(f"{path.name}: cleaned -> {name} ({len(mapping)} renames, {r.stdout.strip()})")
    return "cleaned"


def main():
    results = {"cleaned": 0, "reverted": 0}
    for f in sorted((DECOMP / "src" / "reference" / "decompiled").rglob("*.c")):
        addr = int(f.stem, 16)
        if addr not in CM4:
            print(f"{f.name}: no table entry — skipped")
            continue
        name, conf, summary, params = CM4[addr]
        r = process(f, f"flash 0x{addr:08X}, S865 CM4 app segment",
                    name, conf, summary, params,
                    "Ghidra readable-C tier, NOT byte-verified")
        results[r] += 1
    dsp_dir = WORK / "dsp-emu" / "ghidra_out" / "anc_decomp"
    for f in sorted(dsp_dir.glob("*.c")):
        off = int(f.stem.split("_")[1], 16)
        if off not in DSP:
            print(f"{f.name}: no table entry — skipped")
            continue
        name, conf, summary, params = DSP[off]
        r = process(f, f"DSP0 image file offset 0x{off:05X}",
                    name, conf, summary, params,
                    "Ghidra readable-C tier, Xtensa HiFi DSP0; no byte-compare "
                    "exists for this image (see decomp/TOOLCHAIN.md)")
        results[r] += 1
    print(json.dumps(results))
    return 0


if __name__ == "__main__":
    sys.exit(main())
