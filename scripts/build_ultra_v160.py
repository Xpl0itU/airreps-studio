"""Unified AB1571AM ULTRA v1.6.0 Builder (S865 Pro 3 V7 TB, S705 Pro 2 V5.3 TB, S605 AirPods 4 V3 TB).

Compiles scripts/magicpairing/ (Apple iCloud Connect MagicPairing CID 0x0030 with
Xpl0itU / DaThinkingChair F3 + F5 + P1-P4 Mac-first pairing & scoped DeleteKeys +
AACP Charging Case Sounds D3 surface fix) and builds verified ULTRA v1.6.0 FOTA
packages directly on top of the stock-verified ULTRA v1.5.0 ROFS/chime/popup/swipe
images (preserving 100% bit-identical DSP, ANC, ROFS chimes, popup, and swipes).

Supply FOTA_KEY_HEX and FOTA_IV_HEX via environment variables.
"""
import hashlib
import json
import lzma
import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

REPO = Path(__file__).resolve().parent.parent
MP_DIR = Path(__file__).resolve().parent / "magicpairing"
FW_DIR = REPO / "public" / "firmware"


def require(cond, msg):
    if not cond:
        raise SystemExit(f"ERROR: {msg}")


def digest(data: bytes) -> bytes:
    return hashlib.sha256(data).digest()


def encode_thumb2_branch(src_addr: int, dst_addr: int, link: bool) -> bytes:
    offset = dst_addr - (src_addr + 4)
    require(-0x1000000 <= offset < 0x1000000 and (offset & 1) == 0,
            f"Thumb-2 branch out of range: {src_addr:#x} -> {dst_addr:#x}")
    s = (offset >> 24) & 1
    i1 = (offset >> 23) & 1
    i2 = (offset >> 22) & 1
    imm10 = (offset >> 12) & 0x3FF
    imm11 = (offset >> 1) & 0x7FF
    j1 = (~(i1 ^ s)) & 1
    j2 = (~(i2 ^ s)) & 1
    hw1 = 0xF000 | (s << 10) | imm10
    hw2 = (0xD000 if link else 0x9000) | (j1 << 13) | (j2 << 11) | imm11
    return struct.pack("<HH", hw1, hw2)


def nvdm_checksum(record: bytes) -> bytes:
    # Firmware 0x81e64c0 restarts even/odd byte indexing at each of the three sections.
    names_end = 20 + record[6] + record[7]
    sections = (record[1:20], record[20:names_end], record[names_end:])
    return bytes(sum(sum(b[k::2]) for b in sections) % 256 for k in (0, 1))


TARGETS = {
    "865": {
        "flag": "-DTARGET_865",
        "ld": "airoha_865.ld",
        "base": 0x08122000,
        "bounds": (0x000000, 0x0A8000, 0x245000, 0x265000, 0x297000),
        "cave_addr": 0x0822F300,
        "cave_len": 0x1F80,
        "stock_bin": "V310.1.865.10_fota.bin",
        "out_bin": "V310.1.865.10_ultra_fota.bin",
        "old_ver": b"V310.1.865.10.ULTRA.v1.5.0",
        "new_ver": b"V310.1.865.10.ULTRA.v1.6.0",
        "hooks": [
            ("ptr", 0x0821E724, "mp_gap_get_link_key"),
            ("b",   0x0825AA72, "mp_aacp_hook_trampoline"),
            ("bl",  0x0825AE30, "mp_aacp_send_0031_hook"),
            ("bl",  0x0825AFC8, "mp_init_hook"),
            ("b",   0x0825BAE0, "mp_aws_rx_trampoline"),
            ("b",   0x0825F67C, "mp_ble_adv_encrypt"),
            ("bl",  0x0827B5F0, "mp_write_info_rsp_hi"),
            ("ptr", 0x083118D0, "mp_atci_stub"),
            ("ptr", 0x08311950, "mp_atci_stub"),
            # NEW D3 AACP Charging Case Sounds hooks:
            ("bl_expect", 0x0825AA46, "mp_aacp_post_reg_hook", "01f0e3fb"),
            ("b_expect",  0x0825AB06, "mp_aacp_ctrl_trampoline", "31490097"),
        ],
    },
    "705": {
        "flag": "-DTARGET_705",
        "ld": "airoha_705.ld",
        "base": 0x08122000,
        "bounds": (0x000000, 0x0A8000, 0x23D000, 0x25D000, 0x28F000),
        "cave_addr": 0x0822F2E0,
        "cave_len": 0x1F80,
        "stock_bin": "V310.1.705.59_fota.bin",
        "out_bin": "V310.1.705.59_ultra_fota.bin",
        "old_ver": b"V310.1.705.59.ULTRA.v1.5.0",
        "new_ver": b"V310.1.705.59.ULTRA.v1.6.0",
        "hooks": [
            ("ptr", 0x0821E704, "mp_gap_get_link_key"),
            ("b",   0x08257526, "mp_aacp_hook_trampoline"),
            ("bl",  0x082578DC, "mp_aacp_send_0031_hook"),
            ("bl",  0x08257A06, "mp_init_hook"),
            ("b",   0x0825851C, "mp_aws_rx_trampoline"),
            ("b",   0x0825BD64, "mp_ble_adv_encrypt"),
            ("bl",  0x08277868, "mp_write_info_rsp_hi"),
            ("ptr", 0x08309A54, "mp_atci_stub"),
            ("ptr", 0x08309AD4, "mp_atci_stub"),
            # NEW D3 AACP Charging Case Sounds hooks:
            ("bl_expect", 0x082574FA, "mp_aacp_post_reg_hook", "01f0a3fb"),
            ("b_expect",  0x082575B2, "mp_aacp_ctrl_trampoline", "31490097"),
        ],
    },
    "605": {
        "flag": "-DTARGET_605",
        "ld": "airoha_605.ld",
        "base": 0x0810C000,
        "bounds": (0x000000, 0x0BE000, 0x257000, 0x277000, 0x2A9000),
        "cave_addr": 0x0822FBF8,
        "cave_len": 0x1B7C,
        "stock_bin": "V310.1.605.27_fota.bin",
        "out_bin": "V310.1.605.27_ultra_fota.bin",
        "old_ver": b"V310.1.605.27.ULTRA.v1.5.0",
        "new_ver": b"V310.1.605.27.ULTRA.v1.6.0",
        "hooks": [
            ("ptr", 0x0821F224, "mp_gap_get_link_key"),
            ("b",   0x08259590, "mp_aacp_hook_trampoline"),
            ("bl",  0x08259944, "mp_aacp_send_0031_hook"),
            ("bl",  0x08259A3E, "mp_init_hook"),
            ("b",   0x0825A560, "mp_aws_rx_trampoline"),
            ("b",   0x0825DEC0, "mp_ble_adv_encrypt"),
            ("bl",  0x082799C8, "mp_write_info_rsp_hi"),
            ("ptr", 0x0830D8CC, "mp_atci_stub"),
            # NEW D3 AACP Charging Case Sounds hooks:
            ("bl_expect", 0x08259564, "mp_aacp_post_reg_hook", "01f084fb"),
            ("b_expect",  0x0825961A, "mp_aacp_ctrl_trampoline", "31490097"),
        ],
    },
}

REQUIRED_SYMS = [
    "mp_init_hook",
    "mp_write_info_rsp_hi",
    "mp_gap_get_link_key",
    "mp_ble_adv_encrypt",
    "mp_aacp_send_0031_hook",
    "mp_aacp_post_reg_hook",
    "mp_aacp_hook_trampoline",
    "mp_aacp_ctrl_trampoline",
    "mp_aws_rx_trampoline",
    "mp_atci_stub",
]


def compile_target(cfg):
    ld_script = MP_DIR / cfg["ld"]
    sources = [MP_DIR / "magicpairing.c", MP_DIR / "siv_crypto.c", MP_DIR / "trampoline.S"]
    with tempfile.TemporaryDirectory() as td:
        elf = Path(td) / "mp.elf"
        bin_path = Path(td) / "mp.bin"
        cmd = [
            "arm-none-eabi-gcc",
            "-mcpu=cortex-m4", "-mthumb", "-Os", "-Wall", "-Wextra", "-Werror",
            "-ffreestanding", "-fno-builtin", "-fno-common",
            "-fdata-sections", "-ffunction-sections",
            cfg["flag"], "-T", str(ld_script), "-nostdlib", "-Wl,--gc-sections",
        ]
        for sym in REQUIRED_SYMS:
            cmd.append(f"-Wl,-u,{sym}")
        cmd.extend(str(s) for s in sources)
        cmd.extend(["-o", str(elf)])
        subprocess.run(cmd, check=True)

        size_out = subprocess.check_output(["arm-none-eabi-size", str(elf)], text=True)
        parts = [ln.strip() for ln in size_out.splitlines() if ln.strip()][-1].split()
        text_sz, data_sz, bss_sz = int(parts[0]), int(parts[1]), int(parts[2])
        require(data_sz == 0 and bss_sz == 0, f"Non-zero data/bss: {data_sz}/{bss_sz}")
        require(0 < text_sz <= cfg["cave_len"], f"Payload {text_sz} > cave {cfg['cave_len']}")

        subprocess.run(["arm-none-eabi-objcopy", "-O", "binary", str(elf), str(bin_path)], check=True)
        payload = bin_path.read_bytes()
        nm_out = subprocess.check_output(["arm-none-eabi-nm", "-n", str(elf)], text=True)
        syms = {}
        for line in nm_out.splitlines():
            cols = line.split()
            if len(cols) >= 3 and cols[1] in ("T", "t"):
                syms[cols[2]] = int(cols[0], 16)
        for sym in REQUIRED_SYMS:
            require(sym in syms, f"Missing symbol: {sym}")
        return payload, syms


def mover_hashes(raw: bytes, bounds) -> bytes:
    return b"".join(digest(raw[a:b]) for a, b in zip(bounds, bounds[1:]))


def update_nvdm_version(raw: bytearray, nvdm_start: int, rofs_start: int, old_ver: bytes, new_ver: bytes):
    require(len(old_ver) == len(new_ver), "Version tag length must match")
    updated = 0
    for sec_idx, sector in enumerate(range(nvdm_start, rofs_start, 4096)):
        require(bytes(raw[sector:sector + 4]) == b"NVDM", f"Bad NVDM sector {sec_idx}")
        pos = sector + 12
        while pos < sector + 4096 and raw[pos] == 0xFC:
            hdr = bytes(raw[pos:pos + 20])
            status, pnum, _, rsv2, off_f, g_len, i_len, size, _, typ, _, _ = struct.unpack(
                "<BBBBHBBHBBII", hdr
            )
            require(status == 0xFC and pnum == sec_idx and rsv2 == 0xFF and typ == 1,
                    f"Unexpected NVDM header at {pos:#x}")
            require(off_f == pos - (sector + 12), f"Offset mismatch at {pos:#x}")
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            rec = bytes(raw[pos:data_end])
            require(nvdm_checksum(rec) == bytes(raw[data_end:data_end + 2]),
                    f"Bad NVDM record checksum at {pos:#x}")
            names = bytes(raw[pos + 20:data_start])
            payload = bytes(raw[data_start:data_end])
            if names == b"AB15\x00FC06\x00":
                require(payload == old_ver, f"Unexpected FC06 payload: {payload!r}")
                new_rec = bytes(raw[pos:data_start]) + new_ver
                raw[data_start:data_end] = new_ver
                raw[data_end:data_end + 2] = nvdm_checksum(new_rec)
                updated += 1
            pos = data_end + 2
        require(all(b == 0xFF for b in raw[pos:sector + 4096]),
                f"Non-FF trailing bytes in NVDM sector {sec_idx}")
    require(updated == 1, f"Expected 1 FC06 record updated, got {updated}")
    require(old_ver not in raw[nvdm_start:rofs_start], "Old version tag still in NVDM!")


def main():
    key = bytes.fromhex(os.environ["FOTA_KEY_HEX"])
    iv = bytes.fromhex(os.environ["FOTA_IV_HEX"])
    cipher = Cipher(algorithms.AES(key), modes.CBC(iv))
    work_out = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("/tmp/ultra160-work")
    work_out.mkdir(parents=True, exist_ok=True)
    summary = {}

    for name, cfg in TARGETS.items():
        payload, syms = compile_target(cfg)
        in_path = FW_DIR / cfg["out_bin"]
        pkg = in_path.read_bytes()
        require(digest(pkg[0x100:]) == pkg[:32], f"{name}: bad input SHA-256")
        hdr = bytearray(pkg[:0x1000])
        dec = cipher.decryptor()
        pt = dec.update(pkg[0x1000:]) + dec.finalize()
        raw = bytearray(lzma.decompress(pt, format=lzma.FORMAT_ALONE))
        bounds = cfg["bounds"]
        require(len(raw) == bounds[-1], f"{name}: unexpected raw len {len(raw):#x}")

        # 1. Inject new MagicPairing + D3 binary into cave
        base = cfg["base"]
        cave_off = cfg["cave_addr"] - base
        raw[cave_off:cave_off + cfg["cave_len"]] = payload + b"\xff" * (cfg["cave_len"] - len(payload))

        # 2. Apply all hooks (re-linking existing 8 + installing 2 new D3 hooks)
        for h in cfg["hooks"]:
            kind = h[0]
            addr = h[1]
            sym_addr = syms[h[2]]
            off = addr - base
            if kind == "ptr":
                raw[off:off + 4] = struct.pack("<I", sym_addr | 1)
            elif kind == "b":
                raw[off:off + 4] = encode_thumb2_branch(addr, sym_addr, link=False)
            elif kind == "bl":
                raw[off:off + 4] = encode_thumb2_branch(addr, sym_addr, link=True)
            elif kind == "bl_expect":
                exp = bytes.fromhex(h[3])
                require(bytes(raw[off:off + 4]) == exp,
                        f"{name} {addr:#x}: expected {exp.hex()}, got {raw[off:off+4].hex()}")
                raw[off:off + 4] = encode_thumb2_branch(addr, sym_addr, link=True)
            elif kind == "b_expect":
                exp = bytes.fromhex(h[3])
                require(bytes(raw[off:off + 4]) == exp,
                        f"{name} {addr:#x}: expected {exp.hex()}, got {raw[off:off+4].hex()}")
                raw[off:off + 4] = encode_thumb2_branch(addr, sym_addr, link=False)

        # 3. Update NVDM 0xFC06 version string + checksum
        update_nvdm_version(raw, bounds[2], bounds[3], cfg["old_ver"], cfg["new_ver"])

        # 4. Repack encrypted LZMA FOTA package with updated TLV 0x0013 & mover SHA-256s
        compressed = lzma.compress(
            bytes(raw),
            format=lzma.FORMAT_RAW,
            filters=[dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2, dict_size=0x4000)],
        )
        stream = struct.pack("<BIQ", 0x5D, 0x4000, len(raw)) + compressed
        enc = cipher.encryptor()
        body = enc.update(stream + b"\xff" * (-len(stream) % 256)) + enc.finalize()

        struct.pack_into("<II", hdr, 0x106, 0x1000, len(body))
        # Find TLV 0x0013 and TLV 0x0014 dynamically so S865/S705/S605 all work cleanly
        off = 0x100
        updated_ver = updated_sha = False
        while off + 4 <= 0x1000:
            rt, rl = struct.unpack_from("<HH", hdr, off)
            if rt in (0, 0xFFFF):
                break
            if rt == 0x0013:
                require(len(cfg["new_ver"]) + 1 <= rl, "Version too long for TLV 0x0013")
                hdr[off + 4:off + 4 + rl] = (cfg["new_ver"] + b"\0").ljust(rl, b"\xff")
                updated_ver = True
            elif rt == 0x0014:
                cnt = struct.unpack_from("<I", hdr, off + 4)[0]
                require(cnt == 4 and rl == 4 + 4 * 32, f"Unexpected TLV 0x0014: cnt={cnt} rl={rl}")
                hdr[off + 8:off + 8 + 128] = mover_hashes(bytes(raw), bounds)
                updated_sha = True
            off += 4 + rl
        require(updated_ver and updated_sha, f"{name}: missing TLV 0x0013 or 0x0014")
        hdr[:32] = digest(bytes(hdr[0x100:]) + body)
        out_pkg = bytes(hdr) + body

        # Save candidate package & unpacked raw for ARM Unicorn verification
        (work_out / f"v160_{name}_raw.bin").write_bytes(bytes(raw))
        (work_out / f"v160_{name}_fota.bin").write_bytes(out_pkg)
        mhashes = [digest(bytes(raw[a:b])).hex() for a, b in zip(bounds, bounds[1:])]
        summary[name] = {
            "version": cfg["new_ver"].decode(),
            "payload_bytes": len(payload),
            "cave_len": cfg["cave_len"],
            "header_sha256": hdr[:32].hex(),
            "cm4_sha256": mhashes[1],
            "rofs_sha256": mhashes[3],
            "cm4_len": bounds[2] - bounds[1],
            "rofs_len": bounds[4] - bounds[3],
            "syms": {k: hex(v) for k, v in syms.items()},
        }
        print(f"Built {name} ({cfg['new_ver'].decode()}): {len(payload)}/{cfg['cave_len']}B, hdr_sha={hdr[:32].hex()[:16]}..., cm4={mhashes[1][:16]}..., rofs={mhashes[3][:16]}...")

    (work_out / "v160_summary.json").write_text(json.dumps(summary, indent=2))


if __name__ == "__main__":
    main()
