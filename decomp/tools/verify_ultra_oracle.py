#!/usr/bin/env python3
"""VERIFICATION ORACLE — NOT the build. (Moved here 2026-12-13, Task AD.)

This file is the former scripts/ultra/build_ultra.py, demoted to an
oracle: it produces the REFERENCE packages (by the old patch-layer
method: hardcoded byte patches applied to a stock image) that the
source build of record — decomp/tools/build_segment.py, which
assembles the ULTRA segment from the native source tree in
decomp/src/ and never patches bytes — is diffed against in
verification. Do not build firmware with this file, and do not add
new behaviour to it: new behaviour belongs in the source tree. It is
kept byte-for-byte operational so the oracle checks (its byte-exact
v1.4.x profile reproduction, its --verify-against classification)
stay meaningful.

Original header follows.

Generalised ULTRA build — the ULTRA delta as a documented, toggleable
patch/port layer over the stock CC firmware.

The maintainer's baseline is the ULTRA builds, not stock CC. This script is
the single place where the complete ULTRA delta lives in source form. It
generalises the two upstream per-model builders
(scripts/build_ultra_launch.py for S865, scripts/build_pro2_705_ultra.py for
S705) and the MagicPairing reconstruction (scripts/magicpairing/) into one
build with individually toggleable ports:

  --gate           0xFC04 Apple-mode gate unlock (4-byte code patch)
  --popup          popup default-ON fallbacks when NVKEY 0xFB03 is absent
  --swipe          directional volume-swipe click prompts (code patch)
  --bt-name        Bluetooth default name "cc ultimate" -> "AirPods Pro"
                   (CM4 rodata occurrence; the NVDM records are --nvdm-name)
  --magicpairing   the v1.5.0 iCloud Connect module, compiled from
                   scripts/magicpairing/*.c (includes the F3/F5 source fixes)
  --nvdm-name      NVDM records 3901/F202/F203 name replacement
  --nvdm-version   NVDM record FC06 version-tag replacement
  --rofs           ROFS chime set: file contents taken from a shipped ULTRA
                   package (--rofs-assets-from), entry records kept from
                   stock, YFY_NT_Slide_Up.mp3 entry inserted before
                   vpConfig.bin — reproduces the shipped ROFS segment
                   byte-for-byte (see docs/ultra-delta-catalogue.md).
                   The upstream builders remain the transcode path from the
                   original WAV/MP3 chime sources; the MP3 encodes in
                   public/chimes/ultra/ are Studio web assets and are NOT
                   byte-identical to the shipped ROFS contents (only the
                   three Slide files match), so they are not build inputs.

Profiles set the defaults; individual flags override them:
  --profile ultra150  everything on, version tag ...ULTRA.v1.5.0 (default)
  --profile ultra14   everything except --magicpairing, tag ...ULTRA
  --profile stock     everything off (no-op round-trip check)

Inputs/outputs are files only; nothing here connects to hardware.
FOTA_KEY_HEX / FOTA_IV_HEX come from the environment (locally: source the
gitignored fota-keys.env; in CI: Actions secrets). Values are never printed.
The MagicPairing module build needs Arm GCC 15.2.x for the characterised
near-match — set MP_GCC to its arm-none-eabi-gcc if it is not on PATH.

Verification: --verify-against <shipped package> unpacks both packages and
reports per-segment differences; CM4 differences are classified against the
MagicPairing envelope (module region + hook sites). See
docs/ultra-delta-catalogue.md for the full delta catalogue this build
implements.
"""
import argparse
import hashlib
import lzma
import os
import struct
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE.parents[1]
SCRIPTS = WORK / "scripts"
sys.path.insert(0, str(SCRIPTS))
import unpack_tb  # noqa: E402  (pure-Python AES + FOTA parsing; no third-party deps)
CM4_FLASH_BASE = 0x081CA000  # flash address of CM4 segment start
RAW_PER_FLASH = 0x08122000   # raw-image offset = flash address - RAW_PER_FLASH

MODELS = {
    "865": {
        "bounds": (0x000000, 0x0A8000, 0x245000, 0x265000, 0x297000),
        "stock_sha": "47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615",
        "stock_tag": b"V310.1.865.10",
        "name_rodata_raw": 0x1F588C,  # flash 0x831788c
        "raw_per_flash": 0x08122000,
        "nvdm_records": 320,
        "ultra_name": "AirPods Pro",
    },
    "705": {
        "bounds": (0x000000, 0x0A8000, 0x23D000, 0x25D000, 0x28F000),
        "stock_sha": "0fcdac7dcb2796e792811268cc6e22719f26db4f516f4b474ae1f727161d30d9",
        "stock_tag": b"V310.1.705.59",
        "name_rodata_raw": 0x1ED7A0,  # flash 0x830f7a0
        "raw_per_flash": 0x08122000,
        "nvdm_records": 320,
        "ultra_name": "AirPods Pro",
    },
    # S605 (AirPods 4 V3 TB), added with upstream v1.7.0. Layout, patch
    # sites and the MagicPairing cave come from upstream's
    # build_airpods4_605_ultra.py; every address was re-verified against
    # the decrypted stock image by scripts/magicpairing/
    # verify_605_targets.py (all checks pass). The stock package is the
    # provenance-verified corpus package (also bundled by Studio).
    "605": {
        "bounds": (0x000000, 0x0BE000, 0x257000, 0x277000, 0x2A9000),
        "stock_sha": "a7f2fe024271b0df3f1f760646da9ad94a3ea207690155368405ba96432dc0d8",
        "stock_tag": b"V310.1.605.27",
        "raw_per_flash": 0x0810C000,
        "nvdm_records": 357,
        "ultra_name": "AirPods",
    },
}

# Code patch sites, ported verbatim from the upstream builders (which
# verified them against the stock disassembly; this project re-verified
# them against the shipped ULTRA packages — docs/ultra-delta-catalogue.md).
# Each entry: (flash address, stock bytes hex, ULTRA bytes hex).
CODE_SITES = {
    "865": {
        "gate": [  # 0xFC04 Apple-mode gate at 0x8263b0c -> return 1 unconditionally
            (0x8263B0C, "73b5114c", "01207047"),
        ],
        "popup": [  # NVKEY 0xFB03-absent fallbacks: cache 0 (ON) and return 1
            (0x825CE06, "2e700022acf029fa0020", "00222a70acf029fa0120"),
            (0x825CE62, "25700022", "00222270"),
        ],
        "swipe": [  # swipe handler 0x824fe24: up -> prompt 0x2E, down stays 0x32,
                    # min 0x33 / max 0x34 re-aimed at the shared request path
            (0x824FE40, "1cd134230021009368460123cde901110391adf80430",
                        "01d1342300e02e230021009368460123019302910391"),
            (0x824FE62, "efe7", "f1e7"),
            (0x824FE7E, "e1e7", "e3e7"),
        ],
    },
    "705": {
        "gate": [  # 0xFC04 Apple-mode gate at 0x825fd84
            (0x825FD84, "37b5114d", "01207047"),
        ],
        "popup": [  # fallbacks at 0x82597c8 / 0x8259844 (patched from +0x1A / +0x36)
            (0x8259822, "35700022a8f08ffd0020", "00223270a8f08ffd0120"),
            (0x825987E, "25700022", "00222270"),
        ],
        "swipe": [  # swipe handler 0x824c944
            (0x824C960, "1cd134230021009368460123cde901110391adf80430",
                        "01d1342300e02e230021009368460123019302910391"),
            (0x824C982, "efe7", "f1e7"),
            (0x824C99E, "e1e7", "e3e7"),
        ],
    },
    "605": {
        "gate": [  # 0xFC04 Apple-mode gate at 0x8261ee0
            (0x8261EE0, "37b5114d", "01207047"),
        ],
        "popup": [  # fallbacks inside 0x825b864 / 0x825b8d8 (cache 0x14207ca6)
            (0x825B8B6, "2e700022a9f0edfc0020", "00222a70a9f0edfc0120"),
            (0x825B912, "25700022", "00222270"),
        ],
        "swipe": [  # volume click handler 0x824e2cc: up -> prompt 0x2E
            (0x824E2E8, "1cd134230021009368460123cde901110391adf80430",
                        "01d1342300e02e230021009368460123019302910391"),
            (0x824E30A, "efe7", "f1e7"),
            (0x824E326, "e1e7", "e3e7"),
        ],
    },
}

OLD_NAME = b"cc ultimate"
NAME_RECORDS = {b"AB15\x003901\0", b"AB15\x00F202\0", b"AB15\x00F203\0"}
VERSION_RECORD = b"AB15\x00FC06\0"


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).digest()


def key_iv():
    kv = unpack_tb.key_from_env()
    require(kv is not None, "FOTA_KEY_HEX / FOTA_IV_HEX not set in environment")
    return kv


def mover_hashes(raw, bounds):
    return b"".join(digest(raw[a:b]) for a, b in zip(bounds, bounds[1:]))


def unpack(package, kv, bounds):
    require(digest(package[0x100:]) == package[:32], "Bad package header SHA-256")
    payload_off, payload_len = struct.unpack_from("<II", package, 0x106)
    require((payload_off, payload_len) == (0x1000, len(package) - 0x1000),
            "Bad payload size")
    payload = unpack_tb.aes_cbc_decrypt(kv[0], kv[1], package[payload_off:])
    raw = lzma.decompress(payload, format=lzma.FORMAT_ALONE)
    require(len(raw) == bounds[-1], f"Unexpected unpacked length {len(raw):#x}")
    require(mover_hashes(raw, bounds) == package[0x16E:0x1EE], "Mover SHA-256 mismatch")
    return raw


def pack(header, raw, kv, bounds, version_tag):
    compressed = lzma.compress(
        raw, format=lzma.FORMAT_RAW,
        filters=[dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2, dict_size=0x4000)],
    )
    stream = struct.pack("<BIQ", 0x5D, 0x4000, len(raw)) + compressed
    body = unpack_tb.aes_cbc_encrypt(kv[0], kv[1], stream + b"\xff" * (-len(stream) % 256))
    hdr = bytearray(header)
    struct.pack_into("<II", hdr, 0x106, 0x1000, len(body))
    require(len(version_tag) + 1 <= 28, "Version tag too long for TLV 0x0013")
    hdr[0x112:0x12E] = (version_tag + b"\0").ljust(28, b"\xff")
    hdr[0x16E:0x1EE] = mover_hashes(raw, bounds)
    hdr[:32] = digest(hdr[0x100:] + body)
    return bytes(hdr) + body


# ---------------------------------------------------------------- code ports
def patch_code_sites(raw, model, which):
    rpf = MODELS[model]["raw_per_flash"]
    for addr, old_hex, new_hex in CODE_SITES[model][which]:
        i = addr - rpf
        old, new = bytes.fromhex(old_hex), bytes.fromhex(new_hex)
        require(len(old) == len(new) and raw[i:i + len(old)] == old,
                f"Unexpected stock bytes for {which} at {addr:#x}")
        raw[i:i + len(old)] = new


def patch_bt_name_rodata(raw, model, new_name):
    off = MODELS[model]["name_rodata_raw"]
    require(raw[off:off + 12] == OLD_NAME + b"\0", "Unexpected rodata name")
    require(len(new_name) <= 11, "BT name too long for the rodata slot")
    raw[off:off + len(new_name)] = new_name
    raw[off + len(new_name)] = 0


def patch_bt_name_605(raw, new_name):
    """S605 name port (upstream build_airpods4_605_ultra.py): the stock
    image carries TWO default-name strings — mode-1 "AirPods " (the
    trailing space is stock's own wart) at 0x083136A4 and mode-0
    "cc ultimate" at 0x083136AD — plus four NAME_RESET write-length
    immediates that must all become len(new_name) (7 for "AirPods")."""
    rpf = MODELS["605"]["raw_per_flash"]
    require(len(new_name) <= 11, "BT name too long for the 605 slots")
    m1 = 0x083136A4 - rpf
    require(raw[m1:m1 + 9] == b"AirPods \0", "Unexpected 605 mode-1 name")
    raw[m1:m1 + 9] = new_name.ljust(9, b"\0")
    m0 = 0x083136AD - rpf
    require(raw[m0:m0 + 12] == OLD_NAME + b"\0", "Unexpected 605 mode-0 name")
    raw[m0:m0 + 12] = new_name.ljust(12, b"\0")
    for addr, orig_imm in ((0x0825A872, 8), (0x0825A87E, 8),
                           (0x0825A8A8, 11), (0x0825A8B2, 11)):
        i = addr - rpf
        # movs r2, #imm8: halfword 0x22ii, little-endian bytes [imm, 0x22]
        require(raw[i] == orig_imm and raw[i + 1] == 0x22,
                f"Unexpected NAME_RESET length imm at {addr:#x}")
        raw[i] = len(new_name)


def patch_magicpairing(raw, model, bounds):
    sys.path.insert(0, str(HERE))
    import verify_magicpairing_oracle as bmp
    s, e = bounds[1], bounds[2]
    with tempfile.TemporaryDirectory() as td:
        module, symbols = bmp.build_module(model, td)
    patched = bmp.apply_patches(bytes(raw[s:e]), model, module, symbols)
    raw[s:e] = patched


# S605 MagicPairing: the module compiles from the same source with
# -DTARGET_605 into the AT+EAUDIO cave (airoha_605.ld), per upstream's
# model builder; the eight patch sites below are upstream's verified
# table (stock bytes re-verified by verify_605_targets.py).
MP605_CAVE = (0x0822FBF8, 0x1B7C)  # flash start, length
MP605_SITES = [  # (flash addr, expected stock bytes hex or "ptr:<orig>")
    (0x0821F224, "ptr:0821f16d"),   # link-key table -> mp_gap_get_link_key|1
    (0x08259590, "00935049"),       # AACP unknown-op -> B.W trampoline
    (0x08259944, "fff794f8"),       # AACP 0x0031 send -> BL hook
    (0x08259A3E, "02f01dff"),       # newton_sub_init call -> BL mp_init_hook
    (0x0825A560, "70b50d46"),       # AWS RX prologue -> B.W trampoline
    (0x0825DEC0, "70b50023"),       # BLE ADV prologue -> B.W mp_ble_adv_encrypt
    (0x082799C8, "06f0a4fa"),       # InfoRsp hi write -> BL mp_write_info_rsp_hi
    (0x0830D8CC, "ptr:0822fbf9"),   # ATCI entry -> mp_atci_stub|1
]
MP605_BRANCH_SYMS = {  # site -> (symbol, link?)
    0x08259590: ("mp_aacp_hook_trampoline", False),
    0x08259944: ("mp_aacp_send_0031_hook", True),
    0x08259A3E: ("mp_init_hook", True),
    0x0825A560: ("mp_aws_rx_trampoline", False),
    0x0825DEC0: ("mp_ble_adv_encrypt", False),
    0x082799C8: ("mp_write_info_rsp_hi", True),
}
MP605_PTR_SYMS = {0x0821F224: "mp_gap_get_link_key", 0x0830D8CC: "mp_atci_stub"}


def patch_magicpairing_605(raw):
    sys.path.insert(0, str(HERE))
    import verify_magicpairing_oracle as bmp
    mp_dir = WORK / "decomp" / "src" / "magicpairing"
    rpf = MODELS["605"]["raw_per_flash"]
    cave_addr, cave_len = MP605_CAVE
    with tempfile.TemporaryDirectory() as td:
        elf = Path(td) / "mp_605.elf"
        binp = Path(td) / "mp_605.bin"
        required = ["mp_init_hook", "mp_write_info_rsp_hi",
                    "mp_gap_get_link_key", "mp_ble_adv_encrypt",
                    "mp_aacp_send_0031_hook", "mp_aacp_hook_trampoline",
                    "mp_aws_rx_trampoline", "mp_atci_stub"]
        gcc = bmp.find_tool("arm-none-eabi-gcc")[0]
        require(gcc, "arm-none-eabi-gcc not found (needed for the 605 module)")
        cmd = [gcc, "-mcpu=cortex-m4", "-mthumb", "-Os", "-Wall", "-Wextra",
               "-Werror", "-ffreestanding", "-fno-builtin", "-fno-common",
               "-fdata-sections", "-ffunction-sections", "-DTARGET_605",
               "-T", str(mp_dir / "airoha_605.ld"), "-nostdlib",
               "-Wl,--gc-sections"]
        cmd += [f"-Wl,-u,{s}" for s in required]
        cmd += [str(mp_dir / "magicpairing.c"), str(mp_dir / "siv_crypto.c"),
                str(mp_dir / "trampoline.S"), "-o", str(elf)]
        bmp.run(cmd)
        objcopy = bmp.find_tool("arm-none-eabi-objcopy")[0]
        bmp.run([objcopy, "-O", "binary", str(elf), str(binp)])
        payload = binp.read_bytes()
        require(0 < len(payload) <= cave_len,
                f"605 module payload {len(payload)} exceeds cave {cave_len}")
        nm = bmp.find_tool("arm-none-eabi-nm")[0]
        out = bmp.run([nm, "-n", str(elf)]).stdout
        symbols = {}
        for line in out.splitlines():
            parts = line.split()
            if len(parts) >= 3 and parts[1] in ("T", "t"):
                symbols[parts[2]] = int(parts[0], 16)
    for sym in MP605_BRANCH_SYMS.values():
        require(sym[0] in symbols, f"missing 605 module symbol {sym[0]}")
    for sym in MP605_PTR_SYMS.values():
        require(sym in symbols, f"missing 605 module symbol {sym}")

    ci = cave_addr - rpf
    require(raw[ci:ci + 8] == bytes.fromhex("2de9f0470546a8b0"),
            "Unexpected AT+EAUDIO prologue at the 605 cave")
    raw[ci:ci + cave_len] = payload + b"\xff" * (cave_len - len(payload))
    for addr, expect in MP605_SITES:
        i = addr - rpf
        if expect.startswith("ptr:"):
            orig = int(expect[4:], 16)
            require(struct.unpack_from("<I", raw, i)[0] == orig,
                    f"Unexpected pointer at 605 site {addr:#x}")
            struct.pack_into("<I", raw, i, symbols[MP605_PTR_SYMS[addr]] | 1)
        else:
            old = bytes.fromhex(expect)
            require(raw[i:i + len(old)] == old,
                    f"Unexpected stock bytes at 605 site {addr:#x}")
            sym, link = MP605_BRANCH_SYMS[addr]
            raw[i:i + 4] = bmp.encode_branch(addr, symbols[sym] & ~1, link)


# ---------------------------------------------------------------- NVDM port
def nvdm_checksum(record):
    # Firmware restarts even/odd byte indexing at each of the three sections
    # (identical to the upstream builders' checksum()).
    names_end = 20 + record[6] + record[7]
    sections = (record[1:20], record[20:names_end], record[names_end:])
    return bytes(sum(sum(b[k::2]) for b in sections) % 256 for k in (0, 1))


def patch_nvdm(raw, bounds, *, do_name, do_version, new_name, new_version,
               stock_tag, expected_records=320):
    nvdm_start, rofs_start = bounds[2], bounds[3]
    changed = set()
    checked = 0
    sectors_parsed = []
    for sec_idx, sector in enumerate(range(nvdm_start, rofs_start, 4096)):
        require(raw[sector:sector + 4] == b"NVDM", f"Bad NVDM sector {sec_idx}")
        parsed = []
        pos = sector + 12
        while pos < sector + 4096 and raw[pos] == 0xFC:
            hdr = bytearray(raw[pos:pos + 20])
            status, pnum, _, rsv2, off_f, g_len, i_len, size, _, typ, _, _ = \
                struct.unpack("<BBBBHBBHBBII", hdr)
            require(status == 0xFC and pnum == sec_idx and rsv2 == 0xFF and typ == 1,
                    f"Unexpected NVDM header at {pos:#x}")
            require(off_f == pos - (sector + 12), f"Offset mismatch at {pos:#x}")
            names = bytes(raw[pos + 20:pos + 20 + g_len + i_len])
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            require(data_end + 2 <= sector + 4096
                    and nvdm_checksum(raw[pos:data_end]) == raw[data_end:data_end + 2],
                    f"Bad record checksum at {pos:#x}")
            payload = bytes(raw[data_start:data_end])
            checked += 1
            if do_name and payload == OLD_NAME and names in NAME_RECORDS:
                changed.add(names)
                payload = new_name
            elif do_version and names == VERSION_RECORD:
                require(payload == stock_tag, f"Unexpected FC06 payload: {payload!r}")
                changed.add(names)
                payload = new_version
            parsed.append((hdr, names, payload))
            pos = data_end + 2
        require(all(b == 0xFF for b in raw[pos:sector + 4096]),
                f"Non-FF trailing bytes in NVDM sector {sec_idx}")
        sectors_parsed.append(parsed)

    expected = (NAME_RECORDS if do_name else set()) | ({VERSION_RECORD} if do_version else set())
    require(checked == expected_records and changed == expected,
            f"Unexpected NVDM patch set: checked={checked} changed={changed}")

    last_active = max(i for i, recs in enumerate(sectors_parsed) if recs)
    overflow = []
    for sec_idx, sector in enumerate(range(nvdm_start, rofs_start, 4096)):
        parsed = sectors_parsed[sec_idx]
        if sec_idx == last_active and overflow:
            parsed = parsed + overflow
            overflow = []
        rebuilt = bytearray(b"\xff" * 4096)
        rebuilt[:12] = raw[sector:sector + 12]
        cursor = 12
        for hdr, names, payload in parsed:
            rec_len = 20 + len(names) + len(payload) + 2
            if cursor + rec_len > 4096:
                require(sec_idx < last_active,
                        f"NVDM sector {sec_idx} overflow ({cursor + rec_len} > 4096)")
                overflow.append((hdr, names, payload))
                continue
            hdr[1] = sec_idx
            struct.pack_into("<H", hdr, 4, cursor - 12)
            struct.pack_into("<H", hdr, 8, len(payload))
            rec = bytes(hdr) + names + payload
            end = cursor + len(rec) + 2
            rebuilt[cursor:end] = rec + nvdm_checksum(rec)
            cursor = end
        raw[sector:sector + 4096] = rebuilt
    require(not overflow, f"Unplaced NVDM overflow records: {len(overflow)}")


# ---------------------------------------------------------------- ROFS port
def rofs_entries(rofs):
    magic, _, _, count = struct.unpack_from("<4sIII", rofs, 0)
    require(magic == b"ROFS", "Bad ROFS magic")
    out = []
    for i in range(count):
        entry = bytearray(rofs[16 + 72 * i:16 + 72 * (i + 1)])
        offset, size = struct.unpack_from("<II", entry, 40)
        out.append((entry, bytes(rofs[offset:offset + size])))
    return out


def entry_key(entry):
    rid = struct.unpack_from("<H", entry, 0)[0]
    name = bytes(entry[4:36].split(b"\0")[0])
    return rid, name


def patch_rofs(raw, bounds, asset_raw, asset_bounds):
    """Replace ROFS file contents with those of a shipped ULTRA image.

    Entry records (and their order) come from stock; the only structural
    change is the inserted YFY_NT_Slide_Up.mp3 entry (rid 0x010E), built
    from the stock Slide_Normal record exactly as the upstream builders
    build it, inserted immediately before vpConfig.bin. Contents not
    present in the asset image keep their stock bytes.
    """
    rofs_start = bounds[3]
    stock_rofs = bytes(raw[rofs_start:bounds[4]])
    assets = {}
    for entry, content in rofs_entries(asset_raw[asset_bounds[3]:asset_bounds[4]]):
        assets[entry_key(entry)] = content

    files = []
    extra = None
    for entry, content in rofs_entries(stock_rofs):
        key = entry_key(entry)
        if key in assets:
            content = assets[key]
        if key[1] == b"YFY_NT_Slide_Normal.mp3":
            extra = entry.copy()
            struct.pack_into("<H", extra, 0, 0x010E)
            extra[4:36] = b"YFY_NT_Slide_Up.mp3\0".ljust(32, b"\xff")
        if key[1] == b"vpConfig.bin" and extra is not None \
                and (0x010E, b"YFY_NT_Slide_Up.mp3") in assets:
            files.append((extra, assets[(0x010E, b"YFY_NT_Slide_Up.mp3")]))
        files.append((entry, content))

    rofs_len = bounds[4] - rofs_start
    out = bytearray(b"\xff" * rofs_len)
    pos = 16 + 72 * len(files)
    for index, (entry, content) in enumerate(files):
        pos = (pos + 3) & ~3
        require(pos + len(content) <= rofs_len, f"ROFS overflow at index {index}")
        struct.pack_into("<II", entry, 40, pos, len(content))
        out[16 + 72 * index:16 + 72 * (index + 1)] = entry
        out[pos:pos + len(content)] = content
        pos += len(content)
    used = (pos + 4095) & ~4095
    struct.pack_into("<4sIII", out, 0, b"ROFS", used, used, len(files))
    require([entry_key(e) for e, _ in rofs_entries(bytes(out))]
            == [entry_key(e) for e, _ in files], "ROFS round-trip failed")
    raw[rofs_start:bounds[4]] = out


def patch_rofs_transplant(raw, bounds, asset_raw, asset_bounds):
    """S605 ROFS port: unlike 865/705 (entry-level content swap), the
    shipped 605 ULTRA ROFS is the shared ULTRA chime ROFS transplanted
    wholesale — upstream's builder replaces mover[3] with the verified
    segment (SHA-256 82edc4e2...). We do the same: the asset package's
    ROFS segment replaces the stock segment verbatim."""
    s, e = bounds[3], bounds[4]
    a_s, a_e = asset_bounds[3], asset_bounds[4]
    require(e - s == a_e - a_s, "ROFS segment length mismatch")
    require(asset_raw[a_s:a_s + 4] == b"ROFS", "Asset segment is not ROFS")
    raw[s:e] = asset_raw[a_s:a_e]


# ---------------------------------------------------------------- verify
def diff_ranges(a, b):
    out, start = [], None
    for i in range(min(len(a), len(b))):
        if a[i] != b[i] and start is None:
            start = i
        elif a[i] == b[i] and start is not None:
            out.append((start, i))
            start = None
    if start is not None:
        out.append((start, min(len(a), len(b))))
    return out


def verify_against(built_raw, ref_raw, model, bounds):
    sys.path.insert(0, str(HERE))
    import verify_magicpairing_oracle as bmp
    names = ["DSP0", "CM4", "NVDM", "ROFS"]
    ok = True
    for si, (s, e) in enumerate(zip(bounds, bounds[1:])):
        a, b = built_raw[s:e], ref_raw[s:e]
        if a == b:
            print(f"  {names[si]}: byte-identical ({e - s} bytes)")
            continue
        rs = diff_ranges(a, b)
        nbytes = sum(en - st for st, en in rs)
        print(f"  {names[si]}: {len(rs)} diff ranges, {nbytes} diff bytes")
        if names[si] == "CM4":
            if model == "605":
                moff = MP605_CAVE[0] - CM4_FLASH_BASE
                mlen = MP605_CAVE[1]
                sites = {a - CM4_FLASH_BASE for a, _ in MP605_SITES}
                outside = [(st, en) for st, en in rs
                           if not (moff <= st and en <= moff + mlen)
                           and not any(abs(st - x) <= 4 and en <= x + 4
                                       for x in sites)]
                if outside:
                    ok = False
                    for st, en in outside[:10]:
                        print(f"    OUTSIDE MagicPairing envelope: "
                              f"{CM4_FLASH_BASE + st:#x}..{CM4_FLASH_BASE + en:#x}")
                else:
                    print("    all CM4 diffs inside the MagicPairing envelope "
                          "(605 cave + hook sites)")
                continue
            cfg = bmp.MODELS[model]
            moff = cfg["module_base"] - CM4_FLASH_BASE
            sites = {x - CM4_FLASH_BASE for x, _, _ in cfg["branches"]} \
                | {x - CM4_FLASH_BASE for x, _ in cfg["pointers"]}
            outside = [(st, en) for st, en in rs
                       if not (moff <= st and en <= moff + bmp.MODULE_LEN)
                       and not any(abs(st - x) <= 4 and en <= x + 4 for x in sites)]
            if outside:
                ok = False
                for st, en in outside[:10]:
                    print(f"    OUTSIDE MagicPairing envelope: "
                          f"{CM4_FLASH_BASE + st:#x}..{CM4_FLASH_BASE + en:#x}")
            else:
                print("    all CM4 diffs inside the MagicPairing envelope "
                      "(module region + hook sites)")
        else:
            ok = False
    return ok


# ---------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--model", choices=sorted(MODELS), required=True)
    ap.add_argument("--stock", required=True, help="stock CC FOTA package")
    ap.add_argument("--out", help="output FOTA package (omit with --verify-only)")
    ap.add_argument("--unpacked-out", help="also write the unpacked raw image")
    ap.add_argument("--profile", choices=("ultra150", "ultra14", "stock"),
                    default="ultra150")
    ap.add_argument("--version-tag", help="override the version tag (bytes, no NUL)")
    ap.add_argument("--bt-name", default=None,
                    help="default name port (default: per-model ULTRA name — "
                         "\"AirPods Pro\" for 865/705, \"AirPods\" for 605)")
    ap.add_argument("--rofs-assets-from",
                    help="shipped ULTRA package to take ROFS contents from "
                         "(default for ultra150: the committed "
                         "public/firmware/ultra-v150 ULTRA v1.5.0 package "
                         "of the same model)")
    ap.add_argument("--verify-against", help="reference package to diff against")
    ap.add_argument("--verify-only", action="store_true",
                    help="only run --verify-against on --out (no build)")
    for name in ("gate", "popup", "swipe", "bt-name-port", "magicpairing",
                 "nvdm-name", "nvdm-version", "rofs"):
        ap.add_argument(f"--{name}", dest=name.replace("-", "_"),
                        action="store_true", default=None)
        ap.add_argument(f"--no-{name}", dest=name.replace("-", "_"),
                        action="store_false", default=None)
    args = ap.parse_args()

    cfg = MODELS[args.model]
    bounds = cfg["bounds"]
    profile_on = args.profile != "stock"
    toggles = {
        "gate": profile_on, "popup": profile_on, "swipe": profile_on,
        "bt_name_port": profile_on,
        "magicpairing": args.profile == "ultra150",
        "nvdm_name": profile_on, "nvdm_version": profile_on,
        "rofs": profile_on,
    }
    for key in list(toggles):
        cli = getattr(args, key, None)
        if cli is not None:
            toggles[key] = cli
    stock_tag = cfg["stock_tag"]
    if args.version_tag:
        version_tag = args.version_tag.encode()
    elif args.profile == "ultra150":
        version_tag = stock_tag + b".ULTRA.v1.5.0"
    elif args.profile == "ultra14":
        version_tag = stock_tag + b".ULTRA"
    else:
        version_tag = stock_tag

    kv = key_iv()
    if args.verify_only:
        require(args.out and args.verify_against, "--verify-only needs --out and --verify-against")
        built_raw = unpack(Path(args.out).read_bytes(), kv, bounds)
        ref_raw = unpack(Path(args.verify_against).read_bytes(), kv, bounds)
        print(f"verify {args.out} vs {args.verify_against}:")
        return 0 if verify_against(built_raw, ref_raw, args.model, bounds) else 1

    stock_pkg = Path(args.stock).read_bytes()
    require(digest(stock_pkg).hex() == cfg["stock_sha"],
            "Input is not the verified stock package for this model")
    raw = bytearray(unpack(stock_pkg, kv, bounds))

    bt_name = (args.bt_name or cfg["ultra_name"]).encode()
    if toggles["gate"]:
        patch_code_sites(raw, args.model, "gate")
    if toggles["popup"]:
        patch_code_sites(raw, args.model, "popup")
    if toggles["swipe"]:
        patch_code_sites(raw, args.model, "swipe")
    if toggles["bt_name_port"]:
        if args.model == "605":
            patch_bt_name_605(raw, bt_name)
        else:
            patch_bt_name_rodata(raw, args.model, bt_name)
    if toggles["magicpairing"]:
        if args.model == "605":
            patch_magicpairing_605(raw)
        else:
            patch_magicpairing(raw, args.model, bounds)
    if toggles["nvdm_name"] or toggles["nvdm_version"]:
        patch_nvdm(raw, bounds, do_name=toggles["nvdm_name"],
                   do_version=toggles["nvdm_version"],
                   new_name=bt_name, new_version=version_tag,
                   stock_tag=stock_tag,
                   expected_records=cfg["nvdm_records"])
    if toggles["rofs"]:
        assets_pkg = args.rofs_assets_from
        if assets_pkg is None:
            require(args.profile == "ultra150",
                    "--rofs-assets-from is required for this profile")
            assets_pkg = str(SCRIPTS.parent / "public" / "firmware" /
                             "ultra-v150" /
                             (stock_tag.decode() + "_ultra_fota.bin"))
        asset_raw = unpack(Path(assets_pkg).read_bytes(), kv, bounds)
        if args.model == "605":
            patch_rofs_transplant(raw, bounds, asset_raw, bounds)
        else:
            patch_rofs(raw, bounds, asset_raw, bounds)

    raw = bytes(raw)
    result = pack(stock_pkg[:0x1000], raw, kv, bounds, version_tag)
    require(unpack(result, kv, bounds) == raw, "Pack round-trip mismatch")
    if args.out:
        Path(args.out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.out).write_bytes(result)
        print(f"Built {args.out}: {len(result):,} bytes, "
              f"tag {version_tag.decode()}, toggles "
              f"{[k for k, v in toggles.items() if v]}")
    if args.unpacked_out:
        Path(args.unpacked_out).write_bytes(raw)
    if args.verify_against:
        ref_raw = unpack(Path(args.verify_against).read_bytes(), kv, bounds)
        print(f"verify vs {args.verify_against}:")
        return 0 if verify_against(raw, ref_raw, args.model, bounds) else 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
