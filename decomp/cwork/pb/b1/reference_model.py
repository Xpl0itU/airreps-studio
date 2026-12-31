"""Independent Python reference model for the PA-1 ANC delta
record (Task PB-B1). Written from the record-layout specification
in NOTES-B1.md, not from the Rust source: the harness compares
the Rust module's behaviour against this model case by case.

Layout (16 bytes LE): magic 'AD', layout version 1, content
version 1, slot id, seal model version, flags (bit0 = enabled),
reserved 0, ANC delta s16 centi-dB, PassThru delta s16 centi-dB,
reserved 0, NVDM-convention checksum pair over bytes 0..13.
Caps: ANC -600..=300, PassThru -600..=600 centi-dB.
"""
import struct

RECORD_LEN = 16
SLOT_BASE = 0xFC23
SLOT_COUNT = 4


def cksum_pair(data: bytes):
    even = 0
    odd = 0
    for i, b in enumerate(data):
        if i % 2 == 0:
            even = (even + b) & 0xFF
        else:
            odd = (odd + b) & 0xFF
    return even, odd


def encode(slot=0, seal=1, enabled=True, anc=0, passthru=0,
           layout=1, content=1, magic=b"AD", flags_extra=0,
           reserved7=0, reserved12=0):
    b = bytearray(RECORD_LEN)
    b[0:2] = magic
    b[2] = layout
    b[3] = content
    b[4] = slot
    b[5] = seal
    b[6] = (0x01 if enabled else 0x00) | flags_extra
    b[7] = reserved7
    struct.pack_into("<h", b, 8, anc)
    struct.pack_into("<h", b, 10, passthru)
    struct.pack_into("<H", b, 12, reserved12)
    e, o = cksum_pair(bytes(b[:14]))
    b[14] = e
    b[15] = o
    return bytes(b)


def parse(raw: bytes):
    """Return dict or None, mirroring the spec's rejections."""
    if len(raw) != RECORD_LEN:
        return None
    if raw[0:2] != b"AD":
        return None
    if raw[2] != 1 or raw[3] != 1:
        return None
    if raw[4] >= SLOT_COUNT:
        return None
    if raw[6] & ~0x01:
        return None
    if raw[7] != 0 or raw[12] != 0 or raw[13] != 0:
        return None
    e, o = cksum_pair(raw[:14])
    if raw[14] != e or raw[15] != o:
        return None
    return {
        "slot": raw[4],
        "seal": raw[5],
        "enabled": bool(raw[6] & 0x01),
        "anc": struct.unpack_from("<h", raw, 8)[0],
        "passthru": struct.unpack_from("<h", raw, 10)[0],
    }


def clamp(v, lo, hi):
    return lo if v < lo else hi if v > hi else v


def apply_anc(stock, raw):
    rec = parse(raw)
    if rec is None or not rec["enabled"]:
        return stock
    return stock + clamp(rec["anc"], -600, 300)


def apply_passthru(stock, raw):
    rec = parse(raw)
    if rec is None or not rec["enabled"]:
        return stock
    return stock + clamp(rec["passthru"], -600, 600)


def adjust_anc(stock, nvkeys):
    """Firmware entry model: slots in order; first valid, enabled
    record whose slot id matches its slot wins; else identity."""
    for slot in range(SLOT_COUNT):
        raw = nvkeys.get(SLOT_BASE + slot)
        if raw is None or len(raw) != RECORD_LEN:
            continue
        rec = parse(raw)
        if rec is not None and rec["enabled"] and rec["slot"] == slot:
            return stock + clamp(rec["anc"], -600, 300)
    return stock
