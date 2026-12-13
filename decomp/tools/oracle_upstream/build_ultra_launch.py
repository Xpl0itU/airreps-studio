# ORACLE — NOT A BUILD PATH. Upstream's patch builder, demoted
# 2026-12-13 (Task AD): see README.md in this directory. The source
# build of record is decomp/tools/build_segment.py.
"""Offline AirPods Pro 3 V7 TB (S865 / AB1571AM) V310.1.865.10.ULTRA builder.

Inputs:
  1. Stock V310.1.865.10_fota.bin (verified against official FlyCC SHA-256)
  2. Directory containing AirPods Pro chime sources and deep volume click WAVs
  3. Output path for V310.1.865.10_ultra_fota.bin
  4. Optional output path for unpacked firmware image (for Unicorn ARM verification)

Supply the local FOTA packer's FOTA_KEY_HEX and FOTA_IV_HEX through the environment.
Requires cryptography and ffmpeg. Never connects to hardware or edits catalog files.

Verified patches over stock V310.1.865.10 (all addresses verified from 865.10 disassembly):
  1. Unconditional 0xFC04 Apple-mode gate unlock at 0x8263b0c (`movs r0, #1; bx lr`)
     so Mover 2 wiping NVDM never locks popup OFF.
  2. Default-ON popup fallback at 0x825ce06 / 0x825ce62 when NVKEY 0xFB03 is absent
     (preserves explicit 0xFB03=0 ON, 0xFB03=1 OFF, 0xFB03=2 conditional).
  3. Stock AACP 0x0002 capability packet at 0x830ae32 kept 100% untouched (retains
     capId 0x24=1, 0x25=1, and stock 0x19=1 so BTAudioHALPlugin stays on standard
     HFP/SCO 'tsco' mic transport for Live Translation).
  4. Directional volume swipe clicks at 0x824fe40 (+1 st up on prompt 0x2E / ROFS 0x010E,
     -1 st down on 0x32 / ROFS 0x0109, min 0x33 and max 0x34 preserved for A2DP 0..127 and HFP 0..15).
  5. All 4 Bluetooth default name occurrences ("cc ultimate") updated to "AirPods Pro"
     (rodata 0x831788c + NVDM 3901/F202/F203 with recalculated checksums).
  6. Consistent firmware version "V310.1.865.10.ULTRA.v1.4.1" in both TLV 0x0013 and NVDM 0xFC06
     so AirReps Studio and RACE 0x1C07 identify the build cleanly as S865 ULTRA v1.4.1.
  7. 14 AirPods Pro ROFS audio upgrades: 10 level-matched 48 kHz mono chimes + deep max/min
     volume clicks + directional +1 st up / -1 st down clicks, with Airoha-safe leading/trailing
     silence framing and smooth quarter-sine fade-outs (prevents DAC ramp-up and EOF truncation
     cuts), and updated en-US.bin / zh-TW.bin.
"""
import hashlib
import lzma
import os
from pathlib import Path
import struct
import sys

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

from build_pro2_705_ultra import (
    CHIME_MAP,
    entries,
    require,
    transcode_chime,
)

BASE = 0x08122000  # CM4 mover1 at raw 0x0A8000 loads at flash 0x081CA000
NVDM_START = 0x245000
ROFS_START = 0x265000
BOUNDS = (0x000000, 0x0A8000, NVDM_START, ROFS_START, 0x297000)

STOCK_865_10_SHA = '47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615'
VERSION_TAG = b'V310.1.865.10.ULTRA.v1.4.2'  # 26 bytes + NUL = 27 <= 28-byte TLV 0x0013 & 0xFC06 buffer


def digest(data):
    return hashlib.sha256(data).digest()


def mover_hashes(raw):
    return b''.join(digest(raw[a:b]) for a, b in zip(BOUNDS, BOUNDS[1:]))


def unpack(package, cipher):
    require(digest(package[0x100:]) == package[:32], 'Bad package header SHA-256')
    payload_off, payload_len = struct.unpack_from('<II', package, 0x106)
    require((payload_off, payload_len) == (0x1000, len(package) - 0x1000), 'Bad payload size')
    dec = cipher.decryptor()
    payload = dec.update(package[payload_off:]) + dec.finalize()
    raw = lzma.decompress(payload, format=lzma.FORMAT_ALONE)
    require(len(raw) == BOUNDS[-1], f'Unexpected unpacked length {len(raw):#x}')
    require(mover_hashes(raw) == package[0x16e:0x1ee], 'Mover SHA-256 mismatch')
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
    # Firmware 0x81e64c0 restarts even/odd byte indexing at each of the three sections.
    names_end = 20 + record[6] + record[7]
    sections = (record[1:20], record[20:names_end], record[names_end:])
    return bytes(sum(sum(b[k::2]) for b in sections) % 256 for k in (0, 1))


def verify_aacp_stock_caps(raw):
    # Keep stock AACP 0x0002 capabilities packet at 0x0830ae32 untouched:
    # capId 0x24=1 & 0x25=1 satisfy personalTranslatorCapability while stock 0x19=1
    # avoids switching BTAudioHALPlugin far-field mic transport from HFP/SCO ('tsco')
    # to Apple's proprietary H2 'tamp' transport (capId 0x36).
    pkt_off = 0x0830ae32 - BASE
    slot_off = 0x0830ae8c - BASE
    require(raw[pkt_off:pkt_off + 7] == bytes.fromhex('04000400020027'),
            'Unexpected 865.10 AACP 0x0002 capabilities header')
    require(raw[slot_off - 8:slot_off + 4] == bytes.fromhex('240125012101220119012801'),
            'Unexpected 865.10 AACP 0x0002 tail sequence')


def patch_popup_default_on(raw):
    # 1. Unlock the 0xFC04 Apple-mode gate at 0x8263b0c unconditionally (`movs r0, #1; bx lr`).
    #    Mover 2 overwrites NVDM at 0x408000 without 0xFC04, and stock FlyCC 865.10 buds
    #    often lack 0xFC04=0x7A — leaving 0x8263b0c gated caused popup to stay locked OFF and
    #    made Studio report "earbuds ignored the popup write" even after flashing ULTRA.
    #    RAM cache 0x142082f0 is referenced exclusively inside 0x8263b0c (verified from binary).
    # 2. When NVKEY 0xFB03 is absent on a fresh/reset bud, stock 865.10 caches POPUP_OFF=1
    #    and returns 0 (popup disabled). Flip both missing-key fallbacks (0x825cdb4 and
    #    0x825ce28, which share RAM cache 0x14207d1d) to cache 0 and return 1 from 0x825cdb4.
    for address, original, replacement in (
        (0x8263b0c, '73b5114c',             '01207047'),
        (0x825ce06, '2e700022acf029fa0020', '00222a70acf029fa0120'),
        (0x825ce62, '25700022',             '00222270'),
    ):
        i = address - BASE
        old, new = bytes.fromhex(original), bytes.fromhex(replacement)
        require(len(old) == len(new) and raw[i:i + len(old)] == old,
                f'Unexpected popup fallback at {address:#x}')
        raw[i:i + len(old)] = new


def patch_swipes(raw):
    # 865.10 volume swipe handler at 0x824fe24 (r5 != 0 selects up).
    # Route non-limit up to new prompt 0x2E, keep down on 0x32, min on 0x33, max on 0x34.
    for address, original, replacement in (
        (0x824fe40, '1cd134230021009368460123cde901110391adf80430',
                    '01d1342300e02e230021009368460123019302910391'),
        (0x824fe62, 'efe7', 'f1e7'),  # minimum (0x33) -> shared request at 0x824fe48
        (0x824fe7e, 'e1e7', 'e3e7'),  # down (0x32) -> shared request at 0x824fe48
    ):
        i = address - BASE
        old, new = bytes.fromhex(original), bytes.fromhex(replacement)
        require(len(old) == len(new) and raw[i:i + len(old)] == old,
                f'Unexpected swipe handler at {address:#x}')
        raw[i:i + len(old)] = new


def patch_nvdm_names_and_version(raw):
    old_name, new_name = b'cc ultimate', b'AirPods Pro'
    old_ver, new_ver = b'V310.1.865.10', VERSION_TAG
    rodata_off = 0x1F588C  # flash 0x831788c
    require(raw.count(old_name) == 4 and raw[rodata_off:rodata_off + 12] == old_name + b'\0',
            'Unexpected default name occurrences')
    raw[rodata_off:rodata_off + 11] = new_name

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
        checked == 320
        and changed == {b'AB15\x003901\0', b'AB15\x00F202\0', b'AB15\x00F203\0', b'AB15\x00FC06\0'}
        and old_name not in raw,
        f'Unexpected NVDM patch set: checked={checked} changed={changed}',
    )


def patch_rofs(raw, chimes_dir):
    replacements = {}
    for rofs_name, spec in CHIME_MAP.items():
        src_name, *params = spec
        replacements[rofs_name.encode('ascii')] = transcode_chime(
            chimes_dir / src_name, *params
        )
    slide_wav = chimes_dir / 'slide_normal.wav'
    click_down = transcode_chime(slide_wav, -11.0, 80, 0, 90, 0, 20, 40, 65, semitones=-1)
    click_up = transcode_chime(slide_wav, -11.0, 80, 0, 90, 0, 20, 40, 65, semitones=1)
    replacements[b'YFY_NT_Slide_Normal.mp3'] = click_down

    files = []
    extra = None
    for entry, content in entries(raw[ROFS_START:]):
        name = bytes(entry[4:36].split(b'\0')[0])
        if name in replacements:
            content = replacements[name]
        if name == b'YFY_NT_Slide_Normal.mp3':
            extra = entry.copy()
            struct.pack_into('<H', extra, 0, 0x010e)
            extra[4:36] = b'YFY_NT_Slide_Up.mp3\0'.ljust(32, b'\xff')
        if name == b'vpConfig.bin':
            require(extra is not None, 'Missing YFY_NT_Slide_Normal.mp3 template')
            files.append((extra, click_up))  # keep resource IDs sorted
        if name in (b'en-US.bin', b'zh-TW.bin'):
            require(content[0] == 56 and content.count(b'\x29\0\x2f') == 1,
                    f'Unexpected voice prompt table {name!r}')
            new_id = b'\x2e\x01\x0e\x01' if name == b'en-US.bin' else b'\x2e\0'
            content = bytes([content[0] + 1]) + content[1:].replace(
                b'\x29\0\x2f', b'\x29\0' + new_id + b'\x2f'
            )
        files.append((entry, content))

    rofs_len = BOUNDS[-1] - ROFS_START
    out = bytearray(b'\xff' * rofs_len)
    pos = 16 + 72 * len(files)
    for index, (entry, content) in enumerate(files):
        pos = (pos + 3) & ~3
        require(pos + len(content) <= rofs_len, f'ROFS overflow at index {index}')
        struct.pack_into('<II', entry, 40, pos, len(content))
        out[16 + 72 * index:16 + 72 * (index + 1)] = entry
        out[pos:pos + len(content)] = content
        pos += len(content)
    used = (pos + 4095) & ~4095
    struct.pack_into('<4sIII', out, 0, b'ROFS', used, used, len(files))
    require(list(entries(out)) == files and len(files) == 35, 'ROFS round-trip failed')
    raw[ROFS_START:] = out
    print(f'ROFS packed: {pos:,} B / {rofs_len:,} B ({rofs_len - pos:,} B free, used_4k={used:#x}, files={len(files)})')


def build(src, chimes_dir, dest, unpacked_out=None):
    original = src.read_bytes()
    require(digest(original).hex() == STOCK_865_10_SHA, 'Input is not verified stock V310.1.865.10_fota.bin')
    cipher = Cipher(
        algorithms.AES(bytes.fromhex(os.environ['FOTA_KEY_HEX'])),
        modes.CBC(bytes.fromhex(os.environ['FOTA_IV_HEX'])),
    )
    raw = bytearray(unpack(original, cipher))
    verify_aacp_stock_caps(raw)
    patch_popup_default_on(raw)
    patch_swipes(raw)
    patch_nvdm_names_and_version(raw)
    patch_rofs(raw, chimes_dir)

    result = pack(original[:0x1000], raw, cipher)
    require(unpack(result, cipher) == raw, 'Cryptographic/LZMA round-trip mismatch')
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_bytes(result)
    if unpacked_out is not None:
        unpacked_out.write_bytes(raw)
    cm4_sha = digest(raw[BOUNDS[1]:BOUNDS[2]]).hex()
    rofs_sha = digest(raw[BOUNDS[3]:BOUNDS[4]]).hex()
    print(f'Built {dest.name}: {len(result):,} bytes')
    print(f'  Header SHA-256: {result[:32].hex()}')
    print(f'  Full   SHA-256: {digest(result).hex()}')
    print(f'  CM4    SHA-256: {cm4_sha}')
    print(f'  ROFS   SHA-256: {rofs_sha}')


if __name__ == '__main__':
    args = [Path(a) for a in sys.argv[1:]]
    require(len(args) in (3, 4), 'Usage: build_ultra_launch.py <stock_fota> <chimes_dir> <out_fota> [out_unpacked]')
    build(*args)
