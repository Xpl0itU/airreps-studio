# ORACLE — NOT A BUILD PATH. Upstream's pack builder, demoted
# 2026-12-13 (Task AD): see README.md in this directory (exception
# E-MAX).
"""Offline Airoha AB1561M / AB1562x / AB1563E Chime & Identity Pack builder.

Builds verified zero-code-patch custom firmwares for:
  AirPods Max TB:
    - AirPods Max V3 Metal (H25, AB1562AE dual L/R, V310.6.25.13):
        * H25_V310.6.25.13_ultra_chimes_L_fota.bin
        * H25_V310.6.25.13_ultra_chimes_R_fota.bin
    - AirPods Max V3P (H230, AB1561M single-unit, V152.6.230.5):
        * H230_V152.6.230.5_ultra_chimes_fs.bin   (standalone ROFS, 16 kHz 64 kbps mono MPEG2)
        * H230_V152.6.230.5_ultra_name_fota.bin   (OS FOTA, "cc pro max" -> "AirPods Max")
    - AirPods Max V2 (H20, AB1561M single-unit, V152.6.20.126 & .125):
        * H20_V152.6.20.126_ultra_chimes_fs.bin   (shared ROFS for .125 & .126)
        * H20_V152.6.20.126_ultra_name_fota.bin   (OS FOTA for .126)
        * H20_V152.6.20.125_ultra_name_fota.bin   (OS FOTA for .125)

  AB1562x / AB1563E Earbuds (dual L/R, 48 kHz ultra chimes + NVKEY default name fix, 0 B mover[1] diff):
    - AirPods Pro 2 V5.2 TB (S505, AB1562AE, V310.6.505.190, "AirPods Pro"):
        * S505_V310.6.505.190_ultra_chimes_L_fota.bin & _R_fota.bin
    - AirPods 4 V2 TB (S62, AB1563E, V31.6.62.15, "AirPods"):
        * S62_V31.6.62.15_ultra_chimes_L_fota.bin & _R_fota.bin
    - AirPods 4 V2 TB (S65, AB1562E, V31.6.65.6, "AirPods"):
        * S65_V31.6.65.6_ultra_chimes_L_fota.bin & _R_fota.bin
    - AirPods Gen 3 V1E TB (S45, AB1562E, V31.6.45.153, "AirPods"):
        * S45_V31.6.45.153_ultra_chimes_L_fota.bin & _R_fota.bin
    - Classic AirPods Gen 2 V3E TB (S235, AB1562E, V31.6.235.138, "AirPods"):
        * S235_V31.6.235.138_ultra_chimes_L_fota.bin & _R_fota.bin

Zero Xtensa instructions are modified. All ANC/DSP/calibration NVKEYs, mover[0]
company/module identifiers, ROFS Block 0 (VC DB), and per-side ui.nvr.lz4 remain
100% bit-identical to stock.

Usage:
  python3 scripts/build_max_chimes.py [--stock-dir /tmp/max-rd] [--out-dir public/firmware]
  python3 scripts/build_max_chimes.py --max-only
  python3 scripts/build_max_chimes.py --classic-only
"""
from __future__ import annotations

import argparse
import hashlib
import lzma
import struct
import subprocess
import tempfile
import urllib.request
from dataclasses import dataclass
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
DEFAULT_CHIMES_DIR = REPO_ROOT / "public" / "chimes" / "ultra"
DEFAULT_OUT_DIR = REPO_ROOT / "public" / "firmware"
DEFAULT_STOCK_DIR = Path("/tmp/max-rd")

# Verified stock SHA-256 digests from official FlyCC OTA server
STOCK_SOURCES: dict[str, tuple[str, str]] = {
    # AirPods Max TB (H25 / H230 / H20)
    "H25_cc_ultra_max_AB1562AE_V310.6.25.13_left_FotaPackage.bin": (
        "853aefb21415b784ad044456b263fd716e6ebc25d9aecabeb774dc9ab5dfb7f2",
        "http://twsfota.198509.xyz/tws_fota_bin/H25/AB1562AE/"
        "H25_cc%20ultra%20max_AB1562AE_V310.6.25.13_fota/"
        "H25_cc%20ultra%20max_AB1562AE_V310.6.25.13_left_FotaPackage.bin",
    ),
    "H25_cc_ultra_max_AB1562AE_V310.6.25.13_right_FotaPackage.bin": (
        "10061f5d30294403e252d7dcfc14fdeac505d1c75f74eacd90414d7731f8b7f3",
        "http://twsfota.198509.xyz/tws_fota_bin/H25/AB1562AE/"
        "H25_cc%20ultra%20max_AB1562AE_V310.6.25.13_fota/"
        "H25_cc%20ultra%20max_AB1562AE_V310.6.25.13_right_FotaPackage.bin",
    ),
    "H230_cc_pro_max_AB1561M_V152.6.230.5_FileSystemPackage.bin": (
        "e5d64b50c93d7656c8a912246de380261bf471b973567b7b77b5516263c7c5bb",
        "http://twsfota.198509.xyz/headset_fota_bin/H230/AB1561M/"
        "H230_cc%20pro%20max_AB1561M_V152.6.230.5_fota/FileSystemPackage.bin",
    ),
    "H230_cc_pro_max_AB1561M_V152.6.230.5_FotaPackage.bin": (
        "f50fbcd3903aade861957ce1aa1d072f6cd3c6001769714d1940ee004a86c299",
        "http://twsfota.198509.xyz/headset_fota_bin/H230/AB1561M/"
        "H230_cc%20pro%20max_AB1561M_V152.6.230.5_fota/FotaPackage.bin",
    ),
    "H20_cc_pro_max_AB1561M_V152.6.20.126_FileSystemPackage.bin": (
        "409d9a3784b091883ab4fdb2319cd9d3e6f98ea326c543bdb53f18f93c90c3ab",
        "http://twsfota.198509.xyz/headset_fota_bin/H20/AB1561M/"
        "H20_cc%20pro%20max_AB1561M_V152.6.20.126_fota/FileSystemPackage.bin",
    ),
    "H20_cc_pro_max_AB1561M_V152.6.20.126_FotaPackage.bin": (
        "b716a29240f406a95a39cca3ca070242f13eec8abc374956e7ff09fa9ddff7f6",
        "http://twsfota.198509.xyz/headset_fota_bin/H20/AB1561M/"
        "H20_cc%20pro%20max_AB1561M_V152.6.20.126_fota/FotaPackage.bin",
    ),
    "H20_cc_pro_max_AB1561M_V152.6.20.125_FotaPackage.bin": (
        "6b1bbbe3ac3e1b0f86637d065d079123d1ef76822bfde3b1a8195074ba458abe",
        "http://twsfota.198509.xyz/headset_fota_bin/H20/AB1561M/"
        "H20_cc%20pro%20max_AB1561M_V152.6.20.125_fota/FotaPackage.bin",
    ),
    # Pro 2 V5.2 TB (S505, AB1562AE)
    "audit/S505_AB1562AE_S505_cc ultra_AB1562AE_V310.6.505.190_left_FotaPackage.bin": (
        "29f19131bf9baf803de8a8661831d945c207b15b674cc89a7595ef2bb05ae029",
        "http://twsfota.198509.xyz/tws_fota_bin/S505/AB1562AE/"
        "S505_cc%20ultra_AB1562AE_V310.6.505.190_fota/"
        "S505_cc%20ultra_AB1562AE_V310.6.505.190_left_FotaPackage.bin",
    ),
    "audit/S505_AB1562AE_S505_cc ultra_AB1562AE_V310.6.505.190_right_FotaPackage.bin": (
        "4cd622986c433af0de0bc2356431a9a92a32bffe13a95f36a41575272479db89",
        "http://twsfota.198509.xyz/tws_fota_bin/S505/AB1562AE/"
        "S505_cc%20ultra_AB1562AE_V310.6.505.190_fota/"
        "S505_cc%20ultra_AB1562AE_V310.6.505.190_right_FotaPackage.bin",
    ),
    # AirPods 4 V2 TB (S62, AB1563E)
    "audit/S62_AB1563E_S62_cc pro_AB1563E_ENC_V31.6.62.15_left_FotaPackage.bin": (
        "4ff7b48a3d27145f97b9ebe4f9742873ea7a8b4e2c624ca2959a83c714d0ac5f",
        "http://twsfota.198509.xyz/tws_fota_bin/S62/AB1563E/"
        "S62_cc%20pro_AB1563E_ENC_V31.6.62.15_fota/"
        "S62_cc%20pro_AB1563E_ENC_V31.6.62.15_left_FotaPackage.bin",
    ),
    "audit/S62_AB1563E_S62_cc pro_AB1563E_ENC_V31.6.62.15_right_FotaPackage.bin": (
        "ccad07295af0565ed2ab19c919ed15b54f6f270efe5369fbece096fa13209832",
        "http://twsfota.198509.xyz/tws_fota_bin/S62/AB1563E/"
        "S62_cc%20pro_AB1563E_ENC_V31.6.62.15_fota/"
        "S62_cc%20pro_AB1563E_ENC_V31.6.62.15_right_FotaPackage.bin",
    ),
    # AirPods 4 V2 TB (S65, AB1562E)
    "audit/S65_AB1562E_S65_cc ultra_AB1562E_ENC_V31.6.65.6_left_FotaPackage.bin": (
        "639d8b5fe8c59176fcecbe73bd0dd7b1cb966bcc8332a1455be2bf4e0e934b0c",
        "http://twsfota.198509.xyz/tws_fota_bin/S65/AB1562E/"
        "S65_cc%20ultra_AB1562E_ENC_V31.6.65.6_fota/"
        "S65_cc%20ultra_AB1562E_ENC_V31.6.65.6_left_FotaPackage.bin",
    ),
    "audit/S65_AB1562E_S65_cc ultra_AB1562E_ENC_V31.6.65.6_right_FotaPackage.bin": (
        "eb0ead42ecc389336d8b05e5ff9fb617942b5ea5d684b2aee3f5dbed79700196",
        "http://twsfota.198509.xyz/tws_fota_bin/S65/AB1562E/"
        "S65_cc%20ultra_AB1562E_ENC_V31.6.65.6_fota/"
        "S65_cc%20ultra_AB1562E_ENC_V31.6.65.6_right_FotaPackage.bin",
    ),
    # AirPods Gen 3 V1E TB (S45, AB1562E)
    "audit/S45_AB1562E_S45_cc ultra_AB1562E_ENC_V31.6.45.153_left_FotaPackage.bin": (
        "5795777a409e996bdf0ce6f9dfeaa4e844a35b924d6484084da5a2aef28b90c1",
        "http://twsfota.198509.xyz/tws_fota_bin/S45/AB1562E/"
        "S45_cc%20ultra_AB1562E_ENC_V31.6.45.153_fota/"
        "S45_cc%20ultra_AB1562E_ENC_V31.6.45.153_left_FotaPackage.bin",
    ),
    "audit/S45_AB1562E_S45_cc ultra_AB1562E_ENC_V31.6.45.153_right_FotaPackage.bin": (
        "b8989d3b27b5a4e05a3e874a4f12a13b57c89687d935aaa2ec4e54f5b96289e5",
        "http://twsfota.198509.xyz/tws_fota_bin/S45/AB1562E/"
        "S45_cc%20ultra_AB1562E_ENC_V31.6.45.153_fota/"
        "S45_cc%20ultra_AB1562E_ENC_V31.6.45.153_right_FotaPackage.bin",
    ),
    # Classic AirPods Gen 2 V3E TB (S235, AB1562E)
    "audit/S235_AB1562E_S235_cc ultra_AB1562E_ENC_V31.6.235.138_left_FotaPackage.bin": (
        "27cfe09e12fb7906c7f685b87d2c7067dae793a24df86f9bdef8f2093100a6b8",
        "http://twsfota.198509.xyz/tws_fota_bin/S235/AB1562E/"
        "S235_cc%20ultra_AB1562E_ENC_V31.6.235.138_fota/"
        "S235_cc%20ultra_AB1562E_ENC_V31.6.235.138_left_FotaPackage.bin",
    ),
    "audit/S235_AB1562E_S235_cc ultra_AB1562E_ENC_V31.6.235.138_right_FotaPackage.bin": (
        "450092cc6263f3e05affec7e1ca4b9eb833af91dda4992e4f3a50967363a1d00",
        "http://twsfota.198509.xyz/tws_fota_bin/S235/AB1562E/"
        "S235_cc%20ultra_AB1562E_ENC_V31.6.235.138_fota/"
        "S235_cc%20ultra_AB1562E_ENC_V31.6.235.138_right_FotaPackage.bin",
    ),
}

# Classic / Pro 2 V5.2 / AirPods 4 V2 dual-LR production build specs
CLASSIC_LR_SPECS: list[tuple[str, str, str, bytes, bytes, bytes]] = [
    (
        "S505-L",
        "audit/S505_AB1562AE_S505_cc ultra_AB1562AE_V310.6.505.190_left_FotaPackage.bin",
        "S505_V310.6.505.190_ultra_chimes_L_fota.bin",
        b"cc ultra",
        b"AirPods Pro",
        b"V310.6.505.190.ULTRA_L",
    ),
    (
        "S505-R",
        "audit/S505_AB1562AE_S505_cc ultra_AB1562AE_V310.6.505.190_right_FotaPackage.bin",
        "S505_V310.6.505.190_ultra_chimes_R_fota.bin",
        b"cc ultra",
        b"AirPods Pro",
        b"V310.6.505.190.ULTRA_R",
    ),
    (
        "S62-L",
        "audit/S62_AB1563E_S62_cc pro_AB1563E_ENC_V31.6.62.15_left_FotaPackage.bin",
        "S62_V31.6.62.15_ultra_chimes_L_fota.bin",
        b"cc pro",
        b"AirPods",
        b"V31.6.62.15.ULTRA_L",
    ),
    (
        "S62-R",
        "audit/S62_AB1563E_S62_cc pro_AB1563E_ENC_V31.6.62.15_right_FotaPackage.bin",
        "S62_V31.6.62.15_ultra_chimes_R_fota.bin",
        b"cc pro",
        b"AirPods",
        b"V31.6.62.15.ULTRA_R",
    ),
    (
        "S65-L",
        "audit/S65_AB1562E_S65_cc ultra_AB1562E_ENC_V31.6.65.6_left_FotaPackage.bin",
        "S65_V31.6.65.6_ultra_chimes_L_fota.bin",
        b"cc ultra",
        b"AirPods",
        b"V31.6.65.6.ULTRA_L",
    ),
    (
        "S65-R",
        "audit/S65_AB1562E_S65_cc ultra_AB1562E_ENC_V31.6.65.6_right_FotaPackage.bin",
        "S65_V31.6.65.6_ultra_chimes_R_fota.bin",
        b"cc ultra",
        b"AirPods",
        b"V31.6.65.6.ULTRA_R",
    ),
    (
        "S45-L",
        "audit/S45_AB1562E_S45_cc ultra_AB1562E_ENC_V31.6.45.153_left_FotaPackage.bin",
        "S45_V31.6.45.153_ultra_chimes_L_fota.bin",
        b"cc ultra",
        b"AirPods",
        b"V31.6.45.153.ULTRA_L",
    ),
    (
        "S45-R",
        "audit/S45_AB1562E_S45_cc ultra_AB1562E_ENC_V31.6.45.153_right_FotaPackage.bin",
        "S45_V31.6.45.153_ultra_chimes_R_fota.bin",
        b"cc ultra",
        b"AirPods",
        b"V31.6.45.153.ULTRA_R",
    ),
    (
        "S235-L",
        "audit/S235_AB1562E_S235_cc ultra_AB1562E_ENC_V31.6.235.138_left_FotaPackage.bin",
        "S235_V31.6.235.138_ultra_chimes_L_fota.bin",
        b"cc ultra",
        b"AirPods",
        b"V31.6.235.138.ULTRA_L",
    ),
    (
        "S235-R",
        "audit/S235_AB1562E_S235_cc ultra_AB1562E_ENC_V31.6.235.138_right_FotaPackage.bin",
        "S235_V31.6.235.138_ultra_chimes_R_fota.bin",
        b"cc ultra",
        b"AirPods",
        b"V31.6.235.138.ULTRA_R",
    ),
]

# AB1562x / AB1563E 48 kHz mono ROFS chime slot mapping (exact ROFS file ID -> ultra chime)
CHIME_MAP_48K: dict[int, tuple[str, str]] = {
    0x2064: ("CH_YFY_InEar.mp3", "YFY_NT_Connect_or_InEar.mp3"),
    0x2059: ("CH_YFY_Disconnected.mp3", "YFY_NT_Disconnected.mp3"),
    0x205E: ("CH_YFY_NOISE_ANC.mp3", "YFY_NT_Noise_Anc_On.mp3"),
    0x2062: ("CH_YFY_Low_Bat.mp3", "YFY_NT_Low_Bat.mp3"),
    0x2073: ("CH_YFY_NOISE_OFF.mp3", "YFY_NT_Noise_Anc_Off.mp3"),
    0x2074: ("CH_YFY_NOISE_TRANS.mp3", "YFY_NT_Noise_Trans.mp3"),
    0x207B: ("CH_YFY_NOISE_ADA.mp3", "YFY_NT_Noise_Adaptive.mp3"),
    0x207C: ("CH_YFY_VOL_SLIDE_NORMAL.mp3", "YFY_NT_Slide_normal.mp3"),
    0x207D: ("CH_YFY_VOL_SLIDE_MAX.mp3", "YFY_NT_Slide_max.mp3"),
    0x207E: ("CH_YFY_VOL_SLIDE_MIN.mp3", "YFY_NT_Slide_min.mp3"),
}

# H230 / H20 (AB1561M) 16 kHz 64 kbps mono MPEG2 ROFS chime slot mapping
CHIME_MAP_16K: dict[int, tuple[str, str, float]] = {
    0x2058: ("CH_YFY_Connected.mp3", "YFY_NT_Connect_or_InEar.mp3", 0.0),
    0x2059: ("CH_YFY_Disconnected.mp3", "YFY_NT_Disconnected.mp3", 0.0),
    0x205E: ("CH_YFY_Noise_Anc.mp3", "YFY_NT_Noise_Anc_On.mp3", 0.0),
    0x2062: ("CH_YFY_Low_Bat.mp3", "YFY_NT_Low_Bat.mp3", 0.0),
    0x2073: ("CH_YFY_Noise_Off.mp3", "YFY_NT_Noise_Anc_Off.mp3", 0.0),
    0x2074: ("CH_YFY_Noise_Trans.mp3", "YFY_NT_Noise_Trans.mp3", 0.0),
    0x207D: ("CH_YFY_Volume_Maximum.mp3", "YFY_NT_Slide_max.mp3", 0.0),
    0x207E: ("CH_YFY_Volume_Minimum.mp3", "YFY_NT_Slide_min.mp3", 0.0),
    0x2087: ("CH_YFY_Knob.mp3", "YFY_NT_Slide_normal.mp3", -3.0),
}


def require(ok: bool, msg: str) -> None:
    if not ok:
        raise ValueError(msg)


def sha256_bytes(data: bytes) -> bytes:
    return hashlib.sha256(data).digest()


def sha256_hex(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


@dataclass
class FotaParsed:
    header: bytes
    raw: bytes
    movers: list[tuple[int, int, int]]
    tlv_offsets: dict[int, tuple[int, int]]  # rtype -> (val_off, val_len)


def parse_unencrypted_fota(data: bytes) -> FotaParsed:
    require(len(data) > 0x1000, "FOTA file too small")
    require(sha256_bytes(data[0x100:]) == data[:32], "Bad outer SHA-256")
    off = 0x100
    tlv_offsets: dict[int, tuple[int, int]] = {}
    movers: list[tuple[int, int, int]] = []
    region_shas: list[bytes] = []
    comp_info = None
    while off + 4 <= 0x1000:
        rtype, rlen = struct.unpack_from("<HH", data, off)
        if rtype in (0, 0xFFFF) or off + 4 + rlen > 0x1000:
            break
        val_off = off + 4
        val = data[val_off : val_off + rlen]
        tlv_offsets[rtype] = (val_off, rlen)
        if rtype == 0x0011:
            require(rlen >= 10, "Short TLV 0x0011")
            comp, integ, p_off, p_len = struct.unpack_from("<BBII", val, 0)
            comp_info = (comp, integ, p_off, p_len)
        elif rtype == 0x0012:
            cnt = struct.unpack_from("<I", val, 0)[0]
            for i in range(cnt):
                movers.append(struct.unpack_from("<III", val, 4 + i * 12))
        elif rtype == 0x0014:
            cnt = struct.unpack_from("<I", val, 0)[0]
            for i in range(cnt):
                region_shas.append(val[4 + i * 32 : 4 + (i + 1) * 32])
        off += 4 + rlen

    require(comp_info is not None, "Missing TLV 0x0011")
    comp, integ, p_off, p_len = comp_info
    require(comp == 1 and integ == 1, f"Unexpected comp/integ: {comp}/{integ}")
    require(p_off == 0x1000 and p_len == len(data) - 0x1000, "Payload size mismatch")
    require(len(movers) > 0 and len(movers) == len(region_shas), "Mover / SHA count mismatch")

    lz = data[0x1000:]
    props, dict_sz, unp_sz = struct.unpack_from("<BIQ", lz, 0)
    require(props == 0x5D and dict_sz == 0x4000, f"Unexpected LZMA props/dict: {props:#x}/{dict_sz:#x}")
    raw = lzma.decompress(lz, format=lzma.FORMAT_ALONE)
    require(len(raw) == unp_sz, f"Unpacked size mismatch: {len(raw):#x} != {unp_sz:#x}")

    for idx, (so, ln, _da) in enumerate(movers):
        require(so >= 0x1000, f"Unexpected mover[{idx}] src {so:#x}")
        chunk = raw[so - 0x1000 : so - 0x1000 + ln]
        require(len(chunk) == ln, f"Mover[{idx}] out of bounds")
        require(sha256_bytes(chunk) == region_shas[idx], f"Mover[{idx}] SHA-256 mismatch")

    return FotaParsed(header=data[:0x1000], raw=raw, movers=movers, tlv_offsets=tlv_offsets)


def pack_unencrypted_fota(parsed: FotaParsed, new_raw: bytes, version_tag: bytes) -> bytes:
    require(len(new_raw) == len(parsed.raw), "Unpacked image size changed")
    compressed = lzma.compress(
        new_raw,
        format=lzma.FORMAT_RAW,
        filters=[dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2, dict_size=0x4000)],
    )
    stream = struct.pack("<BIQ", 0x5D, 0x4000, len(new_raw)) + compressed

    hdr = bytearray(parsed.header)
    v11_off, v11_len = parsed.tlv_offsets[0x0011]
    require(v11_len >= 10, "Short TLV 0x0011")
    struct.pack_into("<BBII", hdr, v11_off, 1, 1, 0x1000, len(stream))

    if 0x0013 in parsed.tlv_offsets:
        v13_off, v13_len = parsed.tlv_offsets[0x0013]
        require(len(version_tag) + 1 <= v13_len, f"Version tag too long for TLV 0x0013 ({len(version_tag)+1} > {v13_len})")
        hdr[v13_off : v13_off + v13_len] = (version_tag + b"\x00").ljust(v13_len, b"\xff")

    v14_off, v14_len = parsed.tlv_offsets[0x0014]
    require(v14_len == 4 + 32 * len(parsed.movers), "Unexpected TLV 0x0014 length")
    for idx, (so, ln, _da) in enumerate(parsed.movers):
        h = sha256_bytes(new_raw[so - 0x1000 : so - 0x1000 + ln])
        hdr[v14_off + 4 + idx * 32 : v14_off + 4 + (idx + 1) * 32] = h

    hdr[:32] = sha256_bytes(bytes(hdr[0x100:]) + stream)
    out = bytes(hdr) + stream

    rt = parse_unencrypted_fota(out)
    require(rt.raw == new_raw, "LZMA round-trip mismatch")
    return out


def nvkey_checksum(key: int, payload: bytes) -> int:
    """AB1561/AB1562/AB1563 packed-NVKEY 1-byte checksum: (key_lo + key_hi + sum(payload)) & 0xFF."""
    return ((key & 0xFF) + ((key >> 8) & 0xFF) + sum(payload)) & 0xFF


def parse_packed_nvkey_sectors(nv: bytes) -> list[tuple[int, list[tuple[int, bytes]]]]:
    """Parse 4 KB packed-NVKEY sectors (0x3F active, 0xFF empty swap) and verify 100% checksums."""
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
            require(status == 0x0F, f"Unexpected NVKEY record status {status:#x} at sec {s // 4096} pos {pos:#x}")
            length, key = struct.unpack_from("<HH", sec, pos + 1)
            pay_off = (pos + 5 + 3) & ~3
            require(all(b == 0xFF for b in sec[pos + 5 : pay_off]), f"Non-FF pad at sec {s // 4096} pos {pos:#x}")
            require(pay_off + length + 1 <= 4096, f"NVKEY record overflow at sec {s // 4096} pos {pos:#x}")
            payload = sec[pay_off : pay_off + length]
            crc = sec[pay_off + length]
            calc = nvkey_checksum(key, payload)
            require(crc == calc, f"Bad NVKEY checksum for {key:#06x}: got {crc:#x}, expected {calc:#x}")
            recs.append((key, payload))
            pos = pay_off + length + 1
        require(all(b == 0xFF for b in sec[pos:]), f"Trailing non-FF in NVKEY sec {s // 4096} after {pos:#x}")
        sectors.append((tag, recs))
    return sectors


def serialize_packed_nvkey_sector(tag: int, recs: list[tuple[int, bytes]]) -> tuple[bytes, list[tuple[int, bytes]]]:
    """Serialize records into a 4 KB sector keeping end <= 4095 (at least 1 trailing 0xFF sentinel)."""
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
    """Patch 0xF202, 0x3900 (BLE ADV with updated AD length), and 0x3901 with exact checksums."""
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


def patch_rodata_name(mover1: bytearray, old_name: bytes, new_name: bytes, expected_hits: int) -> list[int]:
    """Patch NUL-padded default Bluetooth name table entries in mover[1] without shifting any bytes."""
    needle = old_name + b"\x00"
    patched_offsets: list[int] = []
    start = 0
    while True:
        pos = mover1.find(old_name, start)
        if pos == -1:
            break
        start = pos + 1
        slot_len = max(len(old_name), len(new_name)) + 1
        if mover1[pos : pos + len(needle)] == needle and all(
            b == 0 for b in mover1[pos + len(old_name) : pos + slot_len]
        ):
            repl = new_name.ljust(slot_len, b"\x00")
            mover1[pos : pos + slot_len] = repl
            patched_offsets.append(pos)
    require(
        len(patched_offsets) == expected_hits,
        f"Expected {expected_hits} rodata hits for {old_name!r}, patched {len(patched_offsets)} at {patched_offsets}",
    )
    return patched_offsets


def transcode_16k_64k_mp3(src_path: Path, gain_db: float = 0.0) -> bytes:
    """Transcode a verified 48 kHz ultra chime to 16 kHz 64 kbps mono MPEG2 Layer 3 (AB1561M safe)."""
    with tempfile.TemporaryDirectory() as td:
        out_p = Path(td) / "out.mp3"
        cmd = ["ffmpeg", "-y", "-loglevel", "error", "-i", str(src_path), "-ar", "16000", "-ac", "1"]
        if gain_db != 0.0:
            cmd += ["-af", f"volume={gain_db:.2f}dB"]
        cmd += [
            "-c:a", "libmp3lame", "-b:a", "64k",
            "-write_xing", "0", "-id3v2_version", "0",
            str(out_p),
        ]
        subprocess.run(cmd, check=True)
        data = out_p.read_bytes()
        require(len(data) >= 4 and data[0] == 0xFF and (data[1] & 0xE0) == 0xE0, f"Invalid MPEG header for {src_path.name}")
        return data


def patch_two_block_rofs(rofs: bytes, replacements: dict[int, tuple[str, bytes]]) -> bytes:
    """Replace selected ROFS Block 1 files while keeping Block 0, non-YFY files, and ui.nvr.lz4 exact."""
    b0_magic, b0_next, b0_sz, b0_cnt = struct.unpack_from("<4sIII", rofs, 0)
    require(b0_magic == b"ROFS" and b0_next == 0xA000 and b0_sz == 0xA000 and b0_cnt == 2, "Unexpected ROFS Block 0")

    blk1 = rofs[b0_next:]
    b1_magic, b1_next, _b1_sz, b1_cnt = struct.unpack_from("<4sIII", blk1, 0)
    require(b1_magic == b"ROFS" and b1_next == 0xFFFFFFFF, "Unexpected ROFS Block 1 header")

    files: list[tuple[int, bytearray, bytes]] = []
    replaced_ids: set[int] = set()
    for i in range(b1_cnt):
        epos = 16 + 72 * i
        entry = bytearray(blk1[epos : epos + 72])
        fid = struct.unpack_from("<H", entry, 0)[0]
        name = entry[4:36].split(b"\x00")[0].decode("latin1")
        off, size = struct.unpack_from("<II", entry, 40)
        require(off + size <= len(blk1), f"Stock ROFS entry {i} ({fid:#06x}) out of bounds")
        content = bytes(blk1[off : off + size])
        if fid in replacements:
            expected_name, new_content = replacements[fid]
            require(
                name == expected_name,
                f"ROFS ID {fid:#06x} name mismatch: got {name!r}, expected {expected_name!r}",
            )
            content = new_content
            replaced_ids.add(fid)
        files.append((fid, entry, content))

    require(replaced_ids == set(replacements.keys()), f"Missing ROFS IDs: {set(replacements) - replaced_ids}")

    out_blk1 = bytearray(b"\xff" * len(blk1))
    pos = 16 + 72 * len(files)
    ui_off = None
    for i, (fid, entry, content) in enumerate(files):
        if fid == 0xFFFF:
            pos = (pos + 4095) & ~4095
            ui_off = pos
        else:
            pos = (pos + 3) & ~3
        require(pos + len(content) <= len(blk1), f"ROFS Block 1 overflow at {fid:#06x}")
        struct.pack_into("<II", entry, 40, pos, len(content))
        out_blk1[16 + 72 * i : 16 + 72 * (i + 1)] = entry
        out_blk1[pos : pos + len(content)] = content
        pos += len(content)

    if ui_off is not None:
        used_blk1 = min(len(blk1), max((pos + 4095) & ~4095, ui_off + 0x4000))
    else:
        used_blk1 = (pos + 4095) & ~4095
    require(used_blk1 <= len(blk1) and used_blk1 % 4096 == 0, "Invalid ROFS Block 1 size")
    struct.pack_into("<4sIII", out_blk1, 0, b"ROFS", 0xFFFFFFFF, used_blk1, len(files))

    result = rofs[:b0_next] + bytes(out_blk1)
    require(len(result) == len(rofs), "ROFS partition size changed")
    return result


def ensure_stock_file(stock_dir: Path, rel_path: str) -> Path:
    expected_sha, url = STOCK_SOURCES[rel_path]
    p = stock_dir / rel_path
    if not p.exists():
        p.parent.mkdir(parents=True, exist_ok=True)
        print(f"Downloading {rel_path}...")
        urllib.request.urlretrieve(url, p)
    actual_sha = sha256_hex(p.read_bytes())
    require(actual_sha == expected_sha, f"Stock SHA-256 mismatch for {rel_path}: {actual_sha} != {expected_sha}")
    return p


def load_chimes_48k(chimes_dir: Path) -> dict[int, tuple[str, bytes]]:
    out: dict[int, tuple[str, bytes]] = {}
    for fid, (stock_name, ultra_name) in CHIME_MAP_48K.items():
        data = (chimes_dir / ultra_name).read_bytes()
        require(len(data) >= 4 and data[0] == 0xFF and (data[1] & 0xE0) == 0xE0, f"Invalid MPEG header in {ultra_name}")
        out[fid] = (stock_name, data)
    return out


def load_chimes_16k(chimes_dir: Path) -> dict[int, tuple[str, bytes]]:
    out: dict[int, tuple[str, bytes]] = {}
    for fid, (stock_name, ultra_name, gain_db) in CHIME_MAP_16K.items():
        data = transcode_16k_64k_mp3(chimes_dir / ultra_name, gain_db=gain_db)
        out[fid] = (stock_name, data)
    return out


def build_four_mover_ab1562(
    stock_path: Path,
    out_path: Path,
    chimes_48k: dict[int, tuple[str, bytes]],
    old_name: bytes,
    new_name: bytes,
    version_tag: bytes,
    expected_rodata_hits: int,
) -> dict[str, str | int]:
    parsed = parse_unencrypted_fota(stock_path.read_bytes())
    require(len(parsed.movers) == 4, f"Expected 4 movers in {stock_path.name}, got {len(parsed.movers)}")
    raw = bytearray(parsed.raw)

    m1_off = parsed.movers[1][0] - 0x1000
    m1_len = parsed.movers[1][1]
    if expected_rodata_hits > 0:
        m1_buf = bytearray(raw[m1_off : m1_off + m1_len])
        patch_rodata_name(m1_buf, old_name, new_name, expected_hits=expected_rodata_hits)
        raw[m1_off : m1_off + m1_len] = m1_buf

    m2_off = parsed.movers[2][0] - 0x1000
    m2_len = parsed.movers[2][1]
    patched_nv, _ = patch_packed_nvkey_names(bytes(raw[m2_off : m2_off + m2_len]), old_name, new_name)
    raw[m2_off : m2_off + m2_len] = patched_nv

    m3_off = parsed.movers[3][0] - 0x1000
    m3_len = parsed.movers[3][1]
    patched_rofs = patch_two_block_rofs(bytes(raw[m3_off : m3_off + m3_len]), chimes_48k)
    raw[m3_off : m3_off + m3_len] = patched_rofs

    out_bytes = pack_unencrypted_fota(parsed, bytes(raw), version_tag)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_bytes(out_bytes)
    return {
        "file": out_path.name,
        "size": len(out_bytes),
        "sha256": sha256_hex(out_bytes),
        "version": version_tag.decode("ascii"),
    }


def build_ab1561_fs(
    stock_path: Path,
    out_path: Path,
    chimes_16k: dict[int, tuple[str, bytes]],
    version_tag: bytes,
) -> dict[str, str | int]:
    parsed = parse_unencrypted_fota(stock_path.read_bytes())
    require(len(parsed.movers) == 1, f"Expected 1 mover in {stock_path.name}, got {len(parsed.movers)}")
    patched_rofs = patch_two_block_rofs(parsed.raw, chimes_16k)
    out_bytes = pack_unencrypted_fota(parsed, patched_rofs, version_tag)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_bytes(out_bytes)
    return {
        "file": out_path.name,
        "size": len(out_bytes),
        "sha256": sha256_hex(out_bytes),
        "version": version_tag.decode("ascii"),
    }


def build_ab1561_fota_name(
    stock_path: Path,
    out_path: Path,
    old_name: bytes,
    new_name: bytes,
    version_tag: bytes,
    expected_rodata_hits: int,
) -> dict[str, str | int]:
    parsed = parse_unencrypted_fota(stock_path.read_bytes())
    require(len(parsed.movers) == 3, f"Expected 3 movers in {stock_path.name}, got {len(parsed.movers)}")
    raw = bytearray(parsed.raw)

    m1_off = parsed.movers[1][0] - 0x1000
    m1_len = parsed.movers[1][1]
    if expected_rodata_hits > 0:
        m1_buf = bytearray(raw[m1_off : m1_off + m1_len])
        patch_rodata_name(m1_buf, old_name, new_name, expected_hits=expected_rodata_hits)
        raw[m1_off : m1_off + m1_len] = m1_buf

    m2_off = parsed.movers[2][0] - 0x1000
    m2_len = parsed.movers[2][1]
    patched_nv, _ = patch_packed_nvkey_names(bytes(raw[m2_off : m2_off + m2_len]), old_name, new_name)
    raw[m2_off : m2_off + m2_len] = patched_nv

    out_bytes = pack_unencrypted_fota(parsed, bytes(raw), version_tag)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_bytes(out_bytes)
    return {
        "file": out_path.name,
        "size": len(out_bytes),
        "sha256": sha256_hex(out_bytes),
        "version": version_tag.decode("ascii"),
    }


def build_all_max(stock_dir: Path, chimes_dir: Path, out_dir: Path) -> list[dict[str, str | int]]:
    chimes_48k = load_chimes_48k(chimes_dir)
    chimes_16k = load_chimes_16k(chimes_dir)
    results: list[dict[str, str | int]] = []

    results.append(
        build_four_mover_ab1562(
            ensure_stock_file(stock_dir, "H25_cc_ultra_max_AB1562AE_V310.6.25.13_left_FotaPackage.bin"),
            out_dir / "H25_V310.6.25.13_ultra_chimes_L_fota.bin",
            chimes_48k,
            old_name=b"cc ultra max",
            new_name=b"AirPods Max",
            version_tag=b"V310.6.25.13.ULTRA_L",
            expected_rodata_hits=1,
        )
    )
    results.append(
        build_four_mover_ab1562(
            ensure_stock_file(stock_dir, "H25_cc_ultra_max_AB1562AE_V310.6.25.13_right_FotaPackage.bin"),
            out_dir / "H25_V310.6.25.13_ultra_chimes_R_fota.bin",
            chimes_48k,
            old_name=b"cc ultra max",
            new_name=b"AirPods Max",
            version_tag=b"V310.6.25.13.ULTRA_R",
            expected_rodata_hits=1,
        )
    )
    results.append(
        build_ab1561_fs(
            ensure_stock_file(stock_dir, "H230_cc_pro_max_AB1561M_V152.6.230.5_FileSystemPackage.bin"),
            out_dir / "H230_V152.6.230.5_ultra_chimes_fs.bin",
            chimes_16k,
            version_tag=b"V152.6.230.5.ULTRA_FS",
        )
    )
    results.append(
        build_ab1561_fota_name(
            ensure_stock_file(stock_dir, "H230_cc_pro_max_AB1561M_V152.6.230.5_FotaPackage.bin"),
            out_dir / "H230_V152.6.230.5_ultra_name_fota.bin",
            old_name=b"cc pro max",
            new_name=b"AirPods Max",
            version_tag=b"V152.6.230.5.ULTRA",
            expected_rodata_hits=1,
        )
    )
    results.append(
        build_ab1561_fs(
            ensure_stock_file(stock_dir, "H20_cc_pro_max_AB1561M_V152.6.20.126_FileSystemPackage.bin"),
            out_dir / "H20_V152.6.20.126_ultra_chimes_fs.bin",
            chimes_16k,
            version_tag=b"V152.6.20.126.ULTRA_FS",
        )
    )
    results.append(
        build_ab1561_fota_name(
            ensure_stock_file(stock_dir, "H20_cc_pro_max_AB1561M_V152.6.20.126_FotaPackage.bin"),
            out_dir / "H20_V152.6.20.126_ultra_name_fota.bin",
            old_name=b"cc pro max",
            new_name=b"AirPods Max",
            version_tag=b"V152.6.20.126.ULTRA",
            expected_rodata_hits=0,
        )
    )
    results.append(
        build_ab1561_fota_name(
            ensure_stock_file(stock_dir, "H20_cc_pro_max_AB1561M_V152.6.20.125_FotaPackage.bin"),
            out_dir / "H20_V152.6.20.125_ultra_name_fota.bin",
            old_name=b"cc pro max",
            new_name=b"AirPods Max",
            version_tag=b"V152.6.20.125.ULTRA",
            expected_rodata_hits=0,
        )
    )
    return results


def build_all_classic(stock_dir: Path, chimes_dir: Path, out_dir: Path) -> list[dict[str, str | int]]:
    chimes_48k = load_chimes_48k(chimes_dir)
    results: list[dict[str, str | int]] = []
    for _label, rel_src, dst_name, old_n, new_n, vtag in CLASSIC_LR_SPECS:
        results.append(
            build_four_mover_ab1562(
                ensure_stock_file(stock_dir, rel_src),
                out_dir / dst_name,
                chimes_48k,
                old_name=old_n,
                new_name=new_n,
                version_tag=vtag,
                expected_rodata_hits=0,
            )
        )
    return results


def main() -> None:
    parser = argparse.ArgumentParser(description="Build Airoha AB1561M/AB1562x/AB1563E Chime & Identity Pack firmwares")
    parser.add_argument("--stock-dir", type=Path, default=DEFAULT_STOCK_DIR)
    parser.add_argument("--chimes-dir", type=Path, default=DEFAULT_CHIMES_DIR)
    parser.add_argument("--out-dir", type=Path, default=DEFAULT_OUT_DIR)
    parser.add_argument("--max-only", action="store_true")
    parser.add_argument("--classic-only", action="store_true")
    args = parser.parse_args()

    if not args.classic_only:
        max_res = build_all_max(args.stock_dir, args.chimes_dir, args.out_dir)
        print("\n=== Built AirPods Max Chime & Identity Pack Binaries (7) ===")
        for r in max_res:
            print(f"  {r['file']:46s} {r['size']:10,} B  {r['version']:24s}  sha256={r['sha256']}")

    if not args.max_only:
        classic_res = build_all_classic(args.stock_dir, args.chimes_dir, args.out_dir)
        print("\n=== Built Pro 2 V5.2 / Gen 4 V2 / Gen 3 V1E / Gen 2 V3E Binaries (10) ===")
        for r in classic_res:
            print(f"  {r['file']:46s} {r['size']:10,} B  {r['version']:24s}  sha256={r['sha256']}")


if __name__ == "__main__":
    main()
