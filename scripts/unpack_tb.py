#!/usr/bin/env python3
"""TigerBuilder (Airoha) FOTA package unpacker — AB1562 + AB157x.

Parses any TB FOTA package (header SHA-256 @0x00 over file[0x100:], TLV records
from 0x100, payload descriptor @0x106), verifies the header SHA and the
per-segment SHA-256s (TLV 0x0014), decompresses the payload and splits the
unpacked image into segments by the mover table (TLV 0x0012), writing each
segment plus a JSON manifest.

Compression (TLV 0x0011[0]):
  1 = LZMA1 only          (AB1562 packages — works with no key)
  2 = AES-CBC + LZMA1     (AB157x packages — needs the FOTA key/IV)

For type 2 the key/IV are read from the environment variables FOTA_KEY_HEX /
FOTA_IV_HEX — the same contract Studio's builder scripts use
(scripts/build_ultra_launch.py: `os.environ['FOTA_KEY_HEX']`). The values are
NOT in this repo. Key: 16/24/32 bytes as hex (32/48/64 hex chars, AES-128/192/
256); IV: 16 bytes (32 hex chars). If they are unset, type-2 packages stop
cleanly with an "encrypted" verdict. AES is implemented in this file
(standard FIPS-197, verified against NIST vectors by --selftest) so the tool
needs nothing beyond the Python standard library.

Usage:
  python3 scripts/unpack_tb.py <package.bin> [--out DIR] [--strings-limit N]
  python3 scripts/unpack_tb.py --selftest
      Builds a synthetic type-2 package from a real type-1 sample by
      re-encrypting its payload with a random test key, then unpacks it via
      the env-var path and compares segment SHA-256s — proves the AES path
      end-to-end before the real key exists.
"""
import hashlib
import json
import lzma
import os
import struct
import sys
import tempfile
from pathlib import Path

# ---------------------------------------------------------------- AES (FIPS-197)
def _gf_mul(a, b):
    p = 0
    for _ in range(8):
        if b & 1:
            p ^= a
        hi = a & 0x80
        a = (a << 1) & 0xFF
        if hi:
            a ^= 0x1B
        b >>= 1
    return p

def _gf_pow(a, e):
    r = 1
    while e:
        if e & 1:
            r = _gf_mul(r, a)
        a = _gf_mul(a, a)
        e >>= 1
    return r

def _rotl8(x, n):
    return ((x << n) | (x >> (8 - n))) & 0xFF

def _make_sboxes():
    sbox, inv = [0] * 256, [0] * 256
    for i in range(256):
        x = 0 if i == 0 else _gf_pow(i, 254)  # multiplicative inverse
        s = x ^ _rotl8(x, 1) ^ _rotl8(x, 2) ^ _rotl8(x, 3) ^ _rotl8(x, 4) ^ 0x63
        sbox[i] = s
        inv[s] = i
    return sbox, inv

_SBOX, _INV_SBOX = _make_sboxes()
_RCON = [0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36, 0x6C, 0xD8, 0xAB, 0x4D]

def _expand_key(key):
    nk = len(key) // 4
    nr = nk + 6
    w = [list(key[4 * i:4 * i + 4]) for i in range(nk)]
    for i in range(nk, 4 * (nr + 1)):
        temp = list(w[i - 1])
        if i % nk == 0:
            temp = [_SBOX[temp[1]] ^ _RCON[i // nk - 1], _SBOX[temp[2]], _SBOX[temp[3]], _SBOX[temp[0]]]
        elif nk > 6 and i % nk == 4:
            temp = [_SBOX[b] for b in temp]
        w.append([w[i - nk][j] ^ temp[j] for j in range(4)])
    return w, nr

def _add_rk(state, w, rnd):
    for c in range(4):
        for r in range(4):
            state[r + 4 * c] ^= w[rnd * 4 + c][r]

def _sub(state, box):
    for i in range(16):
        state[i] = box[state[i]]

def _shift_rows(state, inv=False):
    # state is column-major: byte (row r, col c) lives at state[r + 4*c].
    # Encryption shifts row r left by r; decryption shifts it right by r.
    out = [0] * 16
    for r in range(4):
        for c in range(4):
            src_c = (c - r) % 4 if inv else (c + r) % 4
            out[r + 4 * c] = state[r + 4 * src_c]
    return out

def _mix_columns(state, inv=False):
    out = [0] * 16
    for c in range(4):
        s = state[4 * c:4 * c + 4]
        if not inv:
            out[4 * c + 0] = _gf_mul(s[0], 2) ^ _gf_mul(s[1], 3) ^ s[2] ^ s[3]
            out[4 * c + 1] = s[0] ^ _gf_mul(s[1], 2) ^ _gf_mul(s[2], 3) ^ s[3]
            out[4 * c + 2] = s[0] ^ s[1] ^ _gf_mul(s[2], 2) ^ _gf_mul(s[3], 3)
            out[4 * c + 3] = _gf_mul(s[0], 3) ^ s[1] ^ s[2] ^ _gf_mul(s[3], 2)
        else:
            out[4 * c + 0] = _gf_mul(s[0], 14) ^ _gf_mul(s[1], 11) ^ _gf_mul(s[2], 13) ^ _gf_mul(s[3], 9)
            out[4 * c + 1] = _gf_mul(s[0], 9) ^ _gf_mul(s[1], 14) ^ _gf_mul(s[2], 11) ^ _gf_mul(s[3], 13)
            out[4 * c + 2] = _gf_mul(s[0], 13) ^ _gf_mul(s[1], 9) ^ _gf_mul(s[2], 14) ^ _gf_mul(s[3], 11)
            out[4 * c + 3] = _gf_mul(s[0], 11) ^ _gf_mul(s[1], 13) ^ _gf_mul(s[2], 9) ^ _gf_mul(s[3], 14)
    return out

_KEY_CACHE = {}

def _schedule(key):
    if key not in _KEY_CACHE:
        _KEY_CACHE[key] = _expand_key(key)
    return _KEY_CACHE[key]

def aes_encrypt_block(key, block):
    w, nr = _schedule(key)
    state = list(block)
    _add_rk(state, w, 0)
    for rnd in range(1, nr):
        _sub(state, _SBOX)
        state = _shift_rows(state)
        state = _mix_columns(state)
        _add_rk(state, w, rnd)
    _sub(state, _SBOX)
    state = _shift_rows(state)
    _add_rk(state, w, nr)
    return bytes(state)

def aes_decrypt_block(key, block):
    w, nr = _schedule(key)
    state = list(block)
    _add_rk(state, w, nr)
    for rnd in range(nr - 1, 0, -1):
        state = _shift_rows(state, inv=True)
        _sub(state, _INV_SBOX)
        _add_rk(state, w, rnd)
        state = _mix_columns(state, inv=True)
    state = _shift_rows(state, inv=True)
    _sub(state, _INV_SBOX)
    _add_rk(state, w, 0)
    return bytes(state)

def _aes_cbc_pure(key, iv, data, encrypt):
    out, prev = bytearray(), iv
    for i in range(0, len(data), 16):
        blk = data[i:i + 16]
        if encrypt:
            prev = aes_encrypt_block(key, bytes(a ^ b for a, b in zip(blk, prev)))
            out += prev
        else:
            out += bytes(a ^ b for a, b in zip(aes_decrypt_block(key, blk), prev))
            prev = blk
    return bytes(out)

def _aes_cbc_openssl(key, iv, data, encrypt):
    """Fast path via the openssl CLI when present (same AES-CBC, no padding)."""
    import shutil
    import subprocess
    exe = shutil.which("openssl")
    if not exe:
        return None
    mode = {16: "aes-128-cbc", 24: "aes-192-cbc", 32: "aes-256-cbc"}[len(key)]
    args = [exe, "enc", f"-{mode}", "-K", key.hex(), "-iv", iv.hex(), "-nopad"]
    if not encrypt:
        args.append("-d")
    p = subprocess.run(args, input=data, capture_output=True)
    if p.returncode != 0 or len(p.stdout) != len(data):
        return None
    return p.stdout

def aes_cbc_encrypt(key, iv, data):
    assert len(data) % 16 == 0
    return _aes_cbc_openssl(key, iv, data, True) or _aes_cbc_pure(key, iv, data, True)

def aes_cbc_decrypt(key, iv, data):
    assert len(data) % 16 == 0, "ciphertext length must be a multiple of 16"
    return _aes_cbc_openssl(key, iv, data, False) or _aes_cbc_pure(key, iv, data, False)

# ---------------------------------------------------------------- package format
class UnpackError(Exception):
    pass

class EncryptedError(UnpackError):
    pass

def parse_package(data):
    if len(data) < 0x1100:
        raise UnpackError("file too small to be a TB FOTA package")
    header_sha = data[:32].hex()
    computed = hashlib.sha256(data[0x100:]).hexdigest()
    info = {
        "fileSize": len(data),
        "headerSha256": header_sha,
        "computedSha256": computed,
        "sha256Valid": header_sha == computed,
        "compressionType": None,
        "version": None,
        "targetChip": None,
        "targetBoard": None,
        "nvdmIncompatible": None,
        "movers": [],
        "regionShas": [],
    }
    payload_off, payload_len = struct.unpack_from("<II", data, 0x106)
    info["payloadOffset"], info["payloadLength"] = payload_off, payload_len
    off = 0x100
    while off + 4 <= min(len(data), 0x1000):
        rtype, rlen = struct.unpack_from("<HH", data, off)
        if rtype in (0xFFFF, 0) or off + 4 + rlen > 0x1000:
            break
        val = data[off + 4:off + 4 + rlen]
        if rtype == 0x0011 and rlen >= 1:
            info["compressionType"] = val[0]
        elif rtype == 0x0013:
            info["version"] = val.rstrip(b"\x00\xff").decode("ascii", "replace").strip()
        elif rtype == 0x0012 and rlen >= 4:
            n = struct.unpack_from("<I", val, 0)[0]
            for i in range(n):
                s, l, dst = struct.unpack_from("<III", val, 4 + i * 12)
                info["movers"].append({"srcOffset": s, "length": l, "dstAddress": dst})
        elif rtype == 0x0014 and rlen >= 4:
            n = struct.unpack_from("<I", val, 0)[0]
            for i in range(n):
                info["regionShas"].append(val[4 + i * 32:4 + (i + 1) * 32].hex())
        elif rtype == 0x0020:
            info["targetChip"] = val.rstrip(b"\x00\xff").decode("ascii", "replace").strip()
        elif rtype == 0x0021:
            info["targetBoard"] = val.rstrip(b"\x00\xff").decode("ascii", "replace").strip()
        elif rtype == 0x00F0 and rlen >= 1:
            info["nvdmIncompatible"] = val[0] != 0
        off += 4 + rlen
    return info

def key_from_env(env=None):
    env = os.environ if env is None else env
    kh, ih = env.get("FOTA_KEY_HEX"), env.get("FOTA_IV_HEX")
    if not kh or not ih:
        return None
    try:
        key, iv = bytes.fromhex(kh), bytes.fromhex(ih)
    except ValueError:
        raise UnpackError("FOTA_KEY_HEX / FOTA_IV_HEX are not valid hex")
    if len(key) not in (16, 24, 32):
        raise UnpackError(f"FOTA_KEY_HEX must be 16/24/32 bytes (AES-128/192/256), got {len(key)}")
    if len(iv) != 16:
        raise UnpackError(f"FOTA_IV_HEX must be 16 bytes, got {len(iv)}")
    return key, iv

def strings_summary(raw, limit=40, min_len=6):
    out, cur = [], bytearray()
    for b in raw:
        if 32 <= b < 127:
            cur.append(b)
        else:
            if len(cur) >= min_len:
                out.append(cur.decode("ascii"))
            cur = bytearray()
    if len(cur) >= min_len:
        out.append(cur.decode("ascii"))
    interesting = [s for s in out if any(k in s for k in (
        "AB15", "AB156", "AIROHA", "RACE", "NVDM", "NVKEY", "ROFS", "SDK", "V310", "V31.",
        "version", "Version", "Bluetooth", "FOTA", "AACP", "Tiger", "FlyCC"))]
    return {"totalStrings": len(out), "interesting": interesting[:limit]}

def unpack(data, env=None):
    """Returns (manifest_dict, segments list of (mover_dict, bytes))."""
    info = parse_package(data)
    if not info["sha256Valid"]:
        raise UnpackError("header SHA-256 mismatch — package corrupt or not a TB FOTA package")
    payload = data[info["payloadOffset"]:info["payloadOffset"] + info["payloadLength"]]
    comp = info["compressionType"]
    if comp == 1:
        stream = payload
    elif comp == 2:
        kv = key_from_env(env)
        if kv is None:
            raise EncryptedError(
                "encrypted: needs FOTA_KEY_HEX/FOTA_IV_HEX "
                "(AES-CBC + LZMA payload; key/IV are not in the repo)")
        key, iv = kv
        stream = aes_cbc_decrypt(key, iv, payload)
    else:
        raise UnpackError(f"unknown compression type {comp}")
    try:
        raw = lzma.decompress(stream, format=lzma.FORMAT_ALONE)
    except lzma.LZMAError as e:
        raise UnpackError(f"LZMA decompress failed: {e}")
    segments = []
    manifest = dict(info)
    manifest["unpackedSize"] = len(raw)
    manifest["segments"] = []
    for i, m in enumerate(info["movers"]):
        uoff = m["srcOffset"] - 0x1000  # TLV srcOffset is unpacked offset + 0x1000 header
        seg = raw[uoff:uoff + m["length"]]
        if len(seg) != m["length"]:
            raise UnpackError(f"segment {i}: unpacked image too short ({len(raw):#x})")
        sha = hashlib.sha256(seg).hexdigest()
        expected = info["regionShas"][i] if i < len(info["regionShas"]) else None
        entry = {
            "index": i,
            "unpackedOffset": uoff,
            "length": m["length"],
            "dstAddress": m["dstAddress"],
            "sha256": sha,
            "expectedSha256": expected,
            "sha256Valid": (expected is None or sha == expected),
            "firstBytes": seg[:16].hex(),
        }
        manifest["segments"].append(entry)
        segments.append((entry, seg))
    manifest["allSegmentShasValid"] = all(s["sha256Valid"] for s in manifest["segments"])
    manifest["strings"] = strings_summary(raw)
    return manifest, segments

def main(argv):
    if "--selftest" in argv:
        return selftest()
    if len(argv) < 2:
        print(__doc__)
        return 2
    path = Path(argv[1])
    out_dir = None
    if "--out" in argv:
        out_dir = Path(argv[argv.index("--out") + 1])
    data = path.read_bytes()
    try:
        manifest, segments = unpack(data)
    except EncryptedError as e:
        info = parse_package(data)
        print(json.dumps({"file": path.name, "verdict": "encrypted",
                          "compressionType": info["compressionType"],
                          "version": info["version"], "targetChip": info["targetChip"],
                          "sha256Valid": info["sha256Valid"], "detail": str(e)}, indent=1))
        return 0
    except UnpackError as e:
        print(json.dumps({"file": path.name, "verdict": "error", "detail": str(e)}, indent=1))
        return 1
    manifest["file"] = path.name
    manifest["verdict"] = "unpacked" if manifest["allSegmentShasValid"] else "unpacked-sha-mismatch"
    if out_dir:
        out_dir.mkdir(parents=True, exist_ok=True)
        for entry, seg in segments:
            name = f"seg{entry['index']}_dst{entry['dstAddress']:08x}_off{entry['unpackedOffset']:06x}.bin"
            (out_dir / name).write_bytes(seg)
            entry["file"] = name
        (out_dir / "manifest.json").write_text(json.dumps(manifest, indent=1))
    print(json.dumps(manifest, indent=1))
    return 0 if manifest["allSegmentShasValid"] else 1

# ---------------------------------------------------------------- self-test
def selftest():
    # NIST AES vectors (FIPS-197 App. B / SP 800-38A)
    pt = bytes.fromhex("00112233445566778899aabbccddeeff")
    k128 = bytes(range(16))
    assert aes_encrypt_block(k128, pt).hex() == "69c4e0d86a7b0430d8cdb78070b4c55a", "AES-128 vector"
    assert aes_decrypt_block(k128, bytes.fromhex("69c4e0d86a7b0430d8cdb78070b4c55a")) == pt
    k256 = bytes(range(32))
    assert aes_encrypt_block(k256, pt).hex() == "8ea2b7ca516745bfeafc49904b496089", "AES-256 vector"
    assert aes_decrypt_block(k256, bytes.fromhex("8ea2b7ca516745bfeafc49904b496089")) == pt
    # Pure-Python CBC round-trip on a small payload (proves the fallback path too).
    small = bytes(range(256)) * 16
    k192 = bytes(range(24))
    assert aes_cbc_decrypt(k192, iv0 := bytes(range(16, 32)),
                           _aes_cbc_pure(k192, iv0, small, True)) == small
    print("selftest: AES-128/256 NIST vectors OK; pure-Python CBC round-trip OK")

    # Round-trip: take a real type-1 package, re-encrypt as type 2 with a random key.
    fw_dir = Path.home() / "workspace/airreps/firmware"
    sample = fw_dir / "V5.2TB_V310.6.505.153_left_FotaPackage.bin"
    if not sample.exists():
        print("selftest: sample package not found, skipping round-trip")
        return 0
    data = sample.read_bytes()
    manifest1, _ = unpack(data)
    assert manifest1["allSegmentShasValid"]
    info = parse_package(data)
    payload = data[info["payloadOffset"]:info["payloadOffset"] + info["payloadLength"]]
    import secrets
    key, iv = secrets.token_bytes(32), secrets.token_bytes(16)
    padded = payload + b"\xff" * (-len(payload) % 256)  # builders pad to 256-byte multiple
    ct = aes_cbc_encrypt(key, iv, padded)
    hdr = bytearray(data[:0x1000])
    # flip compression TLV 0x0011 value byte to 2 (locate the record)
    off = 0x100
    while off + 4 <= 0x1000:
        t, l = struct.unpack_from("<HH", hdr, off)
        if t in (0xFFFF, 0) or off + 4 + l > 0x1000:
            break
        if t == 0x0011:
            hdr[off + 4] = 2
        off += 4 + l
    struct.pack_into("<II", hdr, 0x106, 0x1000, len(ct))
    hdr[:32] = hashlib.sha256(bytes(hdr[0x100:]) + ct).digest()
    synthetic = bytes(hdr) + ct
    env = {"FOTA_KEY_HEX": key.hex(), "FOTA_IV_HEX": iv.hex()}
    manifest2, _ = unpack(synthetic, env=env)
    assert manifest2["compressionType"] == 2
    assert [s["sha256"] for s in manifest2["segments"]] == [s["sha256"] for s in manifest1["segments"]], \
        "round-trip segment SHAs differ"
    assert manifest2["allSegmentShasValid"]
    # and without the key it must refuse cleanly
    try:
        unpack(synthetic, env={})
        raise AssertionError("expected EncryptedError")
    except EncryptedError:
        pass
    print("selftest: type-1 -> synthetic type-2 (random AES-256 key) -> unpack via env vars: "
          "segment SHAs identical, no-key refusal clean. AES PATH PROVEN.")
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv))
