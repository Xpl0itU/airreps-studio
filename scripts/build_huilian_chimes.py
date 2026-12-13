#!/usr/bin/env python3
"""
Huilian (StarFun / SmartLinkCore SL6801) `.up` firmware unpacker, validator,
and zero-code-edit 48 kHz AirPods Pro Chime Pack repackager for AirReps Studio.

Verified against:
  - StarFun `libuparser-lib.so` (`up_init_bytes`, `up_partition_set`, `up_save`)
  - SL6801 ARM Cortex-M `HLKJ` bootloader (`0x00860000`) & `OTAP` (`0x00804c40`)
  - Official StarFun `.up` stock images (2 MB & 1 MB flash families)
"""

from __future__ import annotations

import argparse
import glob
import hashlib
import io
import os
import struct
import wave
from dataclasses import dataclass
from typing import Dict, List, Optional, Tuple

CONFIG_HEADER_LEN = 256
SECTOR_SIZE = 0x1000
TONE_DIR_SIZE = 0x400
IMMUTABLE_PARTITIONS = {"FIRM", "OTAP", "PSMP"}


def crc16_ccitt(data: bytes, init: int = 0xFFFF) -> int:
    """CRC-16/CCITT-FALSE (poly 0x1021, init 0xFFFF, MSB-first, no final XOR)."""
    crc = init & 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            if crc & 0x8000:
                crc = ((crc << 1) ^ 0x1021) & 0xFFFF
            else:
                crc = (crc << 1) & 0xFFFF
    return crc


def align_up(value: int, alignment: int = SECTOR_SIZE) -> int:
    rem = value % alignment
    return value if rem == 0 else value + (alignment - rem)


@dataclass
class UpPartition:
    tag: str
    offset: int
    length: int
    crc: int
    data: Optional[bytes]  # None for external/NV regions past EOF (e.g. PSMP)


@dataclass
class UpPackage:
    config_header: bytearray
    body_prefix: bytes  # body[0 : index_pos] (HLKJ boot header + bootloader + pad)
    index_pos: int
    version: int
    index_reserved: Tuple[int, int]
    partitions: List[UpPartition]
    body_size: int  # total flash body size (usually == otap.offset + otap.length)

    @property
    def chip_id(self) -> str:
        return (
            self.config_header[0x16:0x30]
            .split(b"\x00", 1)[0]
            .decode("ascii", "replace")
        )

    @property
    def flash_flag(self) -> int:
        return struct.unpack_from("<I", self.body_prefix, 0x2C)[0]

    def get_partition(self, tag: str) -> Optional[UpPartition]:
        for p in self.partitions:
            if p.tag == tag:
                return p
        return None

    def extract_product_mode(self) -> Optional[str]:
        firm = self.get_partition("FIRM")
        if not firm or not firm.data:
            return None
        pos = firm.data.find(b"product_mode\x00")
        if pos == -1:
            return None
        val = firm.data[pos + 13 : pos + 48].split(b"\x00", 1)[0]
        return val.decode("ascii", "replace") or None


def parse_up(raw: bytes) -> UpPackage:
    if len(raw) < CONFIG_HEADER_LEN + 0x3100:
        raise ValueError(f"File too small ({len(raw)} bytes)")
    hdr = bytearray(raw[:CONFIG_HEADER_LEN])
    if hdr[:6] != b"CONFIG":
        raise ValueError(f"Bad CONFIG magic: {hdr[:6]!r}")
    if hdr[0xFE:0x100] != b"\x55\xaa":
        raise ValueError(f"Bad CONFIG header trailer: {hdr[0xFE:0x100].hex()}")

    body = raw[CONFIG_HEADER_LEN:]
    hdr_body_len = struct.unpack_from("<I", hdr, 0x10)[0]
    if hdr_body_len != len(body):
        raise ValueError(
            f"Header body length mismatch: hdr={hdr_body_len} actual={len(body)}"
        )

    if body[:4] != b"HLKJ":
        raise ValueError(f"Bad HLKJ boot header magic: {body[:4]!r}")

    index_pos = struct.unpack_from("<I", body, 0x20)[0]
    if index_pos == 0 or (index_pos & 0xFFF) != 0:
        index_pos = 0x3000

    part_count, version, rsv1, rsv2 = struct.unpack_from("<IIII", body, index_pos)
    if not (2 <= part_count <= 64):
        raise ValueError(f"Invalid partition count: {part_count}")

    partitions: List[UpPartition] = []
    for i in range(1, part_count + 1):
        off = index_pos + i * 16
        tag = body[off : off + 4].decode("ascii")
        p_off, p_len, p_crc = struct.unpack_from("<III", body, off + 4)
        p_data = body[p_off : p_off + p_len] if p_off + p_len <= len(body) else None
        partitions.append(
            UpPartition(tag=tag, offset=p_off, length=p_len, crc=p_crc, data=p_data)
        )

    return UpPackage(
        config_header=hdr,
        body_prefix=body[:index_pos],
        index_pos=index_pos,
        version=version,
        index_reserved=(rsv1, rsv2),
        partitions=partitions,
        body_size=len(body),
    )


def pack_up(pkg: UpPackage, recompute_all_crcs: bool = True) -> bytes:
    """Serialize UpPackage back to `.up` bytes, preserving fixed OTAP/PSMP/HLKJ layout."""
    firm = pkg.get_partition("FIRM")
    otap = pkg.get_partition("OTAP")
    if firm is None or otap is None:
        raise ValueError("Missing required FIRM or OTAP partition")

    # Verify strict non-overlap and OTAP boundary safety
    index_len = (len(pkg.partitions) + 1) * 16
    if firm.offset < pkg.index_pos + index_len:
        raise ValueError("FIRM overlaps partition index table")

    body = bytearray(pkg.body_size)  # zero-filled (matches stock .up 0x00 gap fill)
    body[: pkg.index_pos] = pkg.body_prefix

    # Write partition data and verify boundaries
    prev_end = pkg.index_pos + index_len
    for p in pkg.partitions:
        if p.data is None:
            continue
        if len(p.data) != p.length:
            raise ValueError(
                f"Partition {p.tag} length mismatch: {len(p.data)} != {p.length}"
            )
        if p.offset < prev_end:
            raise ValueError(
                f"Partition {p.tag} at 0x{p.offset:x} overlaps previous end 0x{prev_end:x}"
            )
        if p.tag != "OTAP" and p.offset + p.length > otap.offset:
            raise ValueError(
                f"Partition {p.tag} (end 0x{p.offset + p.length:x}) overflows fixed OTAP boundary 0x{otap.offset:x}"
            )
        if p.offset + p.length > pkg.body_size:
            raise ValueError(
                f"Partition {p.tag} extends past body_size 0x{pkg.body_size:x}"
            )
        body[p.offset : p.offset + p.length] = p.data
        prev_end = align_up(p.offset + p.length, SECTOR_SIZE)

        if recompute_all_crcs:
            p.crc = crc16_ccitt(p.data)

    # Write partition index table
    struct.pack_into(
        "<IIII",
        body,
        pkg.index_pos,
        len(pkg.partitions),
        pkg.version,
        pkg.index_reserved[0],
        pkg.index_reserved[1],
    )
    for i, p in enumerate(pkg.partitions, start=1):
        off = pkg.index_pos + i * 16
        body[off : off + 4] = p.tag.encode("ascii")
        struct.pack_into("<III", body, off + 4, p.offset, p.length, p.crc)

    # Update CONFIG outer header
    hdr = bytearray(pkg.config_header)
    struct.pack_into("<I", hdr, 0x10, len(body))
    if recompute_all_crcs:
        struct.pack_into("<H", hdr, 0x14, crc16_ccitt(bytes(body)))

    return bytes(hdr) + bytes(body)


def verify_up(raw: bytes, allow_stock_firm_crc_drift: bool = False) -> Dict[str, object]:
    """Full integrity audit matching StarFun, HLKJ bootloader, and OTAP verifier."""
    pkg = parse_up(raw)
    hdr = raw[:CONFIG_HEADER_LEN]
    body = raw[CONFIG_HEADER_LEN:]

    errors: List[str] = []

    # 1. Outer CONFIG header CRC
    hdr_crc = struct.unpack_from("<H", hdr, 0x14)[0]
    calc_body_crc = crc16_ccitt(body)
    if hdr_crc != calc_body_crc and not allow_stock_firm_crc_drift:
        errors.append(
            f"CONFIG crc@0x14 mismatch: stored=0x{hdr_crc:04x} calc=0x{calc_body_crc:04x}"
        )

    # 2. HLKJ boot header & bootloader CRCs
    boot_off, boot_len, boot_crc = struct.unpack_from("<3I", body, 0x0C)
    hlkj_crc = struct.unpack_from("<I", body, 0x5C)[0]
    if crc16_ccitt(body[boot_off : boot_off + boot_len]) != boot_crc:
        errors.append("HLKJ bootloader CRC mismatch")
    if crc16_ccitt(body[:0x5C]) != hlkj_crc:
        errors.append("HLKJ header CRC mismatch")

    # 3. Partition CRCs & FIRM/OTAP 48-byte bootstrap CRCs
    for p in pkg.partitions:
        if p.data is None:
            continue
        calc = crc16_ccitt(p.data)
        if calc != p.crc and not (allow_stock_firm_crc_drift and p.tag == "FIRM"):
            errors.append(
                f"Partition {p.tag} CRC mismatch: stored=0x{p.crc:04x} calc=0x{calc:04x}"
            )
        if p.tag in ("FIRM", "OTAP"):
            h48 = struct.unpack_from("<12I", p.data, 0)
            boot4k_crc = crc16_ccitt(p.data[0x30 : 0x30 + h48[6]])
            if boot4k_crc != h48[7]:
                errors.append(
                    f"{p.tag} 48B bootstrap CRC mismatch: stored=0x{h48[7]:04x} calc=0x{boot4k_crc:04x}"
                )

    # 4. OTA wire CRC-16/CCITT (sent in 55 AA 82 and verified on-bud by 55 AA 84)
    otap = pkg.get_partition("OTAP")
    assert otap is not None
    ota_region = body[pkg.index_pos : otap.offset]
    ota_crc16 = crc16_ccitt(ota_region)

    if errors:
        raise ValueError("; ".join(errors))

    return {
        "chip_id": pkg.chip_id,
        "product_mode": pkg.extract_product_mode(),
        "version": pkg.version,
        "file_size": len(raw),
        "flash_mb": 2 if otap.offset >= 0x100000 else 1,
        "index_pos": pkg.index_pos,
        "otap_pos": otap.offset,
        "ota_region_len": len(ota_region),
        "ota_crc16": ota_crc16,
        "sha256": hashlib.sha256(raw).hexdigest(),
    }


def unpack_tone(tone_bytes: bytes) -> List[Tuple[str, bytes]]:
    """Parse Huilian TONE partition (0x400 directory + raw MP3/WAV payloads)."""
    if len(tone_bytes) < TONE_DIR_SIZE:
        raise ValueError("TONE partition smaller than 0x400 directory")
    pos = 0
    entries: List[Tuple[str, int]] = []
    while pos < TONE_DIR_SIZE:
        sz = struct.unpack_from("<I", tone_bytes, pos)[0]
        if sz == 0:
            break
        nul = tone_bytes.find(b"\x00", pos + 4, TONE_DIR_SIZE)
        if nul == -1:
            raise ValueError(f"Unterminated TONE entry filename at 0x{pos:x}")
        name = tone_bytes[pos + 4 : nul].decode("ascii")
        entries.append((name, sz))
        pos = nul + 1

    cur = TONE_DIR_SIZE
    out: List[Tuple[str, bytes]] = []
    for name, sz in entries:
        if cur + sz > len(tone_bytes):
            raise ValueError(f"TONE entry {name!r} extends past TONE partition end")
        out.append((name, tone_bytes[cur : cur + sz]))
        cur += sz
    if cur != len(tone_bytes):
        raise ValueError(
            f"TONE trailing bytes mismatch: parsed {cur}, total {len(tone_bytes)}"
        )
    return out


def pack_tone(entries: List[Tuple[str, bytes]]) -> bytes:
    """Serialize ordered (filename, payload) pairs into Huilian TONE archive."""
    directory = bytearray(TONE_DIR_SIZE)
    pos = 0
    for name, payload in entries:
        enc = name.encode("ascii") + b"\x00"
        if pos + 4 + len(enc) + 4 > TONE_DIR_SIZE:
            raise ValueError("TONE directory exceeds 0x400 bytes")
        struct.pack_into("<I", directory, pos, len(payload))
        directory[pos + 4 : pos + 4 + len(enc)] = enc
        pos += 4 + len(enc)
    return bytes(directory) + b"".join(payload for _, payload in entries)


def replace_partition_relocating(pkg: UpPackage, tag: str, new_data: bytes) -> None:
    """
    Replace a mutable partition (TONE, EQ2P, SENC, etc.) in place, relocating
    only subsequent mutable partitions on 4 KB boundaries while keeping FIRM,
    OTAP, and PSMP offsets strictly immutable.
    """
    if tag in IMMUTABLE_PARTITIONS:
        raise ValueError(f"Refusing to mutate protected partition {tag!r}")
    otap = pkg.get_partition("OTAP")
    if otap is None:
        raise ValueError("Missing OTAP partition")

    target_idx = next((i for i, p in enumerate(pkg.partitions) if p.tag == tag), None)
    if target_idx is None:
        raise ValueError(f"Partition {tag!r} not found")

    target = pkg.partitions[target_idx]
    old_alloc = align_up(target.length, SECTOR_SIZE)
    new_alloc = align_up(len(new_data), SECTOR_SIZE)
    delta = new_alloc - old_alloc

    target.data = new_data
    target.length = len(new_data)
    target.crc = crc16_ccitt(new_data)

    if delta != 0:
        for p in pkg.partitions[target_idx + 1 :]:
            if p.tag in IMMUTABLE_PARTITIONS:
                break
            p.offset += delta

    # Final boundary check against fixed OTAP offset
    for p in pkg.partitions:
        if p.tag in IMMUTABLE_PARTITIONS or p.data is None:
            continue
        if align_up(p.offset + p.length, SECTOR_SIZE) > otap.offset:
            raise ValueError(
                f"Relocated partition {p.tag} (aligned end 0x{align_up(p.offset + p.length, SECTOR_SIZE):x}) "
                f"exceeds fixed OTAP offset 0x{otap.offset:x}"
            )


def wav_to_mono16_pcm(wav_bytes: bytes, max_duration_ms: int = 120) -> bytes:
    """Convert stereo/mono 16-bit WAV into clean 16-bit Mono RIFF PCM WAV matching Huilian tplayer."""
    with wave.open(io.BytesIO(wav_bytes), "rb") as w:
        ch = w.getnchannels()
        sw = w.getsampwidth()
        sr = w.getframerate()
        frames = w.readframes(w.getnframes())
    if sw != 2 or ch not in (1, 2):
        raise ValueError(f"Unsupported WAV format: ch={ch} sw={sw}")
    samples = struct.unpack(f"<{len(frames) // 2}h", frames)
    if ch == 2:
        mono = [(samples[i] + samples[i + 1]) // 2 for i in range(0, len(samples), 2)]
    else:
        mono = list(samples)
    max_frames = int(sr * max_duration_ms / 1000)
    mono = mono[:max_frames]
    out_buf = io.BytesIO()
    with wave.open(out_buf, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(sr)
        w.writeframes(struct.pack(f"<{len(mono)}h", *mono))
    return out_buf.getvalue()


def build_chime_packs(
    stock_dir: str,
    ultra_dir: Optional[str],
    wav_dir: Optional[str],
    out_dir: str,
) -> None:
    os.makedirs(out_dir, exist_ok=True)
    stock_files = sorted(glob.glob(os.path.join(stock_dir, "*_stock.up")))
    if not stock_files:
        stock_files = sorted(glob.glob(os.path.join(stock_dir, "*.up")))
    if not stock_files:
        raise SystemExit(f"No .up files found in {stock_dir}")

    print("=== 1. ROUND-TRIP UNPACK / REPACK BYTE-EXACT TEST ===")
    for path in stock_files:
        name = os.path.basename(path)
        with open(path, "rb") as f:
            raw = f.read()
        pkg = parse_up(raw)

        # Round-trip TONE archive byte-for-byte
        tone_part = pkg.get_partition("TONE")
        assert tone_part and tone_part.data
        tone_entries = unpack_tone(tone_part.data)
        repacked_tone = pack_tone(tone_entries)
        assert repacked_tone == tone_part.data, f"TONE round-trip mismatch on {name}"

        # Round-trip whole .up container byte-for-byte
        repacked_exact = pack_up(pkg, recompute_all_crcs=False)
        assert repacked_exact == raw, f"Exact .up round-trip mismatch on {name}"

        # Also test clean recompute_all_crcs=True
        repacked_clean = pack_up(parse_up(raw), recompute_all_crcs=True)
        info = verify_up(repacked_clean, allow_stock_firm_crc_drift=False)
        stock_clean_match = repacked_clean == raw
        print(
            f"  PASS {name:38s} | chip={info['chip_id']} mode={str(info['product_mode']):10s} "
            f"| {info['flash_mb']}MB | chimes={len(tone_entries):2d} | exact_rt=True | clean_crc_eq_stock={stock_clean_match} "
            f"| ota_crc16=0x{info['ota_crc16']:04x}"
        )

    if not ultra_dir:
        return

    print("\n=== 2. 48 kHz AIRPODS PRO CHIME SWAP BUILD ===")
    mp3_map = {
        "noise.mp3": "YFY_NT_Noise_Anc_On.mp3",
        "pass_those.mp3": "YFY_NT_Noise_Trans.mp3",
        "close.mp3": "YFY_NT_Noise_Anc_Off.mp3",
        "adpt.mp3": "YFY_NT_Noise_Adaptive.mp3",
        "connected.mp3": "YFY_NT_Connect_or_InEar.mp3",
        "disconnected.mp3": "YFY_NT_Disconnected.mp3",
        "low_power.mp3": "YFY_NT_Low_Bat.mp3",
    }
    wav_map = {
        "slip.wav": "slide_normal.wav",
        "slip_max.wav": "slide_max.wav",
        "slip_min.wav": "slide_min.wav",
    }

    for path in stock_files:
        name = os.path.basename(path)
        with open(path, "rb") as f:
            raw = f.read()
        pkg = parse_up(raw)
        otap = pkg.get_partition("OTAP")
        orig_tone = pkg.get_partition("TONE")
        assert otap is not None and orig_tone is not None and orig_tone.data is not None
        orig_otap_off = otap.offset
        entries = unpack_tone(orig_tone.data)

        replaced: List[str] = []
        new_entries: List[Tuple[str, bytes]] = []
        for chime_name, chime_data in entries:
            if chime_name in mp3_map:
                src = os.path.join(ultra_dir, mp3_map[chime_name])
                if os.path.exists(src):
                    with open(src, "rb") as sf:
                        new_entries.append((chime_name, sf.read()))
                    replaced.append(chime_name)
                    continue
            if wav_dir and chime_name in wav_map:
                src = os.path.join(wav_dir, wav_map[chime_name])
                if os.path.exists(src):
                    with open(src, "rb") as wf:
                        mono_wav = wav_to_mono16_pcm(wf.read(), max_duration_ms=100)
                    new_entries.append((chime_name, mono_wav))
                    replaced.append(chime_name)
                    continue
            new_entries.append((chime_name, chime_data))

        new_tone_bytes = pack_tone(new_entries)
        orig_tone_len = orig_tone.length
        replace_partition_relocating(pkg, "TONE", new_tone_bytes)
        modded_raw = pack_up(pkg, recompute_all_crcs=True)
        mod_info = verify_up(modded_raw, allow_stock_firm_crc_drift=False)

        assert mod_info["otap_pos"] == orig_otap_off, "OTAP moved!"
        assert len(modded_raw) == len(raw), "Total .up file size changed!"
        if name.endswith("_stock.up"):
            out_name = name[: -len("_stock.up")] + "_ultra_chimes.up"
        else:
            out_name = f"MOD_ULTRA_{name}"
        out_path = os.path.join(out_dir, out_name)
        with open(out_path, "wb") as out_f:
            out_f.write(modded_raw)

        # Verify unpacked TONE matches what we packed
        re_pkg = parse_up(modded_raw)
        re_tone = re_pkg.get_partition("TONE")
        assert re_tone is not None and re_tone.data is not None
        re_entries = unpack_tone(re_tone.data)
        assert re_entries == new_entries

        eq2p = re_pkg.get_partition("EQ2P")
        assert eq2p is not None
        headroom = orig_otap_off - align_up(eq2p.offset + eq2p.length, SECTOR_SIZE)
        print(
            f"  PASS {out_name:38s} | swapped={len(replaced):2d}/{len(entries):2d} "
            f"| TONE {orig_tone_len}->{len(new_tone_bytes)} B ({len(new_tone_bytes)-orig_tone_len:+d} B) "
            f"| headroom_before_OTAP={headroom // 1024:4d} KB | ota_crc16=0x{mod_info['ota_crc16']:04x}"
        )


def main() -> None:
    ap = argparse.ArgumentParser(
        description="Huilian (StarFun SL6801) .up unpacker, verifier & 48 kHz Chime Pack builder"
    )
    ap.add_argument(
        "--stock-dir",
        default=os.path.join("public", "firmware"),
        help="Directory containing stock Huilian .up images",
    )
    ap.add_argument(
        "--ultra-dir",
        default=None,
        help="Optional directory of 48 kHz AirPods Pro MP3 chimes (e.g. public/chimes/ultra)",
    )
    ap.add_argument(
        "--wav-dir",
        default=None,
        help="Optional directory of mono/stereo WAV volume-click chimes",
    )
    ap.add_argument(
        "--out-dir",
        default=os.path.join("public", "firmware"),
        help="Output directory for generated *_ultra_chimes.up images",
    )
    args = ap.parse_args()
    build_chime_packs(args.stock_dir, args.ultra_dir, args.wav_dir, args.out_dir)


if __name__ == "__main__":
    main()
