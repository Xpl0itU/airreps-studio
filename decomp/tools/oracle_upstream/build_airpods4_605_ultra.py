# ORACLE — NOT A BUILD PATH. Upstream's patch builder, demoted
# 2026-12-13 (Task AD): see README.md in this directory (exception
# E-605). The source build of record is decomp/tools/build_segment.py.
"""Offline AirPods 4 V3 TB (S605 / AB1571AM) V310.1.605.27.ULTRA.v1.5.0 builder.

Inputs:
  1. Stock V310.1.605.27_fota.bin (verified against official FlyCC SHA-256)
  2. Source for verified ULTRA ROFS (either an existing v1.5.0 ULTRA FOTA such as
     V310.1.705.59_ultra_fota.bin whose mover[3] matches the verified -1.5 dB padded
     48 kHz AirPods chime ROFS SHA-256, or a raw 0x32000-byte ROFS image)
  3. Output path for V310.1.605.27_ultra_fota.bin
  4. Optional output path for unpacked firmware image (for Unicorn ARM verification)

Supply the local FOTA packer's FOTA_KEY_HEX and FOTA_IV_HEX through the environment.
Requires cryptography and arm-none-eabi-gcc/nm/objcopy. Never connects to hardware or
edits catalog files.

Verified patches over stock V310.1.605.27 (all addresses verified from 605.27 disassembly):
  1. Apple iCloud Connect (MagicPairing CID 0x0030, v1.5.0):
     - Compiled from decomp/src/magicpairing/ with -DTARGET_605 into the 7,036-byte
       AT+EAUDIO .text cave at 0x0822FBF8..0x08231774 (verified 0 external callers;
       single ATCI table entry at 0x0830D8CC redirected to mp_atci_stub).
     - 7 verified hooks: bt_gap_get_link_key table (0x0821F224), AACP unknown-op
       (0x08259590), AACP 0x0031 send (0x08259944), newton_sub_init call (0x08259A3E),
       Partner AWS RX prologue (0x0825A560), BLE ADV encrypt prologue (0x0825DEC0),
       L2CAP InfoRsp hi-word write (0x082799C8).
  2. Unconditional 0xFC04 Apple-mode gate unlock at 0x08261EE0 (`movs r0, #1; bx lr`)
     so Mover 2 wiping NVDM never locks popup OFF.
  3. Default-ON popup fallback at 0x0825B8B6 / 0x0825B912 when NVKEY 0xFB03 is absent
     (preserves explicit 0xFB03=0 ON, 0xFB03=1 OFF, 0xFB03=2 conditional).
  4. Stock AACP 0x0002 capability packet at 0x08306F68 (68 bytes) kept 100% untouched
     (retains capId 0x24=1, 0x25=1, and stock 0x19=1; no capId 0x36).
  5. Directional volume clicks at 0x0824E2E8 (+1 st up on prompt 0x2E / ROFS 0x010E,
     -1 st down on 0x32 / ROFS 0x0109, min 0x33 and max 0x34 preserved for A2DP 0..127
     and HFP 0..15).
  6. Default Bluetooth name updated cleanly to "AirPods" (7 bytes, no trailing space or
     NUL) across rodata (0x083136A4 / 0x083136AD), NAME_RESET length immediates
     (0x0825A872 / 0x0825A87E / 0x0825A8A8 / 0x0825A8B2), and NVDM 3901/F202/F203
     with recalculated 3-section checksums across all 357 NVDM records.
  7. Consistent firmware version "V310.1.605.27.ULTRA.v1.5.0" in both FOTA header
     TLV 0x0013 and Mover 2 NVDM 0xFC06.
  8. Stock DSP mover[0] (0x000000..0x0BE000) and all acoustic/ANC/CAL NVDM keys kept
     100% bit-identical to official 605.27.
  9. ROFS mover[3] upgraded to the verified -1.5 dB padded zero-cutoff 48 kHz AirPods
     chime ROFS (SHA-256 82edc4e29cdc5e13b5419d78c64dd20b17e2e1d3b62404ca112987db7ab5395e).
"""
import hashlib
import lzma
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

# S605 (V310.1.605.27) layout:
#   mover[0] DSP : raw 0x000000..0x0BE000 (len 0x0BE000, dst 0x014000)
#   mover[1] CM4 : raw 0x0BE000..0x257000 (len 0x199000, dst 0x1CA000 -> flash 0x081CA000)
#   mover[2] NVDM: raw 0x257000..0x277000 (len 0x020000, dst 0x408000)
#   mover[3] ROFS: raw 0x277000..0x2A9000 (len 0x032000, dst 0x46F000)
CM4_RAW_START = 0x0BE000
CM4_FLASH_START = 0x081CA000
BASE = CM4_FLASH_START - CM4_RAW_START  # 0x0810C000
NVDM_START = 0x257000
ROFS_START = 0x277000
BOUNDS = (0x000000, CM4_RAW_START, NVDM_START, ROFS_START, 0x2A9000)

CAVE_FLASH_START = 0x0822FBF8
CAVE_LEN = 0x1B7C  # 7,036 bytes: AT+EAUDIO (0x0822FBF8..0x08231774)

STOCK_605_27_FULL_SHA = 'a7f2fe024271b0df3f1f760646da9ad94a3ea207690155368405ba96432dc0d8'
STOCK_605_27_HDR_SHA = '2a5f3630ffd8ab705ace5e21b19a1c0e3cef8d50826a3366cfbd4abbc1201a53'
STOCK_ROFS_SHA = '2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1'
ULTRA_ROFS_SHA = '82edc4e29cdc5e13b5419d78c64dd20b17e2e1d3b62404ca112987db7ab5395e'

VERSION_TAG = b'V310.1.605.27.ULTRA.v1.5.0'  # 26 bytes + NUL = 27 <= 28-byte TLV 0x0013 & 0xFC06 buffer
NVDM_RECORD_COUNT = 357


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).digest()


def mover_hashes(raw, bounds=BOUNDS):
    return b''.join(digest(raw[a:b]) for a, b in zip(bounds, bounds[1:]))


def unpack(package, cipher, expected_len=BOUNDS[-1], bounds=BOUNDS):
    require(digest(package[0x100:]) == package[:32], 'Bad package header SHA-256')
    payload_off, payload_len = struct.unpack_from('<II', package, 0x106)
    require((payload_off, payload_len) == (0x1000, len(package) - 0x1000), 'Bad payload size')
    dec = cipher.decryptor()
    payload = dec.update(package[payload_off:]) + dec.finalize()
    raw = lzma.decompress(payload, format=lzma.FORMAT_ALONE)
    if expected_len is not None:
        require(len(raw) == expected_len, f'Unexpected unpacked length {len(raw):#x}')
    if bounds is not None:
        require(mover_hashes(raw, bounds) == package[0x16e:0x1ee], 'Mover SHA-256 mismatch')
    return raw


def pack(header, raw, cipher):
    compressed = lzma.compress(
        raw,
        format=lzma.FORMAT_RAW,
        filters=[dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2, dict_size=0x4000)],
    )
    stream = struct.pack('<BIQ', 0x5d, 0x4000, len(raw)) + compressed
    enc = cipher.encryptor()
    body = enc.update(stream + b'\xff' * (-len(stream) % 256)) + enc.finalize()
    hdr = bytearray(header)
    struct.pack_into('<II', hdr, 0x106, 0x1000, len(body))
    require(len(VERSION_TAG) + 1 <= 28, 'Version tag too long for TLV 0x0013')
    hdr[0x112:0x12e] = (VERSION_TAG + b'\0').ljust(28, b'\xff')
    hdr[0x16e:0x1ee] = mover_hashes(raw)
    hdr[:32] = digest(hdr[0x100:] + body)
    return bytes(hdr) + body


def checksum(record):
    # Firmware 0x81e64f8 restarts even/odd byte indexing at each of the three sections.
    names_end = 20 + record[6] + record[7]
    sections = (record[1:20], record[20:names_end], record[names_end:])
    return bytes(sum(sum(b[k::2]) for b in sections) % 256 for k in (0, 1))


def encode_thumb2_branch(pc, target, link):
    """Encode 32-bit Thumb-2 BL (link=True) or B.W (link=False) and verify round-trip."""
    off = target - (pc + 4)
    require(off % 2 == 0 and -(1 << 24) <= off < (1 << 24),
            f'Branch out of range: {pc:#x} -> {target:#x} (off={off:#x})')
    s = (off >> 24) & 1
    i1 = (off >> 23) & 1
    i2 = (off >> 22) & 1
    imm10 = (off >> 12) & 0x3FF
    imm11 = (off >> 1) & 0x7FF
    j1 = (~(i1 ^ s)) & 1
    j2 = (~(i2 ^ s)) & 1
    hw1 = 0xF000 | (s << 10) | imm10
    hw2 = (0xD000 if link else 0x9000) | (j1 << 13) | (j2 << 11) | imm11
    encoded = struct.pack('<HH', hw1, hw2)

    # Verify round-trip decode
    d_hw1, d_hw2 = struct.unpack('<HH', encoded)
    ds = (d_hw1 >> 10) & 1
    dj1 = (d_hw2 >> 13) & 1
    dj2 = (d_hw2 >> 11) & 1
    di1 = (~(dj1 ^ ds)) & 1
    di2 = (~(dj2 ^ ds)) & 1
    dimm = (ds << 24) | (di1 << 23) | (di2 << 22) | ((d_hw1 & 0x3FF) << 12) | ((d_hw2 & 0x7FF) << 1)
    if ds:
        dimm -= (1 << 25)
    require(pc + 4 + dimm == target, f'Branch round-trip mismatch at {pc:#x}')
    return encoded


def compile_magicpairing():
    mp_dir = Path(__file__).resolve().parents[2] / 'src' / 'magicpairing'
    ld_script = mp_dir / 'airoha_605.ld'
    sources = [mp_dir / 'magicpairing.c', mp_dir / 'siv_crypto.c', mp_dir / 'trampoline.S']
    for p in [ld_script, *sources]:
        require(p.is_file(), f'Missing MagicPairing source: {p.name}')

    required_syms = [
        'mp_init_hook',
        'mp_write_info_rsp_hi',
        'mp_gap_get_link_key',
        'mp_ble_adv_encrypt',
        'mp_aacp_send_0031_hook',
        'mp_aacp_hook_trampoline',
        'mp_aws_rx_trampoline',
        'mp_atci_stub',
    ]

    with tempfile.TemporaryDirectory() as td:
        elf = Path(td) / 'mp_605.elf'
        bin_path = Path(td) / 'mp_605.bin'
        cmd = [
            'arm-none-eabi-gcc',
            '-mcpu=cortex-m4', '-mthumb', '-Os', '-Wall', '-Wextra', '-Werror',
            '-ffreestanding', '-fno-builtin', '-fno-common',
            '-fdata-sections', '-ffunction-sections',
            '-DTARGET_605',
            '-T', str(ld_script), '-nostdlib', '-Wl,--gc-sections',
        ]
        for sym in required_syms:
            cmd.append(f'-Wl,-u,{sym}')
        cmd.extend(str(s) for s in sources)
        cmd.extend(['-o', str(elf)])
        subprocess.run(cmd, check=True)

        # Ensure zero .data / .bss sections
        size_out = subprocess.check_output(['arm-none-eabi-size', str(elf)], text=True)
        lines = [ln.strip() for ln in size_out.strip().splitlines() if ln.strip()]
        parts = lines[-1].split()
        text_sz, data_sz, bss_sz = int(parts[0]), int(parts[1]), int(parts[2])
        require(data_sz == 0 and bss_sz == 0,
                f'MagicPairing ELF must have zero .data/.bss (got data={data_sz}, bss={bss_sz})')
        require(0 < text_sz <= CAVE_LEN,
                f'MagicPairing payload {text_sz} exceeds cave size {CAVE_LEN}')

        subprocess.run(['arm-none-eabi-objcopy', '-O', 'binary', str(elf), str(bin_path)], check=True)
        payload = bin_path.read_bytes()
        require(len(payload) == text_sz, f'Binary size mismatch: {len(payload)} != {text_sz}')

        nm_out = subprocess.check_output(['arm-none-eabi-nm', '-n', str(elf)], text=True)
        syms = {}
        for line in nm_out.splitlines():
            cols = line.split()
            if len(cols) >= 3 and cols[1] in ('T', 't'):
                syms[cols[2]] = int(cols[0], 16)
        for sym in required_syms:
            require(sym in syms, f'Missing compiled MagicPairing symbol: {sym}')
            require(CAVE_FLASH_START <= syms[sym] < CAVE_FLASH_START + len(payload),
                    f'Symbol {sym} out of cave bounds: {syms[sym]:#x}')
        return payload, syms


def verify_aacp_stock_caps(raw):
    # Keep stock AACP 0x0002 capabilities packet at 0x08306F68 (68 bytes) untouched:
    # capId 0x24=1 & 0x25=1 intact and stock 0x19=1 preserved (no capId 0x36).
    pkt_off = 0x08306F68 - BASE
    pkt = raw[pkt_off:pkt_off + 0x44]
    require(pkt[:7] == bytes.fromhex('0400040002001a'),
            'Unexpected 605.27 AACP 0x0002 capabilities header')
    require(pkt[-12:] == bytes.fromhex('230124012501210122011901'),
            'Unexpected 605.27 AACP 0x0002 tail sequence')


def patch_magicpairing(raw, mp_payload, syms):
    # 1. Inject compiled MagicPairing payload into AT+EAUDIO .text cave (0x0822FBF8..0x08231774)
    cave_off = CAVE_FLASH_START - BASE
    require(raw[cave_off:cave_off + 8] == bytes.fromhex('2de9f0470546a8b0'),
            'Unexpected AT+EAUDIO prologue at 0x0822FBF8')
    padded = mp_payload + b'\xff' * (CAVE_LEN - len(mp_payload))
    raw[cave_off:cave_off + CAVE_LEN] = padded

    # 2. Patch all 8 MagicPairing hook sites in CM4
    patches = [
        # bt_gap_get_link_key pointer table entry: 0x0821F16D -> mp_gap_get_link_key | 1
        (0x0821F224, struct.pack('<I', 0x0821F16D),
         struct.pack('<I', syms['mp_gap_get_link_key'] | 1)),
        # AACP unknown-opcode path: str r3, [sp]; ldr r1, [pc, #0x140] -> b.w mp_aacp_hook_trampoline
        (0x08259590, bytes.fromhex('00935049'),
         encode_thumb2_branch(0x08259590, syms['mp_aacp_hook_trampoline'], link=False)),
        # AACP 0x0031 send: bl 0x08258A70 -> bl mp_aacp_send_0031_hook
        (0x08259944, bytes.fromhex('fff794f8'),
         encode_thumb2_branch(0x08259944, syms['mp_aacp_send_0031_hook'], link=True)),
        # newton_init: bl 0x0825C87C (newton_sub_init) -> bl mp_init_hook
        (0x08259A3E, bytes.fromhex('02f01dff'),
         encode_thumb2_branch(0x08259A3E, syms['mp_init_hook'], link=True)),
        # Partner AWS RX prologue: push {r4,r5,r6,lr}; mov r5, r1 -> b.w mp_aws_rx_trampoline
        (0x0825A560, bytes.fromhex('70b50d46'),
         encode_thumb2_branch(0x0825A560, syms['mp_aws_rx_trampoline'], link=False)),
        # BLE ADV encrypt prologue: push {r4,r5,r6,lr}; movs r3, #0 -> b.w mp_ble_adv_encrypt
        (0x0825DEC0, bytes.fromhex('70b50023'),
         encode_thumb2_branch(0x0825DEC0, syms['mp_ble_adv_encrypt'], link=False)),
        # L2CAP InfoRsp fixed-channel mask hi write: bl 0x0827FF14 -> bl mp_write_info_rsp_hi
        (0x082799C8, bytes.fromhex('06f0a4fa'),
         encode_thumb2_branch(0x082799C8, syms['mp_write_info_rsp_hi'], link=True)),
        # ATCI AT+EAUDIO command handler pointer: 0x0822FBF9 -> mp_atci_stub | 1
        (0x0830D8CC, struct.pack('<I', 0x0822FBF9),
         struct.pack('<I', syms['mp_atci_stub'] | 1)),
    ]
    for addr, old, new in patches:
        off = addr - BASE
        require(len(old) == len(new) and raw[off:off + len(old)] == old,
                f'Unexpected bytes at MagicPairing hook {addr:#010x}: got {raw[off:off + len(old)].hex()}')
        raw[off:off + len(old)] = new


def patch_popup_default_on(raw):
    # 1. Unlock the 0xFC04 Apple-mode gate at 0x08261EE0 unconditionally (`movs r0, #1; bx lr`).
    #    RAM cache 0x14208080 is referenced exclusively at 0x08261F28 inside 0x08261EE0.
    # 2. When NVKEY 0xFB03 is absent on a fresh/reset bud, stock 605.27 caches POPUP_OFF=1
    #    and returns 0. Flip both missing-key fallbacks (0x0825B864 and 0x0825B8D8, sharing
    #    RAM cache 0x14207CA6) to cache 0 and return 1 from 0x0825B864.
    for address, original, replacement in (
        (0x08261EE0, '37b5114d',             '01207047'),
        (0x0825B8B6, '2e700022a9f0edfc0020', '00222a70a9f0edfc0120'),
        (0x0825B912, '25700022',             '00222270'),
    ):
        i = address - BASE
        old, new = bytes.fromhex(original), bytes.fromhex(replacement)
        require(len(old) == len(new) and raw[i:i + len(old)] == old,
                f'Unexpected popup fallback at {address:#010x}')
        raw[i:i + len(old)] = new


def patch_swipes(raw):
    # 605.27 volume click handler at 0x0824E2CC (r5 != 0 selects up).
    # Route non-limit up to prompt 0x2E (ROFS 0x010E), keep down on 0x32, min on 0x33, max on 0x34.
    for address, original, replacement in (
        (0x0824E2E8, '1cd134230021009368460123cde901110391adf80430',
                     '01d1342300e02e230021009368460123019302910391'),
        (0x0824E30A, 'efe7', 'f1e7'),
        (0x0824E326, 'e1e7', 'e3e7'),
    ):
        i = address - BASE
        old, new = bytes.fromhex(original), bytes.fromhex(replacement)
        require(len(old) == len(new) and raw[i:i + len(old)] == old,
                f'Unexpected volume click handler at {address:#010x}')
        raw[i:i + len(old)] = new


def patch_nvdm_names_and_version(raw):
    old_name, new_name = b'cc ultimate', b'AirPods'
    old_ver, new_ver = b'V310.1.605.27', VERSION_TAG

    # 1. Patch rodata strings (0x083136A4 "AirPods \0" and 0x083136AD "cc ultimate\0")
    #    and NAME_RESET (0x0825A830) hardcoded length immediates so both mode 0 and mode 1
    #    write exact 7-byte "AirPods" to NVKEY 0xF202 and 0xF203.
    mode1_str_off = 0x083136A4 - BASE
    mode0_str_off = 0x083136AD - BASE
    require(raw[mode1_str_off:mode1_str_off + 9] == b'AirPods \0',
            'Unexpected mode-1 name string at 0x083136A4')
    require(raw.count(old_name) == 4 and raw[mode0_str_off:mode0_str_off + 12] == old_name + b'\0',
            'Unexpected default name occurrences in 605.27')
    raw[mode1_str_off:mode1_str_off + 9] = b'AirPods\0\0'
    raw[mode0_str_off:mode0_str_off + 12] = b'AirPods\0\0\0\0\0'

    for address, original, replacement in (
        (0x0825A872, '0822', '0722'),  # mode 1 F202 write length: 8 -> 7
        (0x0825A87E, '0822', '0722'),  # mode 1 F203 write length: 8 -> 7
        (0x0825A8A8, '0b22', '0722'),  # mode 0 F202 write length: 11 -> 7
        (0x0825A8B2, '0b22', '0722'),  # mode 0 F203 write length: 11 -> 7
    ):
        i = address - BASE
        old, new = bytes.fromhex(original), bytes.fromhex(replacement)
        require(raw[i:i + len(old)] == old, f'Unexpected NAME_RESET length imm at {address:#010x}')
        raw[i:i + len(old)] = new

    # 2. Patch NVDM Mover 2 records (3901, F202, F203 -> "AirPods"; FC06 -> VERSION_TAG)
    changed = set()
    checked = 0
    sectors_parsed = []
    for sec_idx, sector in enumerate(range(NVDM_START, ROFS_START, 4096)):
        require(raw[sector:sector + 4] == b'NVDM', f'Bad NVDM sector {sec_idx}')
        parsed = []
        pos = sector + 12
        while pos < sector + 4096 and raw[pos] == 0xfc:
            hdr = bytearray(raw[pos:pos + 20])
            status, pnum, _, rsv2, off_f, g_len, i_len, size, _, typ, _, _ = struct.unpack(
                '<BBBBHBBHBBII', hdr
            )
            require(status == 0xfc and pnum == sec_idx and rsv2 == 0xff and typ == 1,
                    f'Unexpected NVDM header at {pos:#x}')
            require(off_f == pos - (sector + 12), f'Offset mismatch at {pos:#x}')
            names = bytes(raw[pos + 20:pos + 20 + g_len + i_len])
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            require(
                data_end + 2 <= sector + 4096
                and checksum(raw[pos:data_end]) == raw[data_end:data_end + 2],
                f'Bad record checksum at {pos:#x}',
            )
            payload = bytes(raw[data_start:data_end])
            checked += 1
            if payload == old_name:
                changed.add(names)
                payload = new_name
            elif names == b'AB15\x00FC06\0':
                require(payload == old_ver, f'Unexpected FC06 payload: {payload!r}')
                changed.add(names)
                payload = new_ver
            parsed.append((hdr, names, payload))
            pos = data_end + 2
        require(all(b == 0xff for b in raw[pos:sector + 4096]),
                f'Non-FF trailing bytes in NVDM sector {sec_idx}')
        sectors_parsed.append(parsed)

    last_active = max(i for i, recs in enumerate(sectors_parsed) if recs)
    overflow = []
    for sec_idx, sector in enumerate(range(NVDM_START, ROFS_START, 4096)):
        parsed = sectors_parsed[sec_idx]
        if sec_idx == last_active and overflow:
            parsed = parsed + overflow
            overflow = []
        rebuilt = bytearray(b'\xff' * 4096)
        rebuilt[:12] = raw[sector:sector + 12]
        cursor = 12
        for hdr, names, payload in parsed:
            rec_len = 20 + len(names) + len(payload) + 2
            if cursor + rec_len > 4096:
                require(sec_idx < last_active, f'NVDM sector {sec_idx} overflow ({cursor + rec_len} > 4096)')
                overflow.append((hdr, names, payload))
                continue
            hdr[1] = sec_idx
            struct.pack_into('<H', hdr, 4, cursor - 12)
            struct.pack_into('<H', hdr, 8, len(payload))
            rec = bytes(hdr) + names + payload
            ck = checksum(rec)
            end = cursor + len(rec) + 2
            rebuilt[cursor:end] = rec + ck
            cursor = end
        raw[sector:sector + 4096] = rebuilt
    require(not overflow, f'Unplaced NVDM overflow records: {len(overflow)}')

    require(
        checked == NVDM_RECORD_COUNT
        and changed == {b'AB15\x003901\0', b'AB15\x00F202\0', b'AB15\x00F203\0', b'AB15\x00FC06\0'}
        and old_name not in raw,
        f'Unexpected NVDM patch set: checked={checked} changed={changed}',
    )


def load_verified_ultra_rofs(rofs_source, cipher):
    data = rofs_source.read_bytes()
    rofs_len = BOUNDS[-1] - ROFS_START
    if len(data) == rofs_len and data[:4] == b'ROFS':
        rofs = data
    else:
        unpacked = unpack(data, cipher, expected_len=None, bounds=None)
        rofs = unpacked[-rofs_len:]
        require(rofs[:4] == b'ROFS', 'Extracted tail from FOTA source is not ROFS')
    require(digest(rofs).hex() == ULTRA_ROFS_SHA,
            f'ROFS SHA-256 mismatch: got {digest(rofs).hex()}, expected {ULTRA_ROFS_SHA}')
    return rofs


def build(src, rofs_source, dest, unpacked_out=None):
    original = src.read_bytes()
    require(digest(original).hex() == STOCK_605_27_FULL_SHA
            and original[:32].hex() == STOCK_605_27_HDR_SHA,
            'Input is not verified stock V310.1.605.27_fota.bin')
    cipher = Cipher(
        algorithms.AES(bytes.fromhex(os.environ['FOTA_KEY_HEX'])),
        modes.CBC(bytes.fromhex(os.environ['FOTA_IV_HEX'])),
    )
    raw = bytearray(unpack(original, cipher))
    require(digest(raw[ROFS_START:]).hex() == STOCK_ROFS_SHA,
            'Stock S605 ROFS SHA-256 mismatch')

    mp_payload, syms = compile_magicpairing()
    verify_aacp_stock_caps(raw)
    patch_magicpairing(raw, mp_payload, syms)
    patch_popup_default_on(raw)
    patch_swipes(raw)
    patch_nvdm_names_and_version(raw)
    raw[ROFS_START:] = load_verified_ultra_rofs(rofs_source, cipher)

    result = pack(original[:0x1000], raw, cipher)
    require(unpack(result, cipher) == raw, 'Cryptographic/LZMA round-trip mismatch')
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_bytes(result)
    if unpacked_out is not None:
        unpacked_out.write_bytes(raw)

    dsp_sha = digest(raw[BOUNDS[0]:BOUNDS[1]]).hex()
    cm4_sha = digest(raw[BOUNDS[1]:BOUNDS[2]]).hex()
    nvdm_sha = digest(raw[BOUNDS[2]:BOUNDS[3]]).hex()
    rofs_sha = digest(raw[BOUNDS[3]:BOUNDS[4]]).hex()
    print(f'Built {dest.name}: {len(result):,} bytes (MagicPairing {len(mp_payload):,} B / {CAVE_LEN:,} B cave)')
    print(f'  Header SHA-256: {result[:32].hex()}')
    print(f'  Full   SHA-256: {digest(result).hex()}')
    print(f'  DSP    SHA-256: {dsp_sha}')
    print(f'  CM4    SHA-256: {cm4_sha}')
    print(f'  NVDM   SHA-256: {nvdm_sha}')
    print(f'  ROFS   SHA-256: {rofs_sha}')


if __name__ == '__main__':
    args = [Path(a) for a in sys.argv[1:]]
    require(len(args) in (3, 4),
            'Usage: build_airpods4_605_ultra.py <stock_605_fota> <ultra_rofs_or_fota> <out_fota> [out_unpacked]')
    build(*args)
