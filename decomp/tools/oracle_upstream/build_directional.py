# ORACLE — NOT A BUILD PATH. Upstream's experimental candidate
# builder, demoted 2026-12-13 (Task AD): see README.md in this
# directory.
"""Offline 865.10 Ultra candidate. Inputs: known click FOTA, original WAV, new output path.
Supply the existing local packer's FOTA_KEY_HEX and FOTA_IV_HEX through the environment.
Requires cryptography and ffmpeg. Never connects to hardware or updates the catalog.
"""
import hashlib
import lzma
import os
from pathlib import Path
import struct
import subprocess
import sys

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

BASE = 0x8122000
ROFS = 0x265000
BOUNDS = (0, 0xA8000, 0x245000, ROFS, 0x297000)
CLICK_SHA = '48e7628411705207e28cdb2d862da7ed1475bc5143227137b0aac3f26f34b147'
WAV_SHA = '8205b2200052b065a4a2eb97e7fd5c71234fe654a30d5b1b6676e75df07c17d5'


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).digest()


def mover_hashes(raw):
    return b''.join(digest(raw[a:b]) for a, b in zip(BOUNDS, BOUNDS[1:]))


def unpack(package, cipher):
    require(digest(package[256:]) == package[:32], 'Bad package hash')
    require(struct.unpack_from('<II', package, 0x106) == (4096, len(package)-4096), 'Bad size')
    dec = cipher.decryptor()
    payload = dec.update(package[4096:]) + dec.finalize()
    raw = lzma.decompress(payload, format=lzma.FORMAT_ALONE)
    require(len(raw) == BOUNDS[-1] and mover_hashes(raw) == package[0x16e:0x1ee], 'Bad mover')
    return raw


def pack(header, raw, cipher):
    compressed = lzma.compress(raw, format=lzma.FORMAT_RAW, filters=[
        dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2, dict_size=0x4000)])
    stream = struct.pack('<BIQ', 0x5d, 0x4000, len(raw)) + compressed
    enc = cipher.encryptor()
    body = enc.update(stream + b'\xff' * (-len(stream) % 256)) + enc.finalize()
    hdr = bytearray(header)
    struct.pack_into('<I', hdr, 0x10a, len(body))
    hdr[0x112:0x12e] = b'V310.1.865.10.DIR1\0'.ljust(28, b'\xff')
    hdr[0x16e:0x1ee] = mover_hashes(raw)
    hdr[:32] = digest(hdr[256:] + body)
    return bytes(hdr) + body


def checksum(record):
    # Firmware 0x81e64c0 restarts even/odd indexing at each of three calls.
    names_end = 20 + record[6] + record[7]
    sections = (record[1:20], record[20:names_end], record[names_end:])
    return bytes(sum(sum(b[k::2]) for b in sections) % 256 for k in (0, 1))


def patch_names(raw):
    old, new = b'cc ultimate', b'AirPods Pro'
    require(raw.count(old) == 4 and raw[0x1f588c:0x1f5898] == old+b'\0', 'Unexpected defaults')
    # Both mode branches copy exactly eleven bytes into F202 and F203.
    raw[0x1f588c:0x1f5897] = new
    changed = set()
    checked = 0
    for sector in range(BOUNDS[2], ROFS, 4096):
        require(raw[sector:sector+4] == b'NVDM', 'Bad sector')
        start = sector + 12
        while start < sector + 4096 and raw[start] == 0xfc:
            size = struct.unpack_from('<H', raw, start+8)[0]
            data = start + 20 + raw[start+6] + raw[start+7]
            end = data + size
            require(end+2 <= sector+4096 and checksum(raw[start:end]) == raw[end:end+2],
                    f'Bad record at {start:#x}')
            checked += 1
            if raw[data:end] == old:
                changed.add(bytes(raw[start+20:data]))
                raw[data:end] = new
                raw[end:end+2] = checksum(raw[start:end])
            start = end + 2
    require(checked == 320 and changed == {b'AB15\x003901\0', b'AB15\x00F202\0', b'AB15\x00F203\0'}
            and old not in raw, 'Unexpected name records')


def patch_swipes(raw):
    # r5 != 0 selects up. Route non-limit up to new prompt 2E, down stays 32.
    # Compact the identical 16-byte request {id,1,0,0} to free two instructions.
    # Both audio paths retain their original minimum (33) / maximum (34) tests.
    for address, original, replacement in (
        (0x824fe40, '1cd134230021009368460123cde901110391adf80430',
         '01d1342300e02e230021009368460123019302910391'),
        (0x824fe62, 'efe7', 'f1e7'),  # minimum -> shared request at FE48
        (0x824fe7e, 'e1e7', 'e3e7'),  # down -> shared request at FE48
    ):
        i = address - BASE
        old, new = bytes.fromhex(original), bytes.fromhex(replacement)
        require(len(old) == len(new) and raw[i:i+len(old)] == old, 'Unexpected swipe handler')
        raw[i:i+len(old)] = new


def click(wav, semitones):
    rate = round(48000 * 2**(semitones/12))
    filters = (f'pan=mono|c0=0.5*c0+0.5*c1,asetrate={rate},aresample=48000,'
               'silenceremove=start_periods=1:start_duration=0:start_threshold=-52dB,'
               'areverse,silenceremove=start_periods=1:start_duration=0:start_threshold=-55dB,areverse,'
               'volume=0.328,alimiter=limit=0.95')
    return subprocess.check_output(['ffmpeg', '-v', 'error', '-i', str(wav), '-af', filters,
                                    '-c:a', 'libmp3lame', '-b:a', '96k', '-write_xing', '0',
                                    '-id3v2_version', '0', '-f', 'mp3', 'pipe:1'])


def entries(rofs):
    count = struct.unpack_from('<I', rofs, 12)[0]
    for i in range(count):
        pos = 16 + 72*i
        entry = bytearray(rofs[pos:pos+72])
        offset, size = struct.unpack_from('<II', entry, 40)
        yield entry, bytes(rofs[offset:offset+size])


def patch_audio(raw, up, down):
    files = []
    for entry, content in entries(raw[ROFS:]):
        name = entry[4:36].split(b'\0')[0]
        if name == b'YFY_NT_Slide_Normal.mp3':
            content = down
            extra = entry.copy()
            struct.pack_into('<H', extra, 0, 0x10e)
            extra[4:36] = b'YFY_NT_Slide_Up.mp3\0'.ljust(32, b'\xff')
        if name == b'vpConfig.bin':
            files.append((extra, up))  # keep resource IDs sorted
        if name in (b'en-US.bin', b'zh-TW.bin'):
            # Insert the unused ID between 29 and 2F, preserve all existing prompts.
            require(content[0] == 56 and content.count(b'\x29\0\x2f') == 1,
                    'Unexpected voice table')
            new_id = b'\x2e\x01\x0e\x01' if name == b'en-US.bin' else b'\x2e\0'
            content = bytes([content[0]+1]) + content[1:].replace(b'\x29\0\x2f', b'\x29\0'+new_id+b'\x2f')
        files.append((entry, content))
    out = bytearray(b'\xff' * (BOUNDS[-1]-ROFS))
    pos = 16 + 72*len(files)
    for index, (entry, content) in enumerate(files):
        pos = (pos+3) & ~3
        require(pos + len(content) <= len(out), 'ROFS overflow')
        struct.pack_into('<II', entry, 40, pos, len(content))
        out[16+72*index:16+72*(index+1)] = entry
        out[pos:pos+len(content)] = content
        pos += len(content)
    used = (pos+4095) & ~4095
    struct.pack_into('<4sIII', out, 0, b'ROFS', used, used, len(files))
    require(list(entries(out)) == files and len(files) == 35, 'ROFS round trip failed')
    raw[ROFS:] = out


def build(src, wav, dest):
    original = src.read_bytes()
    require(digest(original).hex() == CLICK_SHA and digest(wav.read_bytes()).hex() == WAV_SHA,
            'Requires original Ultra click build and its source click')
    cipher = Cipher(algorithms.AES(bytes.fromhex(os.environ['FOTA_KEY_HEX'])),
                    modes.CBC(bytes.fromhex(os.environ['FOTA_IV_HEX'])))
    raw = bytearray(unpack(original, cipher))
    patch_names(raw)
    patch_swipes(raw)
    patch_audio(raw, click(wav, 1), click(wav, -1))
    result = pack(original[:4096], raw, cipher)
    require(unpack(result, cipher) == raw, 'Mismatch after packaging')
    with dest.open('xb') as f:
        f.write(result)
    print(f'{len(result)} bytes, SHA-256 {digest(result).hex()}')


if __name__ == '__main__':
    build(*(Path(arg) for arg in sys.argv[1:]))
