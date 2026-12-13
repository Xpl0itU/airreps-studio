#!/usr/bin/env python3
"""Exhaustive verification suite for Track 3: AB1562E & AB1563E Dual-Bud iCloud Connect FOTA packages.

Checks performed:
  1. Native host C unit tests (14/14 PASS with -Wall -Wextra -Werror)
  2. 100% emitted Xtensa LX6 opcode whitelist against stock mover[1] (zero illegal/ESP32-only/FP opcodes)
  3. Full branch/jump/call target scan across all instructions in mover[1] (0 interior jumps into ANY hook site)
  4. FOTA envelope: outer SHA-256, LZMA1 (0x5D, 16 KB dict), 4-mover SHA-256s, TLV 0x0013 version tags
  5. mover[0]: PT[1] id=0x02 size, CRC16-CCITT, exact 6-byte diff, L/R byte preservation (0x82A)
  6. mover[1]: exact byte-diff audit against stock (0 unexpected diffs), relay & hook disassembly check, L==R identity
  7. mover[2]: 100% NVKEY checksum verification, exact key set preservation, "AirPods" name check, ANC/DSP intact
  8. mover[3]: ROFS Block 0 & ui.nvr.lz4 bit-identical to stock, all 10 chimes valid 48 kHz mono MP3 (ffprobe)
  9. Real AirReps Studio src/lib/fota.ts parseFotaPackage() + detectFotaSideHint() + checkFotaProjectMatch()
"""
from __future__ import annotations

import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
SCRIPTS_ROOT = SCRIPT_DIR.parent
REPO_ROOT = SCRIPTS_ROOT.parent
sys.path.insert(0, str(SCRIPTS_ROOT))
sys.path.insert(0, str(SCRIPT_DIR))

import build_max_chimes as bmc  # noqa: E402
import build_ab1562e_icloud as builder  # noqa: E402

TOOLCHAIN = Path(os.path.expanduser("~/.platformio/packages/toolchain-xtensa-esp32/bin"))
GCC = str(TOOLCHAIN / "xtensa-esp32-elf-gcc")
AS = str(TOOLCHAIN / "xtensa-esp32-elf-as")
LD = str(TOOLCHAIN / "xtensa-esp32-elf-ld")
OBJDUMP = str(TOOLCHAIN / "xtensa-esp32-elf-objdump")
OBJCOPY = str(TOOLCHAIN / "xtensa-esp32-elf-objcopy")

BRANCH_MNEMONICS = {
    "j", "jx", "call0", "call4", "call8", "call12",
    "beq", "bne", "blt", "bge", "bltu", "bgeu",
    "beqz", "bnez", "bltz", "bgez", "beqz.n", "bnez.n",
    "beqi", "bnei", "blti", "bgei", "bltui", "bgeui",
    "ball", "bnall", "bany", "bnone", "bbc", "bbs", "bbci", "bbsi",
    "loop", "loopnez", "loopgtz",
}

DISASM_LINE_RE = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f]+)\s+([a-z0-9_.]+)(?:\s+(.*))?$")
HEX_ADDR_RE = re.compile(r"\b([0-9a-f]{7,8})\b")


def fail(msg: str) -> None:
    print(f"[FAIL] {msg}")
    sys.exit(1)


def check_host_unit_tests(work_dir: Path) -> None:
    exe = work_dir / "test_1562e_host"
    subprocess.run(
        [
            "cc",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-DMP_HOST_TEST=1",
            "-O2",
            "-o",
            str(exe),
            str(SCRIPT_DIR / "magicpairing_1562e.c"),
            str(SCRIPT_DIR / "test_1562e_host.c"),
        ],
        check=True,
    )
    out = subprocess.check_output([str(exe)], text=True)
    if "ALL 14/14 HOST UNIT TESTS PASSED!" not in out:
        fail(f"Host C unit tests failed:\n{out}")
    print("[PASS] 1. Native host C unit tests: 14/14 PASS (-Wall -Wextra -Werror)")


def make_m1_elf(m1_bytes: bytes, out_elf: Path) -> None:
    raw_bin = out_elf.with_suffix(".bin")
    raw_bin.write_bytes(m1_bytes)
    subprocess.run(
        [
            OBJCOPY,
            "-I", "binary",
            "-O", "elf32-xtensa-le",
            "-B", "xtensa",
            "--rename-section", ".data=.text,alloc,load,readonly,code,contents",
            "--change-section-address", f".text=0x{builder.CODE_BASE:x}",
            str(raw_bin),
            str(out_elf),
        ],
        check=True,
        stderr=subprocess.DEVNULL,
    )


def parse_objdump_instructions(elf_path: Path) -> list[tuple[int, str, str]]:
    out = subprocess.check_output([OBJDUMP, "-d", str(elf_path)], text=True)
    insns: list[tuple[int, str, str]] = []
    for line in out.splitlines():
        m = DISASM_LINE_RE.match(line)
        if not m:
            continue
        pc = int(m.group(1), 16)
        mnem = m.group(3)
        ops = m.group(4) or ""
        insns.append((pc, mnem, ops))
    return insns


def check_opcode_whitelist(model: str, cfg: dict, mp_elf: Path, stock_mnems: set[str], work_dir: Path) -> int:
    # Compile to exact Xtensa assembly (.s) with identical flags, verify 100% of emitted mnemonics,
    # AND re-assemble + link to prove bit-identical match with embedded mp_bin!
    s_path = work_dir / f"verify_{model}.s"
    o_path = work_dir / f"verify_{model}.o"
    e_path = work_dir / f"verify_{model}.elf"
    b_path = work_dir / f"verify_{model}.bin"
    ld_path = work_dir / f"mp_{model}.ld"
    subprocess.run(
        [
            GCC,
            f"-D{cfg['define']}=1",
            "-Os",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-mlongcalls",
            "-mtext-section-literals",
            "-mno-serialize-volatile",
            "-ffreestanding",
            "-fno-builtin",
            "-fno-stack-protector",
            "-fno-common",
            "-S",
            "-o",
            str(s_path),
            str(SCRIPT_DIR / "magicpairing_1562e.c"),
        ],
        check=True,
    )
    subprocess.run([AS, "--longcalls", "--text-section-literals", "-o", str(o_path), str(s_path)], check=True)
    subprocess.run([LD, "-nostdlib", "-T", str(ld_path), "-o", str(e_path), str(o_path)], check=True)
    subprocess.run([OBJCOPY, "-O", "binary", str(e_path), str(b_path)], check=True)
    if b_path.read_bytes() != mp_elf.with_suffix(".bin").read_bytes():
        fail(f"{model}: re-assembled .s does not match built mp_bin bit-for-bit!")

    emitted: set[str] = set()
    asm_re = re.compile(r"^\t([a-z][a-z0-9_.]*)(?:\s|$)")
    for line in s_path.read_text().splitlines():
        m = asm_re.match(line)
        if m:
            emitted.add(m.group(1))

    # Explicitly forbid FP, MAC16, ESP32-only PIE/SIMD, atomic/cache-line, and illegal instructions
    forbidden_prefixes = ("add.s", "sub.s", "mul.s", "lsi", "ssi", "madd.s", "ee.", "lddec", "ldinc", "mula.", "muls.", "ill", "s32c1i", "memw")
    for mnem in sorted(emitted):
        if any(mnem.startswith(p) for p in forbidden_prefixes):
            fail(f"{model} emitted forbidden opcode: {mnem}")

    unknown = emitted - stock_mnems
    if unknown:
        fail(f"{model} emitted opcodes not observed in stock mover[1]: {sorted(unknown)}")
    return len(emitted)


def check_interior_branch_targets(model: str, stock_insns: list[tuple[int, str, str]], cfg: dict, patch_records: list[dict]) -> int:
    # Build dead-body ignore zones: branches originating inside a replaced L2CAP wrapper body
    # are dead code (the function returns at +11..+13 before reaching them).
    dead_origins = [
        (cfg["l2cap_get_ch_mtu"] + 3, cfg["l2cap_get_ch_mtu"] + 0x26),
        (cfg["l2cap_get_src_hdlr"] + 3, cfg["l2cap_get_src_hdlr"] + 0x5E),
        (cfg["l2cap_get_snk_hdlr"] + 3, cfg["l2cap_get_snk_hdlr"] + 0x52),
        (cfg["l2cap_get_loc_cid"] + 3, cfg["l2cap_get_loc_cid"] + 0x53),
        (cfg["l2cap_get_rem_cid"] + 3, cfg["l2cap_get_rem_cid"] + 0x28),
    ]
    # Ranges where ZERO external branches may land:
    #  - For code hooks (stubs/call8s), landing strictly inside (start, end) is illegal.
    #  - For relay tables, landing anywhere inside [start, end) from stock code is illegal.
    #  - For literals (4B), landing anywhere inside [start, end) is illegal.
    forbidden_ranges: list[tuple[int, int, str]] = []
    for pr in patch_records:
        s, e, desc = pr["start"], pr["end"], pr["desc"]
        if "relay table" in desc.lower() or "literal" in desc.lower():
            forbidden_ranges.append((s, e, desc))
        else:
            # Exact start of a replaced hook instruction is a valid jump target (e.g. start of AACP RX block);
            # interior bytes (start+1 .. end-1) MUST NEVER be jumped into!
            if e > s + 1:
                forbidden_ranges.append((s + 1, e, desc))

    total_branches = 0
    for pc, mnem, ops in stock_insns:
        if mnem not in BRANCH_MNEMONICS:
            continue
        if any(lo <= pc < hi for lo, hi in dead_origins):
            continue
        total_branches += 1
        for hm in HEX_ADDR_RE.findall(ops):
            tgt = int(hm, 16)
            if not (builder.CODE_BASE <= tgt < builder.CODE_BASE + 0x200000):
                continue
            for lo, hi, desc in forbidden_ranges:
                if lo <= tgt < hi:
                    fail(
                        f"{model}: branch at 0x{pc:08x} ({mnem} {ops}) jumps into patched range "
                        f"0x{lo:08x}..0x{hi:08x} ({desc})!"
                    )
    return total_branches


def check_rofs_chimes(label: str, stock_m3: bytes, built_m3: bytes, work_dir: Path) -> None:
    b0_magic, _, b0_next, _ = struct.unpack_from("<4sIII", stock_m3, 0)
    assert b0_magic == b"ROFS"
    if built_m3[:b0_next] != stock_m3[:b0_next]:
        fail(f"{label}: ROFS Block 0 modified!")

    def parse_blk1(rofs: bytes) -> dict[int, tuple[str, bytes]]:
        blk = rofs[b0_next:]
        magic, _, _used, cnt = struct.unpack_from("<4sIII", blk, 0)
        assert magic == b"ROFS"
        out: dict[int, tuple[str, bytes]] = {}
        for i in range(cnt):
            ent = blk[16 + i * 72 : 16 + (i + 1) * 72]
            fid = struct.unpack_from("<H", ent, 0)[0]
            name = ent[4:36].split(b"\x00", 1)[0].decode("ascii", errors="replace")
            off, sz = struct.unpack_from("<II", ent, 40)
            out[fid] = (name, blk[off : off + sz])
        return out

    s_files = parse_blk1(stock_m3)
    b_files = parse_blk1(built_m3)
    if set(s_files.keys()) != set(b_files.keys()):
        fail(f"{label}: ROFS Block 1 file ID set changed!")

    # Verify ui.nvr.lz4 (0xFFFF) and all non-chime files are 100% bit-identical
    for fid, (sname, sdata) in s_files.items():
        bname, bdata = b_files[fid]
        assert bname == sname
        if fid not in bmc.CHIME_MAP_48K:
            if bdata != sdata:
                fail(f"{label}: non-chime ROFS file {fid:#06x} ({sname}) changed!")

    # Verify all 10 chimes via ffprobe (48 kHz mono MP3) once per model
    if label.endswith("-L"):
        for fid, (expected_name, _ultra_name) in bmc.CHIME_MAP_48K.items():
            bname, bdata = b_files[fid]
            assert bname == expected_name
            mp3_tmp = work_dir / f"probe_{label}_{fid:04x}.mp3"
            mp3_tmp.write_bytes(bdata)
            pr = subprocess.check_output(
                [
                    "ffprobe", "-v", "error",
                    "-select_streams", "a:0",
                    "-show_entries", "stream=codec_name,sample_rate,channels",
                    "-of", "json",
                    str(mp3_tmp),
                ],
                text=True,
            )
            info = json.loads(pr)["streams"][0]
            if info["codec_name"] != "mp3" or int(info["sample_rate"]) != 48000 or int(info["channels"]) != 1:
                fail(f"{label} ROFS {fid:#06x} ({bname}) invalid audio format: {info}")


def check_nvkey_partition(label: str, stock_m2: bytes, built_m2: bytes, old_name: bytes, new_name: bytes) -> None:
    s_secs = bmc.parse_packed_nvkey_sectors(stock_m2)
    b_secs = bmc.parse_packed_nvkey_sectors(built_m2)
    s_map = {k: v for _t, recs in s_secs for k, v in recs}
    b_map = {k: v for _t, recs in b_secs for k, v in recs}
    if set(s_map.keys()) != set(b_map.keys()):
        fail(f"{label}: NVKEY key set changed!")
    if 0xFC20 in b_map:
        fail(f"{label}: NVKEY 0xFC20 unexpectedly present in stock/built mover[2]!")

    changed_keys = {k for k in s_map if s_map[k] != b_map[k]}
    allowed = {0xF202, 0x3900, 0x3901}
    if not changed_keys or not changed_keys.issubset(allowed):
        fail(f"{label}: unexpected NVKEY diffs: {[hex(k) for k in sorted(changed_keys)]}")

    for k in changed_keys:
        if old_name in b_map[k]:
            fail(f"{label}: old name {old_name!r} still present in NVKEY {k:#06x}")
        if new_name not in b_map[k]:
            fail(f"{label}: new name {new_name!r} missing from NVKEY {k:#06x}")


def check_studio_fota_ts(manifest: list[dict], out_dir: Path, work_dir: Path) -> None:
    ts_script = work_dir / "check_studio_track3.ts"
    items_json = json.dumps(
        [
            {
                "path": str(out_dir / e["file"]),
                "file": e["file"],
                "model": e["model"],
                "side": e["side"],
                "version": e["version"],
                "expected_proj": e["model"],
                "expected_side": "left" if e["side"] == "L" else "right",
                "sample_device_ver": (
                    "V31.6.62.15" if e["model"] == "S62" else
                    "V31.6.65.6" if e["model"] == "S65" else
                    "V31.6.45.153" if e["model"] == "S45" else
                    "V31.6.235.138"
                ),
            }
            for e in manifest
        ]
    )
    ts_script.write_text(
        f"""import fs from "fs";
import {{
  parseFotaPackage,
  detectFotaSideHint,
  checkFotaProjectMatch,
}} from "{(REPO_ROOT / 'src' / 'lib' / 'fota.ts').as_posix()}";

const items = {items_json};
(async () => {{
  for (const it of items) {{
    const buf = fs.readFileSync(it.path);
    const u8 = new Uint8Array(buf.buffer, buf.byteOffset, buf.byteLength);
    const parsed = await parseFotaPackage(u8);
    if (!parsed.sha256Valid) {{
      throw new Error(`SHA-256 invalid for ${{it.file}}`);
    }}
    if (parsed.version !== it.version) {{
      throw new Error(`Version mismatch for ${{it.file}}: got ${{parsed.version}}, want ${{it.version}}`);
    }}
    if (parsed.movers.length !== 4 || parsed.regionShaCount !== 4) {{
      throw new Error(`Expected 4 movers/SHAs for ${{it.file}}, got ${{parsed.movers.length}}/${{parsed.regionShaCount}}`);
    }}
    if (!parsed.isAirohaFotaCompatible) {{
      throw new Error(`Not Airoha FOTA compatible: ${{it.file}}`);
    }}
    const side = detectFotaSideHint(it.file, parsed);
    if (side !== it.expected_side) {{
      throw new Error(`Side hint mismatch for ${{it.file}}: got ${{side}}, want ${{it.expected_side}}`);
    }}
    const okMatch = checkFotaProjectMatch(it.sample_device_ver, parsed.version, it.file);
    if (!okMatch.ok || okMatch.pkgProject !== it.expected_proj) {{
      throw new Error(`Self-match failed for ${{it.file}}: ${{JSON.stringify(okMatch)}}`);
    }}
    const badMatch1 = checkFotaProjectMatch("V310.1.865.10", parsed.version, it.file);
    if (badMatch1.ok) {{
      throw new Error(`Cross-model guard failed (S865) for ${{it.file}}: ${{JSON.stringify(badMatch1)}}`);
    }}
    const badMatch2 = checkFotaProjectMatch("V310.6.505.190", parsed.version, it.file);
    if (badMatch2.ok) {{
      throw new Error(`Cross-model guard failed (S505) for ${{it.file}}: ${{JSON.stringify(badMatch2)}}`);
    }}
    console.log(`[STUDIO-PASS] ${{it.file}} ver=${{parsed.version}} side=${{side}} proj=${{okMatch.pkgProject}} movers=${{parsed.movers.length}} shaValid=${{parsed.sha256Valid}}`);
  }}
  console.log("ALL 8/8 STUDIO FOTA.TS CHECKS PASSED!");
}})().catch((e) => {{ console.error(e); process.exit(1); }});
"""
    )
    esbuild = REPO_ROOT / "node_modules" / ".bin" / "esbuild"
    bundle_js = work_dir / "check_studio_track3.cjs"
    subprocess.run(
        [
            str(esbuild),
            str(ts_script),
            "--bundle",
            "--platform=node",
            f"--outfile={bundle_js}",
        ],
        cwd=str(REPO_ROOT),
        check=True,
        stderr=subprocess.DEVNULL,
    )
    out = subprocess.check_output(["node", str(bundle_js)], cwd=str(REPO_ROOT), text=True)
    if "ALL 8/8 STUDIO FOTA.TS CHECKS PASSED!" not in out:
        fail(f"Studio fota.ts verification failed:\n{out}")
    print("[PASS] 9. Real AirReps Studio src/lib/fota.ts: 8/8 PASS (parse + side + project match + cross-model block)")


def main() -> None:
    work_dir = Path("/tmp/xtensa-1562e/build")
    stock_dir = bmc.DEFAULT_STOCK_DIR
    out_dir = bmc.DEFAULT_OUT_DIR
    manifest_path = work_dir / "build_manifest.json"
    if not manifest_path.exists():
        fail(f"Missing {manifest_path}; run build_ab1562e_icloud.py first!")
    manifest = json.loads(manifest_path.read_text())
    assert len(manifest) == 8

    # 1. Host C unit tests
    check_host_unit_tests(work_dir)

    # Cache per-model mover[1] checks
    verified_models: dict[str, bytes] = {}
    summary_rows: list[str] = []

    for entry in manifest:
        model = entry["model"]
        side = entry["side"]
        label = f"{model}-{side}"
        cfg = builder.MODEL_CONFIGS[model]

        stock_bytes = bmc.ensure_stock_file(stock_dir, entry["stock_rel"]).read_bytes()
        built_path = out_dir / entry["file"]
        built_bytes = built_path.read_bytes()

        # 4. FOTA envelope check (outer SHA-256, LZMA1 0x5D/16KB, 4-mover SHA-256s, TLV 0x0013)
        s_parsed = bmc.parse_unencrypted_fota(stock_bytes)
        b_parsed = bmc.parse_unencrypted_fota(built_bytes)
        assert len(b_parsed.movers) == 4
        v13_off, v13_len = b_parsed.tlv_offsets[0x0013]
        v13_str = b_parsed.header[v13_off : v13_off + v13_len].split(b"\x00", 1)[0].decode("ascii")
        if v13_str != entry["version"]:
            fail(f"{label}: TLV 0x0013 version mismatch: {v13_str} != {entry['version']}")

        def get_movers(p: bmc.FotaParsed) -> list[bytes]:
            return [p.raw[so - 0x1000 : so - 0x1000 + ln] for so, ln, _da in p.movers]

        s_m0, s_m1, s_m2, s_m3 = get_movers(s_parsed)
        b_m0, b_m1, b_m2, b_m3 = get_movers(b_parsed)

        # 5. mover[0] verification
        if len(b_m0) != len(s_m0):
            fail(f"{label}: mover[0] size changed")
        m0_diffs = [i for i in range(len(s_m0)) if s_m0[i] != b_m0[i]]
        # Only PT[1].size (offsets 19..22) and CRC16 (offsets 0x3F..0x40) may differ
        allowed_m0 = {19, 20, 21, 22, 0x3F, 0x40}
        if not set(m0_diffs).issubset(allowed_m0):
            fail(f"{label}: unexpected mover[0] diff offsets: {m0_diffs}")
        exp_crc = builder.crc16_ccitt(b_m0[:0x3F])
        got_crc = struct.unpack_from("<H", b_m0, 0x3F)[0]
        if exp_crc != got_crc:
            fail(f"{label}: mover[0] PT CRC16 mismatch: {got_crc:#06x} != {exp_crc:#06x}")
        if b_m0[0x82A] != ord(side):
            fail(f"{label}: mover[0] L/R marker at 0x82A corrupted: {b_m0[0x82A]:#x}")

        # 6. mover[1] verification (opcode whitelist, interior branch scan, exact byte-diff audit)
        if len(b_m1) != len(s_m1) + builder.MP_EXPAND:
            fail(f"{label}: mover[1] expansion length wrong")
        if model not in verified_models:
            stock_elf = work_dir / f"verify_{model}_stock_m1.elf"
            make_m1_elf(s_m1, stock_elf)
            stock_insns = parse_objdump_instructions(stock_elf)
            stock_mnems = {mn for _pc, mn, _ops in stock_insns if not mn.startswith(".")}

            n_mnems = check_opcode_whitelist(model, cfg, Path(entry["mp_elf"]), stock_mnems, work_dir)
            n_branches = check_interior_branch_targets(model, stock_insns, cfg, entry["patch_records"])

            # Exact byte-diff audit in stock mover[1] range
            allowed_m1: set[int] = set()
            for pr in entry["patch_records"]:
                for a in range(pr["start"], pr["end"]):
                    allowed_m1.add(a - builder.CODE_BASE)
            actual_diffs = {i for i in range(len(s_m1)) if s_m1[i] != b_m1[i]}
            unexpected = actual_diffs - allowed_m1
            if unexpected:
                fail(f"{label}: {len(unexpected)} unexpected byte diffs in mover[1]!")

            mp_bin = Path(entry["mp_elf"]).with_suffix(".bin").read_bytes()
            tail = b_m1[len(s_m1) :]
            if tail[: len(mp_bin)] != mp_bin or any(b != 0xFF for b in tail[len(mp_bin) :]):
                fail(f"{label}: expanded +8 KB tail does not match mp_bin + 0xFF pad!")

            verified_models[model] = b_m1
            print(
                f"[PASS] 2/3/6. {model} ({cfg['chip']}): {n_mnems} unique opcodes 100% whitelisted | "
                f"{n_branches:,} stock branches scanned -> 0 interior hook hits | "
                f"{len(actual_diffs)}/{len(allowed_m1)} expected mover[1] bytes patched | MP={len(mp_bin):,}B"
            )
        else:
            if b_m1 != verified_models[model]:
                fail(f"{label}: R mover[1] is NOT bit-identical to L mover[1]!")

        # 7. mover[2] NVKEY check
        check_nvkey_partition(label, s_m2, b_m2, cfg["old_name"], cfg["new_name"])

        # 8. mover[3] ROFS & 48 kHz chimes check
        check_rofs_chimes(label, s_m3, b_m3, work_dir)

        summary_rows.append(
            f"  {entry['file']:44s} {entry['size']:9,} B  ver={entry['version']:27s}  "
            f"hdr_sha256={entry['fota_hdr_sha256']}"
        )

    print("[PASS] 4/5/7/8. All 8/8 binaries: FOTA SHA-256, LZMA1, PT CRC16, L/R marker, NVKEY checksums & ROFS 48kHz MP3s PASS")

    # 9. Real AirReps Studio src/lib/fota.ts check
    check_studio_fota_ts(manifest, out_dir, work_dir)

    print("\n=== ALL VERIFICATION GATES PASSED (8/8 BINARIES) ===")
    for row in summary_rows:
        print(row)


if __name__ == "__main__":
    main()
