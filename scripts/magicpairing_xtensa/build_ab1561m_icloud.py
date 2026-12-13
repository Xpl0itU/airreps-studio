#!/usr/bin/env python3
"""Reproducible builder for Airoha AB1561M Single-Unit AirPods Max iCloud Connect
(CID 0x0030 MagicPairing + "AirPods Max" default name fix) beta FOTA packages.

Targets:
  - H230 (AirPods Max V3P, V152.6.230.5) -> public/firmware/H230_V152.6.230.5_icloud_beta_fota.bin
  - H20  (AirPods Max V2,  V152.6.20.126) -> public/firmware/H20_V152.6.20.126_icloud_beta_fota.bin
  - H20  (AirPods Max V2,  V152.6.20.125) -> public/firmware/H20_V152.6.20.125_icloud_beta_fota.bin

Usage:
  python3 scripts/magicpairing_xtensa/build_ab1561m_icloud.py
  python3 scripts/magicpairing_xtensa/build_ab1561m_icloud.py --target H230
"""
from __future__ import annotations

import argparse
import hashlib
import lzma
import os
import shutil
import struct
import subprocess
import tempfile
import urllib.request
from dataclasses import dataclass
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parent.parent
DEFAULT_STOCK_DIR = Path("/tmp/max-rd")
DEFAULT_OUT_DIR = REPO_ROOT / "public" / "firmware"

CODE_BASE = 0x08013000
MP_EXPAND = 0x2000  # +8 KB flash expansion (2 x 4 KB erase pages)
OLD_NAME = b"cc pro max"
NEW_NAME = b"AirPods Max"

CFLAGS = [
    "-Os",
    "-mlongcalls",
    "-mtext-section-literals",
    "-mno-serialize-volatile",
    "-ffreestanding",
    "-fno-builtin",
    "-fno-stack-protector",
    "-fno-common",
    "-Wall",
    "-Wextra",
    "-Werror",
]


@dataclass(frozen=True)
class TargetSpec:
    key: str
    macro: str
    project_code: str
    stock_filename: str
    stock_sha256: str
    stock_url: str
    out_filename: str
    version_tag: bytes
    expected_rodata_hits: int
    pt_orig_size: int
    pt_trailer_mode: str  # "crc16" (H230) or "aa55" (H20)
    mp_flash: int
    mp_vma: int
    bss_patch_addr: int
    bss_orig_val: int
    bss_new_val: int
    # Relays: list of (base_addr, list_of_symbol_names, is_zero_cave)
    relay_blocks: tuple[tuple[int, tuple[str, ...], bool], ...]
    # Hook sites
    h1_extfeat_addr: int
    h2_infotype3_addr: int
    h3_src_hdlr_addr: int
    h4_sink_hdlr_addr: int
    h5_rem_cid_addr: int
    h6_mtu_addr: int
    h7_aacp_tx_addr: int
    h7_aacp_tx_orig_target: int
    h8_aacp_rx_addr: int
    h8_aacp_rx_end: int
    h8_aacp_rx_asm: str  # formatted with {relay}
    h9_lk_lookup_addr: int
    h9_lk_lookup_orig_target: int
    h10_ble_adv_addr: int
    h10_ble_adv_orig_target: int


TARGETS: dict[str, TargetSpec] = {
    "H230": TargetSpec(
        key="H230",
        macro="TARGET_H230",
        project_code="H230",
        stock_filename="H230_cc_pro_max_AB1561M_V152.6.230.5_FotaPackage.bin",
        stock_sha256="f50fbcd3903aade861957ce1aa1d072f6cd3c6001769714d1940ee004a86c299",
        stock_url=(
            "http://twsfota.198509.xyz/headset_fota_bin/H230/AB1561M/"
            "H230_cc%20pro%20max_AB1561M_V152.6.230.5_fota/FotaPackage.bin"
        ),
        out_filename="H230_V152.6.230.5_icloud_beta_fota.bin",
        version_tag=b"V152.6.230.5.ULTRA_ICLOUD",
        expected_rodata_hits=1,
        pt_orig_size=0x0011D610,
        pt_trailer_mode="crc16",
        mp_flash=0x08131000,
        mp_vma=0x28131000,
        bss_patch_addr=0x080E8EE8,
        bss_orig_val=0x0450C140,
        bss_new_val=0x0450C110,
        relay_blocks=(
            (
                0x080131C0,
                (
                    "mp_l2cap_info_type3_hook",
                    "mp_l2cap_get_src_handler",
                    "mp_l2cap_get_sink_handler",
                    "mp_l2cap_get_remote_cid",
                    "mp_l2cap_get_channel_mtu",
                    "mp_aacp_send_0031_hook",
                    "mp_aacp_rx_hook",
                    "mp_link_key_lookup_hook",
                    "mp_ble_adv_encrypt_hook",
                ),
                True,
            ),
        ),
        h1_extfeat_addr=0x0806D653,
        h2_infotype3_addr=0x0806D34A,
        h3_src_hdlr_addr=0x0806D9CF,
        h4_sink_hdlr_addr=0x0806DAB7,
        h5_rem_cid_addr=0x0806DE87,
        h6_mtu_addr=0x0806DF97,
        h7_aacp_tx_addr=0x0802071E,
        h7_aacp_tx_orig_target=0x080205D0,
        h8_aacp_rx_addr=0x08020D52,
        h8_aacp_rx_end=0x08020D6D,
        h8_aacp_rx_asm=(
            "l8ui   a15, a3, 26\n"
            "addi.n a15, a15, 1\n"
            "s8i    a15, a3, 26\n"
            "mov.n  a10, a3\n"
            "mov.n  a11, a2\n"
            "mov.n  a12, a5\n"
            "call8  0x{relay:08x}\n"
            "bnez   a10, 0x0802107a\n"
            "nop\n"
            "nop.n\n"
            "nop.n\n"
        ),
        h9_lk_lookup_addr=0x080645D4,
        h9_lk_lookup_orig_target=0x08066018,
        h10_ble_adv_addr=0x080215AD,
        h10_ble_adv_orig_target=0x08075AAC,
    ),
    "H20_126": TargetSpec(
        key="H20_126",
        macro="TARGET_H20_126",
        project_code="H20",
        stock_filename="H20_cc_pro_max_AB1561M_V152.6.20.126_FotaPackage.bin",
        stock_sha256="b716a29240f406a95a39cca3ca070242f13eec8abc374956e7ff09fa9ddff7f6",
        stock_url=(
            "http://twsfota.198509.xyz/headset_fota_bin/H20/AB1561M/"
            "H20_cc%20pro%20max_AB1561M_V152.6.20.126_fota/FotaPackage.bin"
        ),
        out_filename="H20_V152.6.20.126_icloud_beta_fota.bin",
        version_tag=b"V152.6.20.126.ULTRA_ICLOUD",
        expected_rodata_hits=0,
        pt_orig_size=0x00121A48,
        pt_trailer_mode="aa55",
        mp_flash=0x08135000,
        mp_vma=0x28135000,
        bss_patch_addr=0x080EC580,
        bss_orig_val=0x0450C180,
        bss_new_val=0x0450C150,
        relay_blocks=(
            (
                0x080131C0,
                (
                    "mp_l2cap_info_type3_hook",
                    "mp_l2cap_get_src_handler",
                    "mp_l2cap_get_sink_handler",
                    "mp_l2cap_get_remote_cid",
                    "mp_l2cap_get_channel_mtu",
                    "mp_link_key_lookup_hook",
                ),
                True,
            ),
            # Mid-range relays inside dead unreachable body of hooked L2cap_GetSourceHandler
            # (within -226 KB of Hook 7/8/10 at 0x080A44AD..0x080A52A6, well inside +/-512 KB call8 range)
            (
                0x0806CA98,
                (
                    "mp_aacp_send_0031_hook",
                    "mp_aacp_rx_hook",
                    "mp_ble_adv_encrypt_hook",
                ),
                False,
            ),
        ),
        h1_extfeat_addr=0x0806C70B,
        h2_infotype3_addr=0x0806C402,
        h3_src_hdlr_addr=0x0806CA87,
        h4_sink_hdlr_addr=0x0806CB6F,
        h5_rem_cid_addr=0x0806CF3F,
        h6_mtu_addr=0x0806D04F,
        h7_aacp_tx_addr=0x080A44AD,
        h7_aacp_tx_orig_target=0x080A4374,
        h8_aacp_rx_addr=0x080A4A13,
        h8_aacp_rx_end=0x080A4A29,
        h8_aacp_rx_asm=(
            "l8ui   a12, a2, 26\n"
            "addi.n a12, a12, 1\n"
            "s8i    a12, a2, 26\n"
            "mov.n  a10, a2\n"
            "mov.n  a11, a3\n"
            "mov.n  a12, a5\n"
            "call8  0x{relay:08x}\n"
            "bnez   a10, 0x080a4d65\n"
            "nop.n\n"
        ),
        h9_lk_lookup_addr=0x0806376C,
        h9_lk_lookup_orig_target=0x080651B0,
        h10_ble_adv_addr=0x080A52A6,
        h10_ble_adv_orig_target=0x0807489C,
    ),
    "H20_125": TargetSpec(
        key="H20_125",
        macro="TARGET_H20_125",
        project_code="H20",
        stock_filename="H20_cc_pro_max_AB1561M_V152.6.20.125_FotaPackage.bin",
        stock_sha256="6b1bbbe3ac3e1b0f86637d065d079123d1ef76822bfde3b1a8195074ba458abe",
        stock_url=(
            "http://twsfota.198509.xyz/headset_fota_bin/H20/AB1561M/"
            "H20_cc%20pro%20max_AB1561M_V152.6.20.125_fota/FotaPackage.bin"
        ),
        out_filename="H20_V152.6.20.125_icloud_beta_fota.bin",
        version_tag=b"V152.6.20.125.ULTRA_ICLOUD",
        expected_rodata_hits=0,
        pt_orig_size=0x00121A48,
        pt_trailer_mode="aa55",
        mp_flash=0x08135000,
        mp_vma=0x28135000,
        bss_patch_addr=0x080EC580,
        bss_orig_val=0x0450C180,
        bss_new_val=0x0450C150,
        relay_blocks=(
            (
                0x080131C0,
                (
                    "mp_l2cap_info_type3_hook",
                    "mp_l2cap_get_src_handler",
                    "mp_l2cap_get_sink_handler",
                    "mp_l2cap_get_remote_cid",
                    "mp_l2cap_get_channel_mtu",
                    "mp_link_key_lookup_hook",
                ),
                True,
            ),
            (
                0x0806CA98,
                (
                    "mp_aacp_send_0031_hook",
                    "mp_aacp_rx_hook",
                    "mp_ble_adv_encrypt_hook",
                ),
                False,
            ),
        ),
        h1_extfeat_addr=0x0806C70B,
        h2_infotype3_addr=0x0806C402,
        h3_src_hdlr_addr=0x0806CA87,
        h4_sink_hdlr_addr=0x0806CB6F,
        h5_rem_cid_addr=0x0806CF3F,
        h6_mtu_addr=0x0806D04F,
        h7_aacp_tx_addr=0x080A44AD,
        h7_aacp_tx_orig_target=0x080A4374,
        h8_aacp_rx_addr=0x080A4A13,
        h8_aacp_rx_end=0x080A4A29,
        h8_aacp_rx_asm=(
            "l8ui   a12, a2, 26\n"
            "addi.n a12, a12, 1\n"
            "s8i    a12, a2, 26\n"
            "mov.n  a10, a2\n"
            "mov.n  a11, a3\n"
            "mov.n  a12, a5\n"
            "call8  0x{relay:08x}\n"
            "bnez   a10, 0x080a4d65\n"
            "nop.n\n"
        ),
        h9_lk_lookup_addr=0x0806376C,
        h9_lk_lookup_orig_target=0x080651B0,
        h10_ble_adv_addr=0x080A52A6,
        h10_ble_adv_orig_target=0x0807489C,
    ),
}


def require(cond: bool, msg: str) -> None:
    if not cond:
        raise AssertionError(msg)


def find_xtensa_toolchain() -> dict[str, str]:
    candidates = []
    if env_dir := os.environ.get("XTENSA_TOOLCHAIN"):
        candidates.append(Path(env_dir))
    if gcc := shutil.which("xtensa-esp32-elf-gcc"):
        candidates.append(Path(gcc).parent)
    candidates.append(Path.home() / ".platformio" / "packages" / "toolchain-xtensa-esp32" / "bin")
    for base in candidates:
        gcc_p = base / "xtensa-esp32-elf-gcc"
        if gcc_p.is_file():
            return {
                tool: str(base / f"xtensa-esp32-elf-{tool}")
                for tool in ("gcc", "as", "ld", "objcopy", "objdump", "readelf")
            }
    raise RuntimeError(
        "xtensa-esp32-elf toolchain not found. Set XTENSA_TOOLCHAIN or install via PlatformIO."
    )


def crc16_ccitt(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if (crc & 0x8000) else (crc << 1) & 0xFFFF
    return crc


def nvkey_checksum(key: int, payload: bytes) -> int:
    return ((key & 0xFF) + ((key >> 8) & 0xFF) + sum(payload)) & 0xFF


def parse_packed_nvkey_sectors(nv: bytes) -> list[tuple[int, list[tuple[int, bytes]]]]:
    require(len(nv) % 4096 == 0, "NVKEY partition not 4 KB aligned")
    sectors: list[tuple[int, list[tuple[int, bytes]]]] = []
    for s in range(0, len(nv), 4096):
        sec = nv[s : s + 4096]
        tag = sec[0]
        if tag == 0xFF:
            require(all(b == 0xFF for b in sec), f"Non-FF byte in empty NVKEY sector {s // 4096}")
            sectors.append((tag, []))
            continue
        require(tag == 0x3F, f"Unexpected NVKEY sector tag {tag:#x} in sector {s // 4096}")
        pos = 1
        recs: list[tuple[int, bytes]] = []
        while pos < 4096 and sec[pos] != 0xFF:
            status = sec[pos]
            require(status == 0x0F, f"Unexpected NVKEY status {status:#x} at sec {s // 4096} pos {pos:#x}")
            length, key = struct.unpack_from("<HH", sec, pos + 1)
            pay_off = (pos + 5 + 3) & ~3
            require(all(b == 0xFF for b in sec[pos + 5 : pay_off]), f"Non-FF pad in sec {s // 4096}")
            require(pay_off + length + 1 <= 4096, f"NVKEY record overflow in sec {s // 4096}")
            payload = sec[pay_off : pay_off + length]
            crc = sec[pay_off + length]
            calc = nvkey_checksum(key, payload)
            require(crc == calc, f"Bad NVKEY checksum for {key:#06x}: got {crc:#x}, expected {calc:#x}")
            recs.append((key, payload))
            pos = pay_off + length + 1
        require(all(b == 0xFF for b in sec[pos:]), f"Trailing non-FF in NVKEY sec {s // 4096}")
        sectors.append((tag, recs))
    return sectors


def serialize_packed_nvkey_sector(tag: int, recs: list[tuple[int, bytes]]) -> tuple[bytes, list[tuple[int, bytes]]]:
    if tag == 0xFF:
        require(not recs, "Cannot place records into 0xFF swap sector")
        return b"\xff" * 4096, []
    out = bytearray(b"\xff" * 4096)
    out[0] = tag
    cur = 1
    overflow: list[tuple[int, bytes]] = []
    for idx, (key, payload) in enumerate(recs):
        pay_off = (cur + 5 + 3) & ~3
        end = pay_off + len(payload) + 1
        if end > 4095:
            overflow = recs[idx:]
            break
        out[cur] = 0x0F
        struct.pack_into("<HH", out, cur + 1, len(payload), key)
        out[pay_off : pay_off + len(payload)] = payload
        out[pay_off + len(payload)] = nvkey_checksum(key, payload)
        cur = end
    return bytes(out), overflow


def patch_packed_nvkey_names(nv: bytes, old_name: bytes, new_name: bytes) -> tuple[bytes, set[int]]:
    sectors = parse_packed_nvkey_sectors(nv)
    changed_keys: set[int] = set()
    updated_sectors: list[tuple[int, list[tuple[int, bytes]]]] = []

    ad_old = bytes([len(old_name) + 1, 0x09]) + old_name
    ad_new = bytes([len(new_name) + 1, 0x09]) + new_name

    for tag, recs in sectors:
        new_recs: list[tuple[int, bytes]] = []
        for key, payload in recs:
            new_pay = payload
            if key in (0xF202, 0x3901) and payload == old_name:
                new_pay = new_name
                changed_keys.add(key)
            elif key == 0x3900 and ad_old in payload:
                new_pay = payload.replace(ad_old, ad_new, 1)
                require(len(new_pay) <= 31, f"BLE ADV 0x3900 exceeds 31 bytes: {len(new_pay)}")
                changed_keys.add(key)
            new_recs.append((key, new_pay))
        updated_sectors.append((tag, new_recs))

    require(changed_keys == {0xF202, 0x3900, 0x3901}, f"Unexpected patched NVKEY set: {changed_keys}")

    last_populated = max(i for i, (tag, recs) in enumerate(updated_sectors) if tag == 0x3F and recs)
    out = bytearray()
    pending_overflow: list[tuple[int, bytes]] = []
    for idx, (tag, recs) in enumerate(updated_sectors):
        if idx == last_populated and pending_overflow:
            recs = recs + pending_overflow
            pending_overflow = []
        sec_bytes, ov = serialize_packed_nvkey_sector(tag, recs)
        if ov:
            require(idx < last_populated, f"NVKEY sector {idx} overflowed with no spare room")
            pending_overflow.extend(ov)
        out.extend(sec_bytes)
    require(not pending_overflow, f"Unplaced NVKEY overflow records: {len(pending_overflow)}")

    result = bytes(out)
    require(len(result) == len(nv), "NVKEY partition size changed")
    orig_map = {k: v for _t, rs in sectors for k, v in rs}
    new_map = {k: v for _t, rs in parse_packed_nvkey_sectors(result) for k, v in rs}
    require(set(orig_map.keys()) == set(new_map.keys()), "NVKEY key set changed during repack")
    for k in orig_map:
        if k not in changed_keys:
            require(orig_map[k] == new_map[k], f"Unintended NVKEY modification on {k:#06x}")
    return result, changed_keys


def patch_rodata_name(mover1: bytearray, old_name: bytes, new_name: bytes, expected_hits: int) -> list[tuple[int, int]]:
    """Patch NUL-padded default Bluetooth name table entries in mover[1] without shifting bytes."""
    needle = old_name + b"\x00"
    patched_ranges: list[tuple[int, int]] = []
    start = 0
    slot_len = max(len(old_name), len(new_name)) + 1
    while True:
        pos = mover1.find(old_name, start)
        if pos == -1:
            break
        start = pos + 1
        if mover1[pos : pos + len(needle)] == needle and all(
            b == 0 for b in mover1[pos + len(old_name) : pos + slot_len]
        ):
            mover1[pos : pos + slot_len] = new_name.ljust(slot_len, b"\x00")
            patched_ranges.append((CODE_BASE + pos, CODE_BASE + pos + slot_len))
    require(
        len(patched_ranges) == expected_hits,
        f"Expected {expected_hits} rodata hits for {old_name!r}, got {len(patched_ranges)}",
    )
    return patched_ranges


def ensure_stock_file(stock_dir: Path, spec: TargetSpec) -> Path:
    p = stock_dir / spec.stock_filename
    if not p.exists():
        p.parent.mkdir(parents=True, exist_ok=True)
        print(f"Downloading {spec.stock_filename}...")
        urllib.request.urlretrieve(spec.stock_url, p)
    actual_sha = hashlib.sha256(p.read_bytes()).hexdigest()
    require(
        actual_sha == spec.stock_sha256,
        f"Stock SHA-256 mismatch for {spec.stock_filename}: {actual_sha} != {spec.stock_sha256}",
    )
    return p


def compile_mp_module(tc: dict[str, str], spec: TargetSpec, workdir: Path) -> tuple[Path, bytes, dict[str, int]]:
    c_src = SCRIPT_DIR / "magicpairing_xtensa.c"
    ld_script = SCRIPT_DIR / "ab1561m_mp.ld"
    obj_p = workdir / f"mp_{spec.key}.o"
    elf_p = workdir / f"mp_{spec.key}.elf"
    bin_p = workdir / f"mp_{spec.key}.bin"

    subprocess.run(
        [tc["gcc"], *CFLAGS, f"-D{spec.macro}=1", "-c", str(c_src), "-o", str(obj_p)],
        check=True,
    )
    subprocess.run(
        [
            tc["ld"],
            "-nostdlib",
            f"--defsym=__mp_vma=0x{spec.mp_vma:x}",
            "-T",
            str(ld_script),
            "-o",
            str(elf_p),
            str(obj_p),
        ],
        check=True,
    )
    subprocess.run([tc["objcopy"], "-O", "binary", str(elf_p), str(bin_p)], check=True)

    # Verify zero unresolved relocations & zero undefined symbols
    rel_out = subprocess.check_output([tc["readelf"], "-r", str(elf_p)], text=True)
    require("There are no relocations in this file." in rel_out, f"Unexpected relocations in {elf_p}:\n{rel_out}")

    sym_out = subprocess.check_output([tc["readelf"], "-Ws", str(elf_p)], text=True)
    syms: dict[str, int] = {}
    for line in sym_out.splitlines():
        parts = line.split()
        if len(parts) >= 8:
            if parts[6] == "UND" and parts[3] != "NOTYPE":
                raise AssertionError(f"Undefined symbol in {elf_p}: {line}")
            if parts[3] == "FUNC" and parts[4] == "GLOBAL":
                syms[parts[7]] = int(parts[1], 16)

    mp_bin = bin_p.read_bytes()
    require(0 < len(mp_bin) <= MP_EXPAND, f"MP binary {len(mp_bin)} B exceeds {MP_EXPAND} B")
    return elf_p, mp_bin, syms


def assemble_at(tc: dict[str, str], asm_text: str, vma: int, label: str, workdir: Path) -> bytes:
    s_path = workdir / f"_asm_{label}.S"
    o_path = workdir / f"_asm_{label}.o"
    e_path = workdir / f"_asm_{label}.elf"
    b_path = workdir / f"_asm_{label}.bin"
    base4 = vma & ~3
    pad = vma - base4
    lines = [".text", ".begin no-transform"]
    if pad:
        lines.append(f".space {pad}, 0")
    lines += [".global _start_lbl", "_start_lbl:", asm_text, ".global _end_lbl", "_end_lbl:", ".end no-transform"]
    s_path.write_text("\n".join(lines) + "\n")
    subprocess.run([tc["as"], "--text-section-literals", "-o", str(o_path), str(s_path)], check=True)
    subprocess.run(
        [tc["ld"], "-e", "0", "-Ttext", f"0x{base4:x}", "-nostdlib", "-o", str(e_path), str(o_path)],
        check=True,
    )
    subprocess.run([tc["objcopy"], "-O", "binary", str(e_path), str(b_path)], check=True)
    sym_out = subprocess.check_output([tc["readelf"], "-Ws", str(e_path)], text=True)
    s_vma = e_vma = None
    for line in sym_out.splitlines():
        p = line.split()
        if len(p) >= 8:
            if p[7] == "_start_lbl":
                s_vma = int(p[1], 16)
            elif p[7] == "_end_lbl":
                e_vma = int(p[1], 16)
    raw = b_path.read_bytes()
    require(s_vma == vma and e_vma is not None and e_vma >= s_vma, f"VMA mismatch for {label}")
    return raw[pad : pad + (e_vma - s_vma)]


def encode_call8(pc: int, target: int) -> bytes:
    require((target & 3) == 0, f"call8 target 0x{target:x} not 4-byte aligned")
    diff = target - ((pc & ~3) + 4)
    require((diff & 3) == 0, "call8 diff not word aligned")
    imm18 = diff >> 2
    require(-(1 << 17) <= imm18 < (1 << 17), f"call8 out of range: 0x{pc:x} -> 0x{target:x}")
    word = ((imm18 & 0x3FFFF) << 6) | 0x25
    return bytes([word & 0xFF, (word >> 8) & 0xFF, (word >> 16) & 0xFF])


def parse_stock_fota(pkg: bytes) -> tuple[dict[int, tuple[int, int]], list[list[int]], bytes]:
    require(hashlib.sha256(pkg[0x100:]).digest() == pkg[:32], "Stock FOTA outer SHA-256 mismatch")
    pos = 0x100
    tlvs: dict[int, tuple[int, int]] = {}
    movers: list[list[int]] = []
    while pos + 4 <= 0x1000:
        t, ln = struct.unpack_from("<HH", pkg, pos)
        if t in (0, 0xFFFF):
            break
        tlvs[t] = (pos + 4, ln)
        if t == 0x0012:
            cnt, = struct.unpack_from("<I", pkg, pos + 4)
            for i in range(cnt):
                movers.append(list(struct.unpack_from("<III", pkg, pos + 8 + i * 12)))
        pos += 4 + ln
    require(len(movers) == 3, f"Expected 3 movers, got {len(movers)}")
    raw = lzma.decompress(pkg[0x1000:], format=lzma.FORMAT_ALONE)
    return tlvs, movers, raw


def build_target(
    tc: dict[str, str],
    spec: TargetSpec,
    stock_dir: Path,
    out_dir: Path,
) -> dict[str, object]:
    stock_path = ensure_stock_file(stock_dir, spec)
    pkg = stock_path.read_bytes()
    tlvs, movers, raw_stock = parse_stock_fota(pkg)

    m0 = bytearray(raw_stock[movers[0][0] - 0x1000 : movers[0][0] - 0x1000 + movers[0][1]])
    m1_stock = raw_stock[movers[1][0] - 0x1000 : movers[1][0] - 0x1000 + movers[1][1]]
    m2_stock = raw_stock[movers[2][0] - 0x1000 : movers[2][0] - 0x1000 + movers[2][1]]

    with tempfile.TemporaryDirectory(prefix=f"ab1561m_{spec.key}_") as td:
        workdir = Path(td)
        _elf_p, mp_bin, syms = compile_mp_module(tc, spec, workdir)

        # 1. Expand mover[1] by +8 KB and place compiled MagicPairing module
        m1 = bytearray(m1_stock) + bytearray([0xFF] * MP_EXPAND)
        mp_off = spec.mp_flash - CODE_BASE
        require(mp_off == len(m1_stock), f"MP flash base 0x{spec.mp_flash:x} != end of mover[1] 0x{CODE_BASE+len(m1_stock):x}")
        m1[mp_off : mp_off + len(mp_bin)] = mp_bin

        # 2. Patch mover[1] same-length rodata default name (H230: 1 hit, H20: 0 hits)
        rodata_ranges = patch_rodata_name(m1, OLD_NAME, NEW_NAME, expected_hits=spec.expected_rodata_hits)

        # 3. Patch mover[2] packed NVKEYs {0xF202, 0x3900, 0x3901} -> "AirPods Max"
        m2, changed_nvkeys = patch_packed_nvkey_names(m2_stock, OLD_NAME, NEW_NAME)
        require(changed_nvkeys == {0xF202, 0x3900, 0x3901}, f"Unexpected NVKEY changes: {changed_nvkeys}")

        # 4. Update mover[0] Partition Table id=0x02 size & trailer (CRC16-CCITT on H230, 0x55AA on H20)
        pid, _ptype, paddr, psize = struct.unpack_from("<BBII", m0, 3 + 10)
        require(
            pid == 0x02 and paddr == CODE_BASE and psize == spec.pt_orig_size,
            f"Unexpected PT[1]: id={pid:#x} addr={paddr:#x} size={psize:#x}",
        )
        new_psize = (mp_off + len(mp_bin) + 3) & ~3
        struct.pack_into("<I", m0, 3 + 10 + 6, new_psize)
        if spec.pt_trailer_mode == "crc16":
            new_crc = crc16_ccitt(bytes(m0[:0x3F]))
            struct.pack_into("<H", m0, 0x3F, new_crc)
        elif spec.pt_trailer_mode == "aa55":
            require(m0[0x3F:0x41] == b"\xaa\x55", f"Expected legacy 0x55AA trailer, got {m0[0x3F:0x41].hex()}")
        else:
            raise ValueError(f"Unknown pt_trailer_mode: {spec.pt_trailer_mode}")

        patch_ranges: list[tuple[int, int, str]] = [
            (s, e, "mover[1] rodata default name -> AirPods Max") for s, e in rodata_ranges
        ]

        def apply_patch(addr: int, new_bytes: bytes, expected_old: bytes | None, desc: str) -> None:
            off = addr - CODE_BASE
            actual = bytes(m1[off : off + len(new_bytes)])
            if expected_old is not None:
                require(
                    actual == expected_old,
                    f"Patch mismatch at 0x{addr:08x} ({desc}): expected {expected_old.hex()}, got {actual.hex()}",
                )
            m1[off : off + len(new_bytes)] = new_bytes
            patch_ranges.append((addr, addr + len(new_bytes), desc))

        # 5. Stage-1 loader .bss start shift (boot-zeros 48 B DRAM anchor)
        apply_patch(
            spec.bss_patch_addr,
            struct.pack("<I", spec.bss_new_val),
            struct.pack("<I", spec.bss_orig_val),
            f"Stage-1 .bss start -> 0x{spec.bss_new_val:08x}",
        )

        # 6. Build 12-byte windowed-ABI relay tables
        relay_entry: dict[str, int] = {}
        for blk_idx, (relay_base, names, is_zero_cave) in enumerate(spec.relay_blocks):
            blob = bytearray()
            for idx, name in enumerate(names):
                base = relay_base + idx * 12
                tgt = syms[name]
                entry_pc = base + 4
                asm = f".word 0x{tgt:08x}\nl32r a9, 0x{base:08x}\njx a9\nnop.n\n"
                chunk = assemble_at(tc, asm, base, f"relay_{blk_idx}_{idx}", workdir)
                require(len(chunk) == 12, f"Relay {name} len={len(chunk)}")
                blob.extend(chunk)
                relay_entry[name] = entry_pc
            expected = bytes([0x00] * len(blob)) if is_zero_cave else None
            apply_patch(relay_base, bytes(blob), expected, f"Relay block {blk_idx} ({len(names)} x 12B)")

        # 7. Apply all 10 Xtensa hooks
        # Hook 1: L2CAP InfoType 0x0002 Extended Features (0x200 -> 0x280, Fixed Channels bit 7)
        apply_patch(
            spec.h1_extfeat_addr,
            assemble_at(tc, "movi a12, 0x280", spec.h1_extfeat_addr, "h1", workdir),
            bytes.fromhex("c2a200"),
            "Hook 1: L2CAP InfoType 2 ExtFeatures 0x200 -> 0x280",
        )

        # Hook 2: L2CAP InfoType 0x0003 Fixed Channels at unified merge point (15 B)
        h2 = assemble_at(
            tc,
            f"mov.n  a11, a1\n"
            f"mov.n  a12, a6\n"
            f"mov.n  a13, a3\n"
            f"call8  0x{relay_entry['mp_l2cap_info_type3_hook']:08x}\n"
            f"mov.n  a6, a10\n"
            f"addi.n a11, a6, 8\n"
            f"mov.n  a10, a4\n",
            spec.h2_infotype3_addr,
            "h2",
            workdir,
        )
        require(len(h2) == 15, f"h2 len={len(h2)}")
        apply_patch(
            spec.h2_infotype3_addr,
            h2,
            bytes(m1_stock[spec.h2_infotype3_addr - CODE_BASE : spec.h2_infotype3_addr - CODE_BASE + 15]),
            "Hook 2: L2CAP InfoType 3 Fixed Channels bit 48",
        )

        # Hook 3: L2cap_GetSourceHandler (11 B after entry a1, 32)
        h3 = assemble_at(
            tc,
            f"mov.n a10, a2\n"
            f"mov.n a11, a3\n"
            f"call8 0x{relay_entry['mp_l2cap_get_src_handler']:08x}\n"
            f"mov.n a2, a10\n"
            f"retw.n\n",
            spec.h3_src_hdlr_addr,
            "h3",
            workdir,
        )
        require(len(h3) == 11, f"h3 len={len(h3)}")
        apply_patch(
            spec.h3_src_hdlr_addr,
            h3,
            bytes(m1_stock[spec.h3_src_hdlr_addr - CODE_BASE : spec.h3_src_hdlr_addr - CODE_BASE + 11]),
            "Hook 3: L2cap_GetSourceHandler",
        )

        # Hook 4: L2cap_GetSinkHandler (11 B after entry a1, 32)
        h4 = assemble_at(
            tc,
            f"mov.n a10, a2\n"
            f"mov.n a11, a3\n"
            f"call8 0x{relay_entry['mp_l2cap_get_sink_handler']:08x}\n"
            f"mov.n a2, a10\n"
            f"retw.n\n",
            spec.h4_sink_hdlr_addr,
            "h4",
            workdir,
        )
        require(len(h4) == 11, f"h4 len={len(h4)}")
        apply_patch(
            spec.h4_sink_hdlr_addr,
            h4,
            bytes(m1_stock[spec.h4_sink_hdlr_addr - CODE_BASE : spec.h4_sink_hdlr_addr - CODE_BASE + 11]),
            "Hook 4: L2cap_GetSinkHandler",
        )

        # Hook 5: L2cap_GetRemoteCid (9 B after entry a1, 32)
        h5 = assemble_at(
            tc,
            f"mov.n a10, a2\n"
            f"call8 0x{relay_entry['mp_l2cap_get_remote_cid']:08x}\n"
            f"mov.n a2, a10\n"
            f"retw.n\n",
            spec.h5_rem_cid_addr,
            "h5",
            workdir,
        )
        require(len(h5) == 9, f"h5 len={len(h5)}")
        apply_patch(
            spec.h5_rem_cid_addr,
            h5,
            bytes(m1_stock[spec.h5_rem_cid_addr - CODE_BASE : spec.h5_rem_cid_addr - CODE_BASE + 9]),
            "Hook 5: L2cap_GetRemoteCid",
        )

        # Hook 6: L2cap_GetChannelMtu (9 B after entry a1, 32)
        h6 = assemble_at(
            tc,
            f"mov.n a10, a2\n"
            f"call8 0x{relay_entry['mp_l2cap_get_channel_mtu']:08x}\n"
            f"mov.n a2, a10\n"
            f"retw.n\n",
            spec.h6_mtu_addr,
            "h6",
            workdir,
        )
        require(len(h6) == 9, f"h6 len={len(h6)}")
        apply_patch(
            spec.h6_mtu_addr,
            h6,
            bytes(m1_stock[spec.h6_mtu_addr - CODE_BASE : spec.h6_mtu_addr - CODE_BASE + 9]),
            "Hook 6: L2cap_GetChannelMtu",
        )

        # Hook 7: AACP 0x0031 SendKeys TX (3 B call8 replacement)
        apply_patch(
            spec.h7_aacp_tx_addr,
            encode_call8(spec.h7_aacp_tx_addr, relay_entry["mp_aacp_send_0031_hook"]),
            encode_call8(spec.h7_aacp_tx_addr, spec.h7_aacp_tx_orig_target),
            "Hook 7: AACP 0x0031 SendKeys TX",
        )

        # Hook 8: AACP RX 0x0030/0x0031/0x0032
        h8_len = spec.h8_aacp_rx_end - spec.h8_aacp_rx_addr
        h8 = assemble_at(
            tc,
            spec.h8_aacp_rx_asm.format(relay=relay_entry["mp_aacp_rx_hook"]),
            spec.h8_aacp_rx_addr,
            "h8",
            workdir,
        )
        require(len(h8) == h8_len, f"h8 len={len(h8)}, expected {h8_len}")
        apply_patch(
            spec.h8_aacp_rx_addr,
            h8,
            bytes(m1_stock[spec.h8_aacp_rx_addr - CODE_BASE : spec.h8_aacp_rx_end - CODE_BASE]),
            "Hook 8: AACP RX 0x0030/0x0031/0x0032",
        )

        # Hook 9: BR/EDR Link Key Lookup (3 B call8 replacement)
        apply_patch(
            spec.h9_lk_lookup_addr,
            encode_call8(spec.h9_lk_lookup_addr, relay_entry["mp_link_key_lookup_hook"]),
            encode_call8(spec.h9_lk_lookup_addr, spec.h9_lk_lookup_orig_target),
            "Hook 9: BR/EDR Link Key Lookup",
        )

        # Hook 10: Apple BLE ADV Encrypt + Periodic RPA Rotation + Boot Lazy-Init (3 B call8 replacement)
        apply_patch(
            spec.h10_ble_adv_addr,
            encode_call8(spec.h10_ble_adv_addr, relay_entry["mp_ble_adv_encrypt_hook"]),
            encode_call8(spec.h10_ble_adv_addr, spec.h10_ble_adv_orig_target),
            "Hook 10: BLE ADV Encrypt + RPA",
        )

        # 8. Compress with stock LZMA1 params (lc=3, lp=0, pb=2, dict=0x4000)
        new_raw = bytes(m0) + bytes(m1) + bytes(m2)
        lzma_body = lzma.compress(
            new_raw,
            format=lzma.FORMAT_RAW,
            filters=[{"id": lzma.FILTER_LZMA1, "lc": 3, "lp": 0, "pb": 2, "dict_size": 0x4000}],
        )
        lzma_stream = struct.pack("<BIQ", 0x5D, 0x4000, len(new_raw)) + lzma_body

        # 9. Rebuild FOTA 4 KB header page (TLVs 0x0011, 0x0012, 0x0013, 0x0014 + outer SHA-256)
        hdr = bytearray(pkg[:0x1000])
        v11_off, v11_len = tlvs[0x0011]
        require(v11_len >= 10, "Short TLV 0x0011")
        struct.pack_into("<BBII", hdr, v11_off, 1, 1, 0x1000, len(lzma_stream))

        v12_off, _v12_len = tlvs[0x0012]
        new_movers = [
            (movers[0][0], len(m0), movers[0][2]),
            (movers[1][0], len(m1), movers[1][2]),
            (movers[2][0] + MP_EXPAND, len(m2), movers[2][2]),
        ]
        for i, (so, ln, da) in enumerate(new_movers):
            struct.pack_into("<III", hdr, v12_off + 4 + i * 12, so, ln, da)

        v13_off, v13_len = tlvs[0x0013]
        require(
            len(spec.version_tag) + 1 <= v13_len,
            f"Version tag too long for TLV 0x0013 ({len(spec.version_tag)+1} > {v13_len})",
        )
        hdr[v13_off : v13_off + v13_len] = (spec.version_tag + b"\x00").ljust(v13_len, b"\xff")

        v14_off, v14_len = tlvs[0x0014]
        require(v14_len == 4 + 32 * 3, "Unexpected TLV 0x0014 length")
        for i, chunk in enumerate((m0, m1, m2)):
            hdr[v14_off + 4 + i * 32 : v14_off + 4 + (i + 1) * 32] = hashlib.sha256(chunk).digest()

        outer_sha = hashlib.sha256(bytes(hdr[0x100:]) + lzma_stream).digest()
        hdr[0:32] = outer_sha

        out_pkg = bytes(hdr) + lzma_stream
        out_dir.mkdir(parents=True, exist_ok=True)
        out_path = out_dir / spec.out_filename
        out_path.write_bytes(out_pkg)

        return {
            "target": spec.key,
            "file": out_path.name,
            "size": len(out_pkg),
            "mp_size": len(mp_bin),
            "header_sha256": outer_sha.hex(),
            "file_sha256": hashlib.sha256(out_pkg).hexdigest(),
            "version": spec.version_tag.decode("ascii"),
            "pt_size_hex": f"0x{new_psize:06x}",
            "patch_ranges": patch_ranges,
            "relay_entry": relay_entry,
        }


def main() -> None:
    parser = argparse.ArgumentParser(description="Build AB1561M iCloud Connect beta FOTA binaries.")
    parser.add_argument("--stock-dir", type=Path, default=DEFAULT_STOCK_DIR)
    parser.add_argument("--out-dir", type=Path, default=DEFAULT_OUT_DIR)
    parser.add_argument("--target", choices=list(TARGETS.keys()), action="append", help="Build specific target(s)")
    args = parser.parse_args()

    tc = find_xtensa_toolchain()
    selected = args.target or list(TARGETS.keys())
    for key in selected:
        info = build_target(tc, TARGETS[key], args.stock_dir, args.out_dir)
        print(
            f"[BUILT] {info['file']}  size={info['size']:,} B  mp={info['mp_size']:,} B  "
            f"ver={info['version']}  hdr_sha256={info['header_sha256']}"
        )


if __name__ == "__main__":
    main()
