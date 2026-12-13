#!/usr/bin/env python3
"""NVDM assembly for the custom build — source-defined records only.

The NVDM segment of the custom firmware is the stock segment with
exactly the records our source tree defines rewritten, applied by
this module (the M4 assembly step for NVDM):

  * the Bluetooth name records listed in
    decomp/src/data/nvdm-defaults.json (group AB15, items 3901 /
    F202 / F203) take the name value defined there ("AirPods Pro",
    replacing the stock "cc ultimate" — and only where the stock
    payload is exactly that stock value);
  * the firmware version record (AB15 / FC06) takes the build's
    version tag, passed in by the caller — a build parameter,
    never a constant (nvdm-defaults.json records the constraint:
    at most 28 bytes including the NUL, in lockstep with the FOTA
    header TLV 0x0013).

Every other record is carried from stock byte-for-byte. Records
are re-serialised sector by sector with recomputed offsets and
record checksums (the firmware's own checksum: even/odd byte sums
restarting at each of the record's three sections — header, names,
payload). Nothing here reads a ULTRA segment; the input is the
stock image plus the source data file.

The function asserts the record-level contract on the way: the
stock segment must hold the expected record count, every record
checksum must verify before and after, and the set of records
whose payload changed must be exactly the defined set.
"""
import json
import struct
from pathlib import Path

HERE = Path(__file__).resolve().parent
DEFAULTS_PATH = HERE.parent / "src" / "data" / "nvdm-defaults.json"

SECTOR = 4096
RECORD_MAGIC = 0xFC


def require(ok, message):
    if not ok:
        raise ValueError(message)


def record_checksum(record):
    """The NVDM record checksum: even/odd byte indexing restarts at
    each of the three sections (header 20 bytes minus the leading
    status byte, names, payload)."""
    names_end = 20 + record[6] + record[7]
    sections = (record[1:20], record[20:names_end], record[names_end:])
    return bytes(sum(sum(s[k::2]) for s in sections) % 256
                 for k in (0, 1))


def _record_key(group, item):
    return group.encode() + b"\0" + item.encode() + b"\0"


def load_defaults(path=DEFAULTS_PATH, model=None):
    doc = json.loads(Path(path).read_text())
    name = doc["bluetooth_name"]
    version = doc["firmware_version_record"]
    # Per-model name value (nvdm-defaults.json "value_per_model"):
    # S605 is the AirPods 4 model and takes "AirPods"; every other
    # model takes the document's "value" ("AirPods Pro"). With no
    # model given the document value is returned, exactly as before.
    value = name["value"]
    if model is not None:
        value = name.get("value_per_model", {}).get(model, value)
    return {
        "stock_name": name["stock_value"].encode(),
        "name": value.encode(),
        "name_records": {_record_key(r["group"], r["item"])
                         for r in name["nvdm_records"]},
        "version_record": _record_key(version["group"],
                                      version["item"]),
        "max_tag_bytes_incl_nul": version["max_tag_bytes_incl_nul"],
    }


def parse_records(raw, bounds):
    """Parse an NVDM segment into {record key: payload}, verifying
    every record checksum — the read side used by build audits."""
    records = {}
    for sector in range(bounds[2], bounds[3], SECTOR):
        require(raw[sector:sector + 4] == b"NVDM", "Bad NVDM sector")
        pos = sector + 12
        while pos < sector + SECTOR and raw[pos] == RECORD_MAGIC:
            hdr = raw[pos:pos + 20]
            _, _, _, _, _, g_len, i_len, size, _, _, _, _ = \
                struct.unpack("<BBBBHBBHBBII", hdr)
            names = bytes(raw[pos + 20:pos + 20 + g_len + i_len])
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            require(record_checksum(raw[pos:data_end])
                    == raw[data_end:data_end + 2],
                    f"Bad NVDM record checksum at {pos:#x}")
            records[names] = bytes(raw[data_start:data_end])
            pos = data_end + 2
    return records


def assemble_nvdm(raw, bounds, version_tag, stock_tag,
                  expected_records=320, defaults=None):
    """Rewrite the defined records of the stock NVDM segment in
    `raw` (a bytearray raw image) in place. Returns the set of
    record keys whose payload changed."""
    d = defaults or load_defaults()
    require(len(version_tag) + 1 <= d["max_tag_bytes_incl_nul"],
            "version tag exceeds the FC06 record's byte budget")
    nvdm_start, rofs_start = bounds[2], bounds[3]
    changed = set()
    checked = 0
    sectors_parsed = []
    for sec_idx, sector in enumerate(range(nvdm_start, rofs_start,
                                            SECTOR)):
        require(raw[sector:sector + 4] == b"NVDM",
                f"Bad NVDM sector {sec_idx}")
        parsed = []
        pos = sector + 12
        while pos < sector + SECTOR and raw[pos] == RECORD_MAGIC:
            hdr = bytearray(raw[pos:pos + 20])
            status, pnum, _, rsv2, off_f, g_len, i_len, size, _, \
                typ, _, _ = struct.unpack("<BBBBHBBHBBII", hdr)
            require(status == RECORD_MAGIC and pnum == sec_idx
                    and rsv2 == 0xFF and typ == 1,
                    f"Unexpected NVDM header at {pos:#x}")
            require(off_f == pos - (sector + 12),
                    f"Offset mismatch at {pos:#x}")
            names = bytes(raw[pos + 20:pos + 20 + g_len + i_len])
            data_start = pos + 20 + g_len + i_len
            data_end = data_start + size
            require(data_end + 2 <= sector + SECTOR
                    and record_checksum(raw[pos:data_end])
                    == raw[data_end:data_end + 2],
                    f"Bad record checksum at {pos:#x}")
            payload = bytes(raw[data_start:data_end])
            checked += 1
            if names in d["name_records"]:
                require(payload == d["stock_name"],
                        f"Unexpected stock payload in name record "
                        f"{names!r}: {payload!r}")
                changed.add(names)
                payload = d["name"]
            elif names == d["version_record"]:
                require(payload == stock_tag,
                        f"Unexpected FC06 payload: {payload!r}")
                changed.add(names)
                payload = version_tag
            parsed.append((hdr, names, payload))
            pos = data_end + 2
        require(all(b == 0xFF for b in raw[pos:sector + SECTOR]),
                f"Non-FF trailing bytes in NVDM sector {sec_idx}")
        sectors_parsed.append(parsed)

    expected = d["name_records"] | {d["version_record"]}
    require(checked == expected_records and changed == expected,
            f"Unexpected NVDM change set: checked={checked} "
            f"changed={changed}")

    last_active = max(i for i, recs in enumerate(sectors_parsed)
                      if recs)
    overflow = []
    for sec_idx, sector in enumerate(range(nvdm_start, rofs_start,
                                            SECTOR)):
        parsed = sectors_parsed[sec_idx]
        if sec_idx == last_active and overflow:
            parsed = parsed + overflow
            overflow = []
        rebuilt = bytearray(b"\xff" * SECTOR)
        rebuilt[:12] = raw[sector:sector + 12]
        cursor = 12
        for hdr, names, payload in parsed:
            rec_len = 20 + len(names) + len(payload) + 2
            if cursor + rec_len > SECTOR:
                require(sec_idx < last_active,
                        f"NVDM sector {sec_idx} overflow")
                overflow.append((hdr, names, payload))
                continue
            hdr[1] = sec_idx
            struct.pack_into("<H", hdr, 4, cursor - 12)
            struct.pack_into("<H", hdr, 8, len(payload))
            rec = bytes(hdr) + names + payload
            end = cursor + len(rec) + 2
            rebuilt[cursor:end] = rec + record_checksum(rec)
            cursor = end
        raw[sector:sector + SECTOR] = rebuilt
    require(not overflow,
            f"Unplaced NVDM overflow records: {len(overflow)}")
    return changed
