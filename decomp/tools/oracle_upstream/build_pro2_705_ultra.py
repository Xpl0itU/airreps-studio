# ORACLE — NOT A BUILD PATH. Upstream's patch builder, demoted
# 2026-12-13 (Task AD): see README.md in this directory. The source
# build of record is decomp/tools/build_segment.py.
"""Offline AirPods Pro 2 V5.3 TB (S705 / AB1571AM) V310.1.705.59.ULTRA builder.

Inputs:
  1. Stock V310.1.705.59_fota.bin (verified against official FlyCC SHA-256)
  2. Directory containing AirPods Pro chime sources and deep volume click WAVs
  3. Output path for V310.1.705.59_ultra_fota.bin
  4. Optional output path for unpacked firmware image (for Unicorn ARM verification)

Supply the local FOTA packer's FOTA_KEY_HEX and FOTA_IV_HEX through the environment.
Requires cryptography and ffmpeg. Never connects to hardware or edits catalog files.

Verified patches over stock V310.1.705.59 (all addresses verified from 705.59 disassembly):
  1. Unconditional 0xFC04 Apple-mode gate unlock at 0x825fd84 (`movs r0, #1; bx lr`)
     so Mover 2 wiping NVDM never locks popup OFF.
  2. Default-ON popup fallback at 0x8259822 / 0x825987e when NVKEY 0xFB03 is absent
     (preserves explicit 0xFB03=0/0x71 ON, 0xFB03=1 OFF, 0xFB03=2 conditional).
  3. Stock AACP 0x0002 capability packet at 0x830310b kept 100% untouched (retains
     capId 0x24=1, 0x25=1, and stock 0x19=1 so BTAudioHALPlugin stays on standard
     HFP/SCO 'tsco' mic transport for Live Translation).
  4. Directional volume swipe clicks at 0x824c960 (+1 st up on prompt 0x2E / ROFS 0x010E,
     -1 st down on 0x32 / ROFS 0x0109, min 0x33 and max 0x34 preserved for A2DP 0..127 and HFP 0..15).
  5. All 4 Bluetooth default name occurrences ("cc ultimate") updated to "AirPods Pro"
     (rodata 0x830f7a0 + NVDM 3901/F202/F203 with recalculated checksums).
  6. Consistent firmware version "V310.1.705.59.ULTRA.v1.4.1" in both TLV 0x0013 and NVDM 0xFC06
     so AirReps Studio and RACE 0x1C07 identify the build cleanly as S705 ULTRA v1.4.1.
  7. 14 AirPods Pro ROFS audio upgrades: 10 level-matched 48 kHz mono chimes + deep max/min
     volume clicks + directional +1 st up / -1 st down clicks, with Airoha-safe leading/trailing
     silence framing and smooth quarter-sine fade-outs (prevents DAC ramp-up and EOF truncation
     cuts), and updated en-US.bin / zh-TW.bin.
"""
import hashlib
import lzma
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

BASE = 0x08122000  # CM4 mover1 at raw 0x0A8000 loads at flash 0x081CA000
NVDM_START = 0x23D000
ROFS_START = 0x25D000
BOUNDS = (0x000000, 0x0A8000, NVDM_START, ROFS_START, 0x28F000)

STOCK_705_59_SHA = '0fcdac7dcb2796e792811268cc6e22719f26db4f516f4b474ae1f727161d30d9'
VERSION_TAG = b'V310.1.705.59.ULTRA.v1.4.2'  # 26 bytes + NUL = 27 <= 28-byte TLV 0x0013 & 0xFC06 buffer

# Map ROFS slot -> (
#   src_name, target_peak_db, bitrate_kbps,
#   trim_start_ms, trim_end_ms, fade_in_ms, fade_out_ms, lead_pad_ms, trail_pad_ms
# )
# Leading silence clears Airoha AB1571AM DAC unmute / AWS prompt sync startup
# (stock Connect=115ms, Disconnect=140ms, ANC/status=57-368ms, Slide=48-87ms).
# Convex cubic (`cub`) fade-outs glide naturally into the noise floor (-75 dB -> -inf)
# instead of dropping abruptly at EOF, and 65-140ms trailing zero-coded MP3 frames
# prevent DSP MP3 EOF truncation (stock tail=45-200ms).
CHIME_MAP = {
    'YFY_NT_Connect_or_InEar.mp3': ('connect.mp3',     -9.0, 80,  48,  727, 4, 220, 90, 140),
    'YFY_NT_Disconnected.mp3':     ('disconnect.mp3',  -9.5, 80,  75,  712, 5, 220, 90, 140),
    'YFY_NT_Noise_Anc_On.mp3':     ('anc.mp3',         -6.5, 64, 182, 1038, 2, 100, 65,  90),
    'YFY_NT_Noise_Anc_Off.mp3':    ('ancoff.mp3',      -4.0, 64, 116,  949, 4, 100, 65,  90),
    'YFY_NT_Noise_Adaptive.mp3':   ('adaptiveanc.mp3', -6.5, 64,  15, 1166, 5, 160, 65, 100),
    'YFY_NT_Noise_Trans.mp3':      ('trasnparent.mp3', -4.5, 64,  80,  860, 4, 160, 65, 100),
    'YFY_NT_Low_Bat.mp3':          ('lowbattery.mp3',  -8.0, 64, 120, 1090, 2, 120, 65,  90),
    'mic-close-16kHz-16bit.mp3':   ('micmute.mp3',     -9.0, 64,  65,  330, 2,  25, 65,  80),
    'Failed.mp3':                  ('error.mp3',       -5.0, 64, 165,  615, 8,  60, 65,  80),
    'Doorbell.mp3':                ('findmy.mp3',      -6.5, 64,  90, 1330, 2,  35, 65,  80),
    'YFY_NT_Slide_Max.mp3':        ('slide_max.wav',   -8.0, 80,   0,   90, 0,  25, 40,  65),
    'YFY_NT_Slide_Min.mp3':        ('slide_min.wav',   -8.0, 80,   0,   90, 0,  25, 40,  65),
}


def require(ok, message):
    if not ok:
        raise ValueError(message)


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
    # Firmware 0x81e64b8 restarts even/odd byte indexing at each of the three sections.
    names_end = 20 + record[6] + record[7]
    sections = (record[1:20], record[20:names_end], record[names_end:])
    return bytes(sum(sum(b[k::2]) for b in sections) % 256 for k in (0, 1))


def measure_mono_peak(path, trim_start_ms, trim_end_ms):
    af = (
        f'pan=mono|c0=0.5*c0+0.5*c1,'
        f'atrim=start={trim_start_ms / 1000:.3f}:end={trim_end_ms / 1000:.3f},'
        'asetpts=PTS-STARTPTS,volumedetect'
    )
    p = subprocess.run(
        ['ffmpeg', '-i', str(path), '-ar', '48000', '-ac', '1', '-af', af, '-f', 'null', '-'],
        capture_output=True,
        text=True,
        check=True,
    )
    m = re.search(r'max_volume:\s*([-\d.]+)', p.stderr)
    return float(m.group(1)) if m else 0.0


def transcode_chime(
    src_path,
    target_peak_db,
    bitrate_kbps,
    trim_start_ms,
    trim_end_ms,
    fade_in_ms,
    fade_out_ms,
    lead_pad_ms,
    trail_pad_ms,
    semitones=0,
):
    cur_peak = measure_mono_peak(src_path, trim_start_ms, trim_end_ms)
    gain_db = target_peak_db - cur_peak
    dur_ms = trim_end_ms - trim_start_ms
    require(dur_ms > fade_in_ms + fade_out_ms, f'Invalid trim/fade window for {src_path.name}')

    filters = [
        'pan=mono|c0=0.5*c0+0.5*c1',
        'aresample=48000',
        f'atrim=start={trim_start_ms / 1000:.3f}:end={trim_end_ms / 1000:.3f}',
        'asetpts=PTS-STARTPTS',
    ]
    if fade_in_ms > 0:
        filters.append(f'afade=t=in:st=0:d={fade_in_ms / 1000:.3f}:curve=hsin')
    if fade_out_ms > 0:
        fade_out_st = (dur_ms - fade_out_ms) / 1000
        filters.append(f'afade=t=out:st={fade_out_st:.3f}:d={fade_out_ms / 1000:.3f}:curve=cub')
    if semitones != 0:
        rate = round(48000 * 2 ** (semitones / 12))
        filters.extend([f'asetrate={rate}', 'aresample=48000'])
    filters.extend([
        f'volume={gain_db:.2f}dB',
        'alimiter=limit=0.95',
        f'adelay={lead_pad_ms}:all=1',
        f'apad=pad_dur={trail_pad_ms / 1000:.3f}',
        'asetpts=N/SR/TB',
    ])
    af = ','.join(filters)

    with tempfile.TemporaryDirectory() as td:
        out_p = Path(td) / 'out.mp3'
        subprocess.run(
            [
                'ffmpeg', '-y', '-loglevel', 'error', '-i', str(src_path),
                '-ar', '48000', '-ac', '1', '-af', af,
                '-c:a', 'libmp3lame', '-b:a', f'{bitrate_kbps}k',
                '-write_xing', '0', '-id3v2_version', '0',
                str(out_p),
            ],
            check=True,
        )
        data = out_p.read_bytes()
        require(
            len(data) >= 4 and data[0] == 0xFF and (data[1] & 0xE0) == 0xE0,
            f'Unexpected non-MPEG header in {src_path.name}: {data[:4].hex()}',
        )
        return data


def entries(rofs):
    magic, _, _, count = struct.unpack_from('<4sIII', rofs, 0)
    require(magic == b'ROFS', 'Bad ROFS magic')
    for i in range(count):
        pos = 16 + 72 * i
        entry = bytearray(rofs[pos:pos + 72])
        offset, size = struct.unpack_from('<II', entry, 40)
        yield entry, bytes(rofs[offset:offset + size])


def verify_aacp_stock_caps(raw):
    # Keep stock AACP 0x0002 capabilities packet at 0x0830310b untouched:
    # capId 0x24=1 & 0x25=1 satisfy personalTranslatorCapability while stock 0x19=1
    # avoids switching BTAudioHALPlugin far-field mic transport from HFP/SCO ('tsco')
    # to Apple's proprietary H2 'tamp' transport (capId 0x36).
    pkt_off = 0x0830310b - BASE
    slot_off = 0x08303165 - BASE
    require(raw[pkt_off:pkt_off + 7] == bytes.fromhex('04000400020024'),
            'Unexpected 705.59 AACP 0x0002 capabilities header')
    require(raw[slot_off - 8:slot_off + 4] == bytes.fromhex('240125012101220119013101'),
            'Unexpected 705.59 AACP 0x0002 tail sequence')


def patch_popup_default_on(raw):
    # 1. Unlock the 0xFC04 Apple-mode gate at 0x825fd84 unconditionally (`movs r0, #1; bx lr`)
    #    so Mover 2 wiping NVDM (which omits 0xFC04) never locks popup OFF.
    #    RAM cache 0x14208680 is referenced exclusively inside 0x825fd84 (verified from binary).
    # 2. When NVKEY 0xFB03 is absent on a fresh/reset bud, stock 705.59 caches POPUP_OFF=1
    #    and returns 0. Flip both missing-key fallbacks (0x82597c8 and 0x8259844, sharing
    #    RAM cache 0x14207ccd) to cache 0 and return 1 from 0x82597c8.
    for address, original, replacement in (
        (0x825fd84, '37b5114d',             '01207047'),
        (0x8259822, '35700022a8f08ffd0020', '00223270a8f08ffd0120'),
        (0x825987e, '25700022',             '00222270'),
    ):
        i = address - BASE
        old, new = bytes.fromhex(original), bytes.fromhex(replacement)
        require(len(old) == len(new) and raw[i:i + len(old)] == old,
                f'Unexpected popup fallback at {address:#x}')
        raw[i:i + len(old)] = new


def patch_swipes(raw):
    # 705.59 volume swipe handler at 0x824c944 (r5 != 0 selects up).
    # Route non-limit up to new prompt 0x2E, keep down on 0x32, min on 0x33, max on 0x34.
    for address, original, replacement in (
        (0x824c960, '1cd134230021009368460123cde901110391adf80430',
                    '01d1342300e02e230021009368460123019302910391'),
        (0x824c982, 'efe7', 'f1e7'),  # minimum (0x33) -> shared request at 0x824c968
        (0x824c99e, 'e1e7', 'e3e7'),  # down (0x32) -> shared request at 0x824c968
    ):
        i = address - BASE
        old, new = bytes.fromhex(original), bytes.fromhex(replacement)
        require(len(old) == len(new) and raw[i:i + len(old)] == old,
                f'Unexpected swipe handler at {address:#x}')
        raw[i:i + len(old)] = new


def patch_nvdm_names_and_version(raw):
    old_name, new_name = b'cc ultimate', b'AirPods Pro'
    old_ver, new_ver = b'V310.1.705.59', VERSION_TAG
    rodata_off = 0x1ED7A0  # flash 0x830f7a0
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
    require(digest(original).hex() == STOCK_705_59_SHA, 'Input is not verified stock V310.1.705.59_fota.bin')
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
    require(len(args) in (3, 4), 'Usage: build_pro2_705_ultra.py <stock_fota> <chimes_dir> <out_fota> [out_unpacked]')
    build(*args)
