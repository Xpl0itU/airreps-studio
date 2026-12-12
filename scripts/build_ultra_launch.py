"""Offline 865.10 Ultra Launch candidate builder.

Inputs: known Ultra click FOTA (.bin), source click WAV, output path (.bin).
Supply the existing local packer's FOTA_KEY_HEX and FOTA_IV_HEX through the environment.
Requires cryptography and ffmpeg. Never connects to hardware or updates the catalog.

Verified patches over stock V310.1.865.10 (inherited from Ultra/DIR1 + Launch):
  1. iOS 26 popup restore at 0x8263b0c (inherited from Ultra click base).
  2. Default-ON popup fallback at 0x825ce06 / 0x825ce62 when NVKEY 0xFB03 is absent
     (preserves explicit 0xFB03=1 OFF, 0xFB03=0 ON, 0xFB03=2 conditional, and 0xFC04 gate).
  3. Directional volume swipe clicks (+1 st up on prompt 0x2E / 0x010E, -1 st down on 0x32,
     min 0x33 and max 0x34 preserved for both A2DP 0..127 and HFP 0..15).
  4. All 4 Bluetooth default name records fixed to "AirPods Pro" (0x831788c + 3901/F202/F203).
  5. Consistent firmware version "V310.1.865.10.ULTRA" in both TLV 0x0013 and NVDM 0xFC06
     so AirReps Studio and RACE 0x1C07 identify the patched build cleanly.
"""
import hashlib
import lzma
import os
from pathlib import Path
import struct
import sys

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

from build_directional import (
    BASE,
    BOUNDS,
    CLICK_SHA,
    ROFS,
    WAV_SHA,
    checksum,
    click,
    digest,
    mover_hashes,
    patch_audio,
    patch_swipes,
    require,
    unpack,
)

VERSION_TAG = b'V310.1.865.10.ULTRA'  # 19 bytes; fits 28-byte TLV 0x0013 & 0xFC06 buffer


def pack(header, raw, cipher):
    compressed = lzma.compress(raw, format=lzma.FORMAT_RAW, filters=[
        dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2, dict_size=0x4000)])
    stream = struct.pack('<BIQ', 0x5d, 0x4000, len(raw)) + compressed
    enc = cipher.encryptor()
    body = enc.update(stream + b'\xff' * (-len(stream) % 256)) + enc.finalize()
    hdr = bytearray(header)
    struct.pack_into('<I', hdr, 0x10a, len(body))
    require(len(VERSION_TAG) + 1 <= 28, 'Version tag too long for TLV 0x0013')
    hdr[0x112:0x12e] = (VERSION_TAG + b'\0').ljust(28, b'\xff')
    hdr[0x16e:0x1ee] = mover_hashes(raw)
    hdr[:32] = digest(hdr[256:] + body)
    return bytes(hdr) + body


def patch_aacp_live_translation(raw):
    # Replace unhandled no-op capId 0x19 (entry [34] of 100-byte AACP 0x0002 capabilities
    # packet at 0x0830ae32) with capId 0x36 (farFieldUplinkModernCapability /
    # PersonalHQTranslatorTransport). Preserves 100-byte length and numCaps=0x27.
    pkt_off = 0x0830ae32 - BASE
    slot_off = 0x0830ae8c - BASE
    require(raw[pkt_off:pkt_off + 7] == bytes.fromhex('04000400020027'),
            'Unexpected AACP 0x0002 capabilities header')
    require(raw[slot_off - 8:slot_off + 2] == bytes.fromhex('24012501210122011901'),
            'Unexpected AACP 0x0002 entry[30..34] sequence')
    raw[slot_off] = 0x36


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
        require(len(old) == len(new) and raw[i:i+len(old)] == old,
                f'Unexpected popup fallback at {address:#x}')
        raw[i:i+len(old)] = new


def patch_nvdm_names_and_version(raw):
    old_name, new_name = b'cc ultimate', b'AirPods Pro'
    old_ver, new_ver = b'V310.1.865.10', VERSION_TAG
    require(raw.count(old_name) == 4 and raw[0x1f588c:0x1f5898] == old_name + b'\0',
            'Unexpected default name occurrences')
    raw[0x1f588c:0x1f5897] = new_name

    changed = set()
    checked = 0
    for sec_idx, sector in enumerate(range(BOUNDS[2], ROFS, 4096)):
        require(raw[sector:sector+4] == b'NVDM', f'Bad NVDM sector {sec_idx}')
        # Parse every existing record in this sector before rewriting.
        parsed = []
        pos = sector + 12
        while pos < sector + 4096 and raw[pos] == 0xfc:
            hdr = bytearray(raw[pos:pos+20])
            status, pnum, _, rsv2, off_f, g_len, i_len, size, _, typ, _, _ = struct.unpack(
                '<BBBBHBBHBBII', hdr)
            require(status == 0xfc and pnum == sec_idx and rsv2 == 0xff and typ == 1,
                    f'Unexpected NVDM header at {pos:#x}')
            require(off_f == pos - (sector + 12), f'Offset mismatch at {pos:#x}')
            names = bytes(raw[pos+20:pos+20+g_len+i_len])
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            require(data_end + 2 <= sector + 4096
                    and checksum(raw[pos:data_end]) == raw[data_end:data_end+2],
                    f'Bad record checksum at {pos:#x}')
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
        require(all(b == 0xff for b in raw[pos:sector+4096]),
                f'Non-FF trailing bytes in NVDM sector {sec_idx}')

        # Repack sector cleanly with updated offsets, lengths, and checksums.
        rebuilt = bytearray(b'\xff' * 4096)
        rebuilt[:12] = raw[sector:sector+12]
        cursor = 12
        for hdr, names, payload in parsed:
            struct.pack_into('<H', hdr, 4, cursor - 12)
            struct.pack_into('<H', hdr, 8, len(payload))
            rec = bytes(hdr) + names + payload
            ck = checksum(rec)
            end = cursor + len(rec) + 2
            require(end <= 4096, f'NVDM sector {sec_idx} overflow ({end} > 4096)')
            rebuilt[cursor:end] = rec + ck
            cursor = end
        raw[sector:sector+4096] = rebuilt

    require(
        checked == 320
        and changed == {b'AB15\x003901\0', b'AB15\x00F202\0', b'AB15\x00F203\0', b'AB15\x00FC06\0'}
        and old_name not in raw,
        f'Unexpected NVDM patch set: checked={checked} changed={changed}',
    )


def build(src, wav, dest):
    original = src.read_bytes()
    require(digest(original).hex() == CLICK_SHA and digest(wav.read_bytes()).hex() == WAV_SHA,
            'Requires original Ultra click build and its source click WAV')
    cipher = Cipher(algorithms.AES(bytes.fromhex(os.environ['FOTA_KEY_HEX'])),
                    modes.CBC(bytes.fromhex(os.environ['FOTA_IV_HEX'])))
    raw = bytearray(unpack(original, cipher))
    patch_aacp_live_translation(raw)
    patch_popup_default_on(raw)
    patch_nvdm_names_and_version(raw)
    patch_swipes(raw)
    patch_audio(raw, click(wav, 1), click(wav, -1))
    result = pack(original[:4096], raw, cipher)
    require(unpack(result, cipher) == raw, 'Mismatch after packaging')
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_bytes(result)
    print(f'{len(result)} bytes, header SHA-256 {result[:32].hex()}, full SHA-256 {digest(result).hex()}')


if __name__ == '__main__':
    build(*(Path(arg) for arg in sys.argv[1:]))
