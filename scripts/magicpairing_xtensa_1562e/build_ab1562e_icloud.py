#!/usr/bin/env python3
"""Build Track 3: Airoha AB1562E & AB1563E Dual-Bud Apple iCloud Connect (MagicPairing CID 0x0030)
+ 48 kHz AirPods Chimes + Default Name Fix ("AirPods") FOTA packages.

Targets (8 dual L+R FOTA packages):
  - S62  — AirPods 4 V2 TB       (AB1563E, V31.6.62.15,   L+R)
  - S65  — AirPods 4 V2 TB       (AB1562E, V31.6.65.6,    L+R)
  - S45  — AirPods Gen 3 V1E TB  (AB1562E, V31.6.45.153,  L+R)
  - S235 — AirPods Gen 2 V3E TB  (AB1562E, V31.6.235.138, L+R)

Usage:
  python3 scripts/magicpairing_xtensa_1562e/build_ab1562e_icloud.py
"""
from __future__ import annotations

import argparse
import hashlib
import json
import lzma
import os
import struct
import subprocess
import sys
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
SCRIPTS_ROOT = SCRIPT_DIR.parent
REPO_ROOT = SCRIPTS_ROOT.parent
sys.path.insert(0, str(SCRIPTS_ROOT))

import build_max_chimes as bmc  # noqa: E402

TOOLCHAIN = Path(os.path.expanduser("~/.platformio/packages/toolchain-xtensa-esp32/bin"))
GCC = str(TOOLCHAIN / "xtensa-esp32-elf-gcc")
AS = str(TOOLCHAIN / "xtensa-esp32-elf-as")
LD = str(TOOLCHAIN / "xtensa-esp32-elf-ld")
OBJCOPY = str(TOOLCHAIN / "xtensa-esp32-elf-objcopy")
READELF = str(TOOLCHAIN / "xtensa-esp32-elf-readelf")

CODE_BASE = 0x08015000
RELAY_BASE = 0x080151C0  # Inside 589B boot-stub zero padding (0x080151B4..0x08015401)
MP_EXPAND = 0x2000       # +8 KB (+2 flash pages) into >220 KB unused gap before 0x19B000
SYSRAM_BSS_OLD = 0x0420C750
SYSRAM_BSS_NEW = 0x0420C760  # Auto-zeros 16B mp_anchor_t at 0x0420C750..0x0420C75F on boot

LOW_RELAY_NAMES = [
    "mp_aacp_send_0031_hook",
    "mp_aacp_rx_hook",
]
HIGH_RELAY_A_NAMES = [
    "mp_l2cap_sink_flush_hook",
    "mp_l2cap_rx_deliver_hook",
    "mp_l2cap_get_src_handler",
    "mp_l2cap_get_sink_handler",
    "mp_l2cap_get_remote_cid",
]
HIGH_RELAY_B_NAMES = [
    "mp_l2cap_get_channel_mtu",
    "mp_l2cap_get_local_cid",
    "mp_link_key_lookup_hook",
    "mp_aws_rx_hook",
]
RELAY_NAMES = LOW_RELAY_NAMES + HIGH_RELAY_A_NAMES + HIGH_RELAY_B_NAMES

# Verified target hook maps (identical L/R mover[1] across all 4 models, SDK 0a7f931a)
MODEL_CONFIGS: dict[str, dict] = {
    "S62": {
        "chip": "AB1563E",
        "define": "TARGET_S62",
        "old_name": b"cc pro",
        "new_name": b"AirPods",
        "mp_flash": 0x0815F000,
        "sysram_bss_end_lits": [0x0801DD5C, 0x08124408],
        "orig_l2cap_sink_flush": 0x080C3CF8,
        "l2cap_sink_flush_lit": 0x080C450C,
        "l2cap_sink_flush_call": 0x080C5036,
        "orig_l2cap_rx_deliver": 0x080C41BC,
        "hook_rx_deliv_call_pcs": [0x080C473F, 0x080C48B4],
        "l2cap_get_src_hdlr": 0x0809ED9C,
        "l2cap_get_snk_hdlr": 0x0809EE10,
        "l2cap_get_rem_cid": 0x0809F220,
        "l2cap_get_ch_mtu": 0x0809ED64,
        "l2cap_get_loc_cid": 0x0809F1C8,
        "newton_send_aacp": 0x08030344,
        "hook_aacp31_call_pc": 0x08030656,
        "hook_aacp_rx_pc": 0x08030C04,
        "aacp_rx_drop_target": 0x08030C63,
        "orig_lk_lookup": 0x08098850,
        "hook_lk_call_pc": 0x08096D98,
        "orig_ble_encrypt_req": 0x080A6A14,
        "hook_ble_enc_lit": 0x0803161C,
        "orig_aws_name_rx": 0x080D3E48,
        "hook_aws_rx_call_pc": 0x080D8603,
        "sides": [
            (
                "L",
                "audit/S62_AB1563E_S62_cc pro_AB1563E_ENC_V31.6.62.15_left_FotaPackage.bin",
                "S62_V31.6.62.15_icloud_beta_L_fota.bin",
                b"V31.6.62.15.ULTRA_ICLOUD_L",
            ),
            (
                "R",
                "audit/S62_AB1563E_S62_cc pro_AB1563E_ENC_V31.6.62.15_right_FotaPackage.bin",
                "S62_V31.6.62.15_icloud_beta_R_fota.bin",
                b"V31.6.62.15.ULTRA_ICLOUD_R",
            ),
        ],
    },
    "S65": {
        "chip": "AB1562E",
        "define": "TARGET_S65",
        "old_name": b"cc ultra",
        "new_name": b"AirPods",
        "mp_flash": 0x08164000,
        "sysram_bss_end_lits": [0x080206CC, 0x081296E8],
        "orig_l2cap_sink_flush": 0x080C5D28,
        "l2cap_sink_flush_lit": 0x080C653C,
        "l2cap_sink_flush_call": 0x080C7066,
        "orig_l2cap_rx_deliver": 0x080C61EC,
        "hook_rx_deliv_call_pcs": [0x080C676F, 0x080C68E4],
        "l2cap_get_src_hdlr": 0x080A0F74,
        "l2cap_get_snk_hdlr": 0x080A0FE8,
        "l2cap_get_rem_cid": 0x080A13F8,
        "l2cap_get_ch_mtu": 0x080A0F3C,
        "l2cap_get_loc_cid": 0x080A13A0,
        "newton_send_aacp": 0x080321BC,
        "hook_aacp31_call_pc": 0x0803258A,
        "hook_aacp_rx_pc": 0x0803368B,
        "aacp_rx_drop_target": 0x08033716,
        "orig_lk_lookup": 0x0809AA28,
        "hook_lk_call_pc": 0x08098F70,
        "orig_ble_encrypt_req": 0x080A8BEC,
        "hook_ble_enc_lit": 0x08033ED4,
        "orig_aws_name_rx": 0x080D5E78,
        "hook_aws_rx_call_pc": 0x080DA633,
        "sides": [
            (
                "L",
                "audit/S65_AB1562E_S65_cc ultra_AB1562E_ENC_V31.6.65.6_left_FotaPackage.bin",
                "S65_V31.6.65.6_icloud_beta_L_fota.bin",
                b"V31.6.65.6.ULTRA_ICLOUD_L",
            ),
            (
                "R",
                "audit/S65_AB1562E_S65_cc ultra_AB1562E_ENC_V31.6.65.6_right_FotaPackage.bin",
                "S65_V31.6.65.6_icloud_beta_R_fota.bin",
                b"V31.6.65.6.ULTRA_ICLOUD_R",
            ),
        ],
    },
    "S45": {
        "chip": "AB1562E",
        "define": "TARGET_S45",
        "old_name": b"cc ultra",
        "new_name": b"AirPods",
        "mp_flash": 0x08163000,
        "sysram_bss_end_lits": [0x08020944, 0x081295E8],
        "orig_l2cap_sink_flush": 0x080C6460,
        "l2cap_sink_flush_lit": 0x080C6C74,
        "l2cap_sink_flush_call": 0x080C779E,
        "orig_l2cap_rx_deliver": 0x080C6924,
        "hook_rx_deliv_call_pcs": [0x080C6EA7, 0x080C701C],
        "l2cap_get_src_hdlr": 0x080A12F4,
        "l2cap_get_snk_hdlr": 0x080A1368,
        "l2cap_get_rem_cid": 0x080A1778,
        "l2cap_get_ch_mtu": 0x080A12BC,
        "l2cap_get_loc_cid": 0x080A1720,
        "newton_send_aacp": 0x080333EC,
        "hook_aacp31_call_pc": 0x080336A6,
        "hook_aacp_rx_pc": 0x08033C4C,
        "aacp_rx_drop_target": 0x08033CAB,
        "orig_lk_lookup": 0x0809ADA8,
        "hook_lk_call_pc": 0x080992F0,
        "orig_ble_encrypt_req": 0x080A8F6C,
        "hook_ble_enc_lit": 0x0803458C,
        "orig_aws_name_rx": 0x080D6610,
        "hook_aws_rx_call_pc": 0x080DADCB,
        "sides": [
            (
                "L",
                "audit/S45_AB1562E_S45_cc ultra_AB1562E_ENC_V31.6.45.153_left_FotaPackage.bin",
                "S45_V31.6.45.153_icloud_beta_L_fota.bin",
                b"V31.6.45.153.ULTRA_ICLOUD_L",
            ),
            (
                "R",
                "audit/S45_AB1562E_S45_cc ultra_AB1562E_ENC_V31.6.45.153_right_FotaPackage.bin",
                "S45_V31.6.45.153_icloud_beta_R_fota.bin",
                b"V31.6.45.153.ULTRA_ICLOUD_R",
            ),
        ],
    },
    "S235": {
        "chip": "AB1562E",
        "define": "TARGET_S235",
        "old_name": b"cc ultra",
        "new_name": b"AirPods",
        "mp_flash": 0x0815C000,
        "sysram_bss_end_lits": [0x0801DE1C, 0x08122BE8],
        "orig_l2cap_sink_flush": 0x080C2878,
        "l2cap_sink_flush_lit": 0x080C308C,
        "l2cap_sink_flush_call": 0x080C3BB6,
        "orig_l2cap_rx_deliver": 0x080C2D3C,
        "hook_rx_deliv_call_pcs": [0x080C32BF, 0x080C3434],
        "l2cap_get_src_hdlr": 0x0809D77C,
        "l2cap_get_snk_hdlr": 0x0809D7F0,
        "l2cap_get_rem_cid": 0x0809DC00,
        "l2cap_get_ch_mtu": 0x0809D744,
        "l2cap_get_loc_cid": 0x0809DBA8,
        "newton_send_aacp": 0x080301E4,
        "hook_aacp31_call_pc": 0x0803049E,
        "hook_aacp_rx_pc": 0x08030B16,
        "aacp_rx_drop_target": 0x08030F01,
        "orig_lk_lookup": 0x08097230,
        "hook_lk_call_pc": 0x08095778,
        "orig_ble_encrypt_req": 0x080A53F4,
        "hook_ble_enc_lit": 0x0803132C,
        "orig_aws_name_rx": 0x080D2A20,
        "hook_aws_rx_call_pc": 0x080D71DB,
        "sides": [
            (
                "L",
                "audit/S235_AB1562E_S235_cc ultra_AB1562E_ENC_V31.6.235.138_left_FotaPackage.bin",
                "S235_V31.6.235.138_icloud_beta_L_fota.bin",
                # TLV 0x0013 is fixed 28 bytes (max 27 ASCII + NUL); omit 1 underscore to fit 28B exact.
                b"V31.6.235.138.ULTRAICLOUD_L",
            ),
            (
                "R",
                "audit/S235_AB1562E_S235_cc ultra_AB1562E_ENC_V31.6.235.138_right_FotaPackage.bin",
                "S235_V31.6.235.138_icloud_beta_R_fota.bin",
                b"V31.6.235.138.ULTRAICLOUD_R",
            ),
        ],
    },
}


def crc16_ccitt(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if (crc & 0x8000) else (crc << 1) & 0xFFFF
    return crc


def get_elf_symbols(elf_path: Path) -> dict[str, int]:
    out = subprocess.check_output([READELF, "-Ws", str(elf_path)], text=True)
    syms: dict[str, int] = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) >= 8 and parts[3] == "FUNC" and parts[4] == "GLOBAL":
            syms[parts[7]] = int(parts[1], 16)
    return syms


def encode_call8(pc: int, target: int) -> bytes:
    assert (target & 3) == 0, f"call8 target 0x{target:x} must be 4-byte aligned"
    diff = target - ((pc & ~3) + 4)
    assert (diff & 3) == 0
    imm18 = diff >> 2
    assert -(1 << 17) <= imm18 < (1 << 17), f"call8 out of range: 0x{pc:x} -> 0x{target:x}"
    word = ((imm18 & 0x3FFFF) << 6) | 0x25
    return bytes([word & 0xFF, (word >> 8) & 0xFF, (word >> 16) & 0xFF])


def assemble_at(asm_text: str, vma: int, work_dir: Path, label: str) -> bytes:
    s_path = work_dir / f"_asm_{label}.S"
    o_path = work_dir / f"_asm_{label}.o"
    e_path = work_dir / f"_asm_{label}.elf"
    b_path = work_dir / f"_asm_{label}.bin"
    base4 = vma & ~3
    pad = vma - base4
    lines = [".text", ".begin no-transform"]
    if pad:
        lines.append(f".space {pad}, 0")
    lines.append(".global _start_lbl")
    lines.append("_start_lbl:")
    lines.append(asm_text)
    lines.append(".global _end_lbl")
    lines.append("_end_lbl:")
    lines.append(".end no-transform")
    s_path.write_text("\n".join(lines) + "\n")
    subprocess.run([AS, "--text-section-literals", "-o", str(o_path), str(s_path)], check=True)
    subprocess.run([LD, "-e", "0", "-Ttext", f"0x{base4:x}", "-nostdlib", "-o", str(e_path), str(o_path)], check=True)
    subprocess.run([OBJCOPY, "-O", "binary", str(e_path), str(b_path)], check=True)

    sym_out = subprocess.check_output([READELF, "-Ws", str(e_path)], text=True)
    s_vma = e_vma = None
    for line in sym_out.splitlines():
        p = line.split()
        if len(p) >= 8:
            if p[7] == "_start_lbl":
                s_vma = int(p[1], 16)
            elif p[7] == "_end_lbl":
                e_vma = int(p[1], 16)
    raw = b_path.read_bytes()
    assert s_vma == vma and e_vma is not None and e_vma >= s_vma, (
        f"vma mismatch ({label}): want 0x{vma:x}, got 0x{s_vma:x}..0x{e_vma:x}"
    )
    return raw[pad : pad + (e_vma - s_vma)]


def compile_mp_module(model: str, cfg: dict, work_dir: Path) -> tuple[Path, bytes, dict[str, int]]:
    vma = 0x20000000 + cfg["mp_flash"]
    ld_path = work_dir / f"mp_{model}.ld"
    obj_path = work_dir / f"mp_{model}.o"
    elf_path = work_dir / f"mp_{model}.elf"
    bin_path = work_dir / f"mp_{model}.bin"

    ld_path.write_text(
        f"ENTRY(mp_init_hook)\n"
        f"SECTIONS {{\n"
        f"  . = 0x{vma:08x};\n"
        f"  .text : {{\n"
        f"    *(.literal .literal.*)\n"
        f"    *(.text .text.*)\n"
        f"    . = ALIGN(4);\n"
        f"    *(.rodata .rodata.*)\n"
        f"  }}\n"
        f"  /DISCARD/ : {{ *(.comment) *(.xtensa.info) *(.xt.prop*) *(.xt.lit*) }}\n"
        f"}}\n"
    )

    c_src = SCRIPT_DIR / "magicpairing_1562e.c"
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
            "-c",
            "-o",
            str(obj_path),
            str(c_src),
        ],
        check=True,
    )
    subprocess.run([LD, "-nostdlib", "-T", str(ld_path), "-o", str(elf_path), str(obj_path)], check=True)
    subprocess.run([OBJCOPY, "-O", "binary", str(elf_path), str(bin_path)], check=True)

    mp_bin = bin_path.read_bytes()
    assert len(mp_bin) <= MP_EXPAND, f"{model} MP module {len(mp_bin)} B exceeds {MP_EXPAND} B!"
    syms = get_elf_symbols(elf_path)
    for req in RELAY_NAMES + ["mp_ble_adv_encrypt_hook", "mp_init_hook"]:
        assert req in syms, f"{model} missing symbol {req}"
    return elf_path, mp_bin, syms


def patch_mover1(
    model: str,
    cfg: dict,
    m1_stock: bytes,
    mp_bin: bytes,
    syms: dict[str, int],
    work_dir: Path,
) -> tuple[bytes, list[dict]]:
    mp_off = cfg["mp_flash"] - CODE_BASE
    assert mp_off == len(m1_stock), f"{model} mp_off 0x{mp_off:x} != len(m1_stock) 0x{len(m1_stock):x}"
    m1 = bytearray(m1_stock) + bytearray([0xFF] * MP_EXPAND)
    m1[mp_off : mp_off + len(mp_bin)] = mp_bin

    patch_records: list[dict] = []

    def apply_patch(addr: int, new_bytes: bytes, expected_old: bytes, desc: str) -> None:
        off = addr - CODE_BASE
        actual = bytes(m1[off : off + len(new_bytes)])
        assert actual == expected_old, (
            f"{model} patch mismatch at 0x{addr:08x} ({desc}): expected {expected_old.hex()}, got {actual.hex()}"
        )
        m1[off : off + len(new_bytes)] = new_bytes
        patch_records.append(
            {
                "start": addr,
                "end": addr + len(new_bytes),
                "size": len(new_bytes),
                "desc": desc,
            }
        )

    # 1. Boot-zero SYSRAM .bss end: 0x0420C750 -> 0x0420C760 (2 literals)
    for idx, lit_addr in enumerate(cfg["sysram_bss_end_lits"]):
        apply_patch(
            lit_addr,
            struct.pack("<I", SYSRAM_BSS_NEW),
            struct.pack("<I", SYSRAM_BSS_OLD),
            f"SYSRAM .bss end literal[{idx}] 0x0420C750->0x0420C760 (boot-zero mp_anchor_t)",
        )

    # 2. Build split windowed-ABI relay tables (keeping every call8 strictly within +-512 KB!):
    #    - Low table (2 x 12B = 24B) at 0x080151C0 (inside 589B boot-stub zero padding)
    #    - High table A (5 x 12B = 60B) at l2cap_get_src_hdlr + 0x10 (dead body before retw.n @ +0x5C)
    #    - High table B (4 x 12B = 48B) at l2cap_get_snk_hdlr + 0x10 (dead body before retw.n @ +0x50)
    relay_entry: dict[str, int] = {}

    def install_relay_table(table_base: int, names: list[str], expect_zero: bool, label: str) -> None:
        assert (table_base & 3) == 0
        blob = bytearray()
        for idx, name in enumerate(names):
            base = table_base + idx * 12
            tgt = syms[name]
            entry_pc = base + 4
            asm = f".word 0x{tgt:08x}\nl32r a9, 0x{base:08x}\njx a9\nnop.n"
            chunk = assemble_at(asm, base, work_dir, f"{model}_{label}_{idx}")
            assert len(chunk) == 12, f"{model} relay {name} len={len(chunk)}"
            blob.extend(chunk)
            relay_entry[name] = entry_pc
        expected_old = (
            bytes([0x00] * len(blob))
            if expect_zero
            else bytes(m1_stock[table_base - CODE_BASE : table_base - CODE_BASE + len(blob)])
        )
        apply_patch(
            table_base,
            bytes(blob),
            expected_old,
            f"Windowed-ABI relay table {label} ({len(names)} x 12B = {len(blob)}B)",
        )

    src_fn = cfg["l2cap_get_src_hdlr"]
    snk_fn = cfg["l2cap_get_snk_hdlr"]
    assert m1_stock[src_fn - CODE_BASE + 0x5C : src_fn - CODE_BASE + 0x5E] == b"\x1d\xf0"
    assert m1_stock[snk_fn - CODE_BASE + 0x50 : snk_fn - CODE_BASE + 0x52] == b"\x1d\xf0"

    install_relay_table(RELAY_BASE, LOW_RELAY_NAMES, True, "low")
    install_relay_table(src_fn + 0x10, HIGH_RELAY_A_NAMES, False, "highA")
    install_relay_table(snk_fn + 0x10, HIGH_RELAY_B_NAMES, False, "highB")

    # 3. Hook L2capSinkFlush: vtable literal (4B) + direct call8 (3B)
    apply_patch(
        cfg["l2cap_sink_flush_lit"],
        struct.pack("<I", syms["mp_l2cap_sink_flush_hook"]),
        struct.pack("<I", cfg["orig_l2cap_sink_flush"] + 0x20000000),
        "L2capSinkFlush vtable literal -> mp_l2cap_sink_flush_hook (InfoRsp InfoType 2 bit 7)",
    )
    apply_patch(
        cfg["l2cap_sink_flush_call"],
        encode_call8(cfg["l2cap_sink_flush_call"], relay_entry["mp_l2cap_sink_flush_hook"]),
        encode_call8(cfg["l2cap_sink_flush_call"], cfg["orig_l2cap_sink_flush"]),
        "L2capSinkFlush direct call8 -> mp_l2cap_sink_flush_hook",
    )

    # 4. Hook L2capRxDeliver: both single-packet & reassembled call8 sites (3B each)
    for idx, pc in enumerate(cfg["hook_rx_deliv_call_pcs"]):
        apply_patch(
            pc,
            encode_call8(pc, relay_entry["mp_l2cap_rx_deliver_hook"]),
            encode_call8(pc, cfg["orig_l2cap_rx_deliver"]),
            f"L2capRxDeliver call8[{idx}] -> mp_l2cap_rx_deliver_hook (InfoReq InfoType 3 -> CID 0x0030)",
        )

    # 5. Hook all 5 Flash L2CAP CID 0x0030 wrappers (right after `entry a1, 32`)
    wrapper_specs = [
        ("l2cap_get_src_hdlr", "mp_l2cap_get_src_handler", 2, 11),
        ("l2cap_get_snk_hdlr", "mp_l2cap_get_sink_handler", 2, 11),
        ("l2cap_get_rem_cid", "mp_l2cap_get_remote_cid", 1, 9),
        ("l2cap_get_ch_mtu", "mp_l2cap_get_channel_mtu", 1, 9),
        ("l2cap_get_loc_cid", "mp_l2cap_get_local_cid", 2, 11),
    ]
    for cfg_key, sym_name, nargs, exp_len in wrapper_specs:
        fn_addr = cfg[cfg_key]
        assert m1_stock[fn_addr - CODE_BASE : fn_addr - CODE_BASE + 3] == b"\x36\x41\x00"
        stub_pc = fn_addr + 3
        if nargs == 2:
            asm = (
                f"mov.n a10, a2\n"
                f"mov.n a11, a3\n"
                f"call8 0x{relay_entry[sym_name]:08x}\n"
                f"mov.n a2, a10\n"
                f"retw.n"
            )
        else:
            asm = (
                f"mov.n a10, a2\n"
                f"call8 0x{relay_entry[sym_name]:08x}\n"
                f"mov.n a2, a10\n"
                f"retw.n"
            )
        stub = assemble_at(asm, stub_pc, work_dir, f"{model}_{cfg_key}")
        assert len(stub) == exp_len, f"{model} {cfg_key} stub len={len(stub)} != {exp_len}"
        apply_patch(
            stub_pc,
            stub,
            bytes(m1_stock[stub_pc - CODE_BASE : stub_pc - CODE_BASE + exp_len]),
            f"{cfg_key} -> {sym_name} (CID 0x0030 + dynamic table + Mask ROM fallback)",
        )

    # 6. Hook AACP 0x0031 SendKeys TX (3B call8)
    apply_patch(
        cfg["hook_aacp31_call_pc"],
        encode_call8(cfg["hook_aacp31_call_pc"], relay_entry["mp_aacp_send_0031_hook"]),
        encode_call8(cfg["hook_aacp31_call_pc"], cfg["newton_send_aacp"]),
        "AACP 0x0031 SendKeys TX -> mp_aacp_send_0031_hook (dynamic IRK/EncKey + AWS sync)",
    )

    # 7. Hook AACP RX 0x0030/0x0031/0x0032 (27B exact, preserves rx_cnt++, jumps to SourceDrop if handled)
    rx_pc = cfg["hook_aacp_rx_pc"]
    rx_stub = assemble_at(
        f"l8ui   a15, a3, 26\n"
        f"addi.n a15, a15, 1\n"
        f"s8i    a15, a3, 26\n"
        f"mov.n  a10, a3\n"
        f"mov.n  a11, a2\n"
        f"mov.n  a12, a5\n"
        f"call8  0x{relay_entry['mp_aacp_rx_hook']:08x}\n"
        f"bnez   a10, 0x{cfg['aacp_rx_drop_target']:08x}\n"
        f"nop\n"
        f"nop.n\n"
        f"nop.n",
        rx_pc,
        work_dir,
        f"{model}_aacp_rx",
    )
    assert len(rx_stub) == 27, f"{model} aacp_rx stub len={len(rx_stub)}"
    orig_rx27 = bytes(m1_stock[rx_pc - CODE_BASE : rx_pc - CODE_BASE + 27])
    assert orig_rx27[:5] == bytes.fromhex("ad06f2031a") and orig_rx27[-5:] == bytes.fromhex("ed05e00800")
    apply_patch(
        rx_pc,
        rx_stub,
        orig_rx27,
        "AACP RX 0x0030/0x0031/0x0032 -> mp_aacp_rx_hook (SourceDrop if handled)",
    )

    # 8. Hook BR/EDR Link Key Lookup (3B call8)
    apply_patch(
        cfg["hook_lk_call_pc"],
        encode_call8(cfg["hook_lk_call_pc"], relay_entry["mp_link_key_lookup_hook"]),
        encode_call8(cfg["hook_lk_call_pc"], cfg["orig_lk_lookup"]),
        "BtSm_HandleLinkKeyReq -> mp_link_key_lookup_hook (KDF3 cache + Classic fallback)",
    )

    # 9. Hook Apple BLE ADV Encryptor (4B literal pool word -> cached VMA 0x28xxxxxx)
    apply_patch(
        cfg["hook_ble_enc_lit"],
        struct.pack("<I", syms["mp_ble_adv_encrypt_hook"]),
        struct.pack("<I", cfg["orig_ble_encrypt_req"] + 0x20000000),
        "Apple BLE ADV encrypt literal -> mp_ble_adv_encrypt_hook (boot init + acc_enc_key + RPA)",
    )

    # 10. Hook Dual-Bud AWS-MCE Partner Sync RX (3B call8)
    apply_patch(
        cfg["hook_aws_rx_call_pc"],
        encode_call8(cfg["hook_aws_rx_call_pc"], relay_entry["mp_aws_rx_hook"]),
        encode_call8(cfg["hook_aws_rx_call_pc"], cfg["orig_aws_name_rx"]),
        "AWS-MCE Partner RX -> mp_aws_rx_hook (0x5A key sync + stock rename passthrough)",
    )

    return bytes(m1), patch_records


def pack_expanded_four_mover_fota(
    parsed: bmc.FotaParsed,
    chunks: list[bytes],
    version_tag: bytes,
) -> bytes:
    assert len(parsed.movers) == 4 and len(chunks) == 4
    new_raw = b"".join(chunks)
    compressed = lzma.compress(
        new_raw,
        format=lzma.FORMAT_RAW,
        filters=[dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2, dict_size=0x4000)],
    )
    stream = struct.pack("<BIQ", 0x5D, 0x4000, len(new_raw)) + compressed

    hdr = bytearray(parsed.header)

    # TLV 0x0011: [comp=1, integ=1, payload_off=0x1000, payload_len=len(stream)]
    v11_off, v11_len = parsed.tlv_offsets[0x0011]
    assert v11_len >= 10
    struct.pack_into("<BBII", hdr, v11_off, 1, 1, 0x1000, len(stream))

    # TLV 0x0012: 4 movers with updated src offsets and mover[1] expanded length
    v12_off, v12_len = parsed.tlv_offsets[0x0012]
    assert v12_len == 4 + 4 * 12
    cur_src = 0x1000
    for idx, chunk in enumerate(chunks):
        dst_addr = parsed.movers[idx][2]
        struct.pack_into("<III", hdr, v12_off + 4 + idx * 12, cur_src, len(chunk), dst_addr)
        cur_src += len(chunk)

    # TLV 0x0013: version tag (fixed 28B field, NUL-terminated + 0xFF padded)
    v13_off, v13_len = parsed.tlv_offsets[0x0013]
    assert len(version_tag) + 1 <= v13_len, f"Version tag too long: {len(version_tag)+1} > {v13_len}"
    hdr[v13_off : v13_off + v13_len] = (version_tag + b"\x00").ljust(v13_len, b"\xff")

    # TLV 0x0014: 4 per-mover SHA-256 hashes
    v14_off, v14_len = parsed.tlv_offsets[0x0014]
    assert v14_len == 4 + 4 * 32
    for idx, chunk in enumerate(chunks):
        h = hashlib.sha256(chunk).digest()
        hdr[v14_off + 4 + idx * 32 : v14_off + 4 + (idx + 1) * 32] = h

    # Outer SHA-256 = SHA256(hdr[0x100:] + stream)
    hdr[:32] = hashlib.sha256(bytes(hdr[0x100:]) + stream).digest()
    out = bytes(hdr) + stream

    # Immediate round-trip sanity check via build_max_chimes parser
    rt = bmc.parse_unencrypted_fota(out)
    assert rt.raw == new_raw, "LZMA round-trip mismatch"
    return out


def build_all(stock_dir: Path, chimes_dir: Path, out_dir: Path, work_dir: Path) -> list[dict]:
    work_dir.mkdir(parents=True, exist_ok=True)
    out_dir.mkdir(parents=True, exist_ok=True)
    chimes_48k = bmc.load_chimes_48k(chimes_dir)

    manifest: list[dict] = []
    for model, cfg in MODEL_CONFIGS.items():
        elf_path, mp_bin, syms = compile_mp_module(model, cfg, work_dir)
        mp_off = cfg["mp_flash"] - CODE_BASE
        new_psize = (mp_off + len(mp_bin) + 3) & ~3

        patched_m1_cache: bytes | None = None
        patch_records: list[dict] = []

        for side, rel_src, dst_name, vtag in cfg["sides"]:
            stock_path = bmc.ensure_stock_file(stock_dir, rel_src)
            parsed = bmc.parse_unencrypted_fota(stock_path.read_bytes())
            assert len(parsed.movers) == 4

            m0_stock = parsed.raw[parsed.movers[0][0] - 0x1000 : parsed.movers[0][0] - 0x1000 + parsed.movers[0][1]]
            m1_stock = parsed.raw[parsed.movers[1][0] - 0x1000 : parsed.movers[1][0] - 0x1000 + parsed.movers[1][1]]
            m2_stock = parsed.raw[parsed.movers[2][0] - 0x1000 : parsed.movers[2][0] - 0x1000 + parsed.movers[2][1]]
            m3_stock = parsed.raw[parsed.movers[3][0] - 0x1000 : parsed.movers[3][0] - 0x1000 + parsed.movers[3][1]]

            # 1. Update mover[0] PT[1] (id=0x02) size & CRC16-CCITT (preserving L/R byte at 0x82A!)
            m0 = bytearray(m0_stock)
            pid, ptype, paddr, orig_psize = struct.unpack_from("<BBII", m0, 3 + 10)
            assert pid == 0x02 and ptype == 0x08 and paddr == CODE_BASE
            orig_crc = struct.unpack_from("<H", m0, 0x3F)[0]
            assert orig_crc == crc16_ccitt(bytes(m0[:0x3F])), f"{model}-{side} stock PT CRC mismatch"
            struct.pack_into("<I", m0, 3 + 10 + 6, new_psize)
            new_crc = crc16_ccitt(bytes(m0[:0x3F]))
            struct.pack_into("<H", m0, 0x3F, new_crc)

            # 2. Patch & expand mover[1] (+8 KB) — verify L and R stock mover[1] are bit-identical
            if patched_m1_cache is None:
                patched_m1_cache, patch_records = patch_mover1(model, cfg, m1_stock, mp_bin, syms, work_dir)
                m1_stock_ref = m1_stock
            else:
                assert m1_stock == m1_stock_ref, f"{model} L and R stock mover[1] diverged!"
            m1_patched = patched_m1_cache

            # 3. Merge NVKEY default name fix ("cc pro"/"cc ultra" -> "AirPods")
            m2_patched, nv_stats = bmc.patch_packed_nvkey_names(m2_stock, cfg["old_name"], cfg["new_name"])

            # 4. Merge 48 kHz AirPods ultra chimes (10 CH_YFY_* slots)
            m3_patched = bmc.patch_two_block_rofs(m3_stock, chimes_48k)

            # 5. Pack 4-mover expanded FOTA package
            out_bytes = pack_expanded_four_mover_fota(parsed, [bytes(m0), m1_patched, m2_patched, m3_patched], vtag)
            out_path = out_dir / dst_name
            out_path.write_bytes(out_bytes)

            entry = {
                "model": model,
                "chip": cfg["chip"],
                "side": side,
                "file": dst_name,
                "stock_rel": rel_src,
                "size": len(out_bytes),
                "fota_hdr_sha256": out_bytes[:32].hex(),
                "file_sha256": hashlib.sha256(out_bytes).hexdigest(),
                "version": vtag.decode("ascii"),
                "mp_elf": str(elf_path),
                "mp_bin_size": len(mp_bin),
                "mp_flash": f"0x{cfg['mp_flash']:08x}",
                "mp_vma": f"0x{cfg['mp_flash'] + 0x20000000:08x}",
                "pt_size_old": f"0x{orig_psize:06x}",
                "pt_size_new": f"0x{new_psize:06x}",
                "pt_crc16": f"0x{new_crc:04x}",
                "nv_patched_keys": len(nv_stats),
                "patch_records": patch_records,
            }
            manifest.append(entry)
            print(
                f"[BUILT] {dst_name:44s} {len(out_bytes):9,} B  "
                f"MP={len(mp_bin):4,}B  ver={vtag.decode():27s}  hdr_sha={out_bytes[:32].hex()[:16]}..."
            )

    manifest_path = work_dir / "build_manifest.json"
    manifest_path.write_text(json.dumps(manifest, indent=2))
    print(f"\nWrote manifest: {manifest_path} ({len(manifest)} binaries)")
    return manifest


def main() -> None:
    parser = argparse.ArgumentParser(description="Build AB1562E & AB1563E Dual-Bud iCloud Connect FOTA packages")
    parser.add_argument("--stock-dir", type=Path, default=bmc.DEFAULT_STOCK_DIR)
    parser.add_argument("--chimes-dir", type=Path, default=bmc.DEFAULT_CHIMES_DIR)
    parser.add_argument("--out-dir", type=Path, default=bmc.DEFAULT_OUT_DIR)
    parser.add_argument("--work-dir", type=Path, default=Path("/tmp/xtensa-1562e/build"))
    args = parser.parse_args()
    build_all(args.stock_dir, args.chimes_dir, args.out_dir, args.work_dir)


if __name__ == "__main__":
    main()
