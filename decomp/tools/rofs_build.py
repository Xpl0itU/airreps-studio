#!/usr/bin/env python3
"""ROFS assembly for the custom build — our own data segment.

The ROFS segment of the custom firmware is assembled here (the M4
assembly step for ROFS) from exactly two inputs:

  * the STOCK segment's entry records and the contents of every
    file we do not change (stock is a build input; entry records
    are kept verbatim except their offset/size fields, which the
    repack recomputes);
  * OUR replacement contents for the 16 files the feature set
    touches, all of which live in the source tree:
      - 14 chimes/clicks in decomp/src/data/rofs/, synthesised
        from chime-spec.json by generate_chimes.py (provenance
        and SHA-256s recorded in that directory's manifest.json,
        re-verified here on every build), and
      - the two voice-prompt tables, generated at build time from
        decomp/src/data/prompt-tables.json (stock entries
        transcribed in source form + our prompt 0x2E insertion).

The one structural change vs stock is the added file
YFY_NT_Slide_Up.mp3 (rid 0x010E, the up-click our directional
swipe speaks): its entry record is the stock Slide_Normal record
with rid and name replaced, inserted immediately before
vpConfig.bin so resource IDs stay sorted — the construction the
catalogue documents (docs/ultra-delta-catalogue.md §6).

Repack layout (the firmware's own format, catalogue §6): 16-byte
header ("ROFS", used, used, count — used = content end rounded up
to 4 KiB), 72-byte entry records, contents 4-byte aligned, 0xFF
fill. Nothing here reads a ULTRA segment.

Verification built into the assembly (any failure aborts):
  * every generated prompt table, with our inserted entry removed,
    byte-equals the stock table in the stock image (the source
    transcription is faithful; the insertion is the only delta);
  * every one of our chimes parses as whole MPEG-1 Layer III
    frames at 48 kHz mono at its specced constant bitrate, with
    no ID3 tag — the format the prompt player expects;
  * the assembled inventory (rid, name, order) equals the stock
    inventory plus the Slide_Up insertion, and the segment fits
    its bounds.
"""
import hashlib
import json
import struct
from pathlib import Path

HERE = Path(__file__).resolve().parent
DATA = HERE.parent / "src" / "data"
ASSETS = DATA / "rofs"
PROMPT_TABLES = DATA / "prompt-tables.json"

HEADER_LEN = 16
ENTRY_LEN = 72
SLIDE_UP_RID = 0x010E
SLIDE_UP_NAME = b"YFY_NT_Slide_Up.mp3"
SLIDE_TEMPLATE_NAME = b"YFY_NT_Slide_Normal.mp3"
INSERT_BEFORE = b"vpConfig.bin"


def require(ok, message):
    if not ok:
        raise ValueError(message)


# ---------------------------------------------------------------- MP3 format
_BITRATES_V1 = [None, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160,
                192, 224, 256, 320, None]
_SR_V1 = [44100, 48000, 32000]


def parse_mp3_frames(data):
    """Parse a byte string as a sequence of MPEG-1 Layer III
    frames. Returns a list of (bitrate_kbps, sample_rate, channels)
    per frame; raises unless the WHOLE input is frames (no ID3, no
    trailing bytes, no Xing — a Xing frame would parse as a frame,
    so callers also check the first frame carries no Xing/Info
    magic in its side-info area)."""
    require(not data.startswith(b"ID3"), "ID3 tag present")
    frames = []
    i = 0
    while i < len(data):
        require(i + 4 <= len(data), "truncated frame header")
        require(data[i] == 0xFF and (data[i + 1] & 0xE0) == 0xE0,
                f"no frame sync at offset {i}")
        ver = (data[i + 1] >> 3) & 3
        layer = (data[i + 1] >> 1) & 3
        bri = (data[i + 2] >> 4) & 0xF
        sri = (data[i + 2] >> 2) & 3
        pad = (data[i + 2] >> 1) & 1
        chan = (data[i + 3] >> 6) & 3
        require(ver == 3 and layer == 1 and bri not in (0, 15)
                and sri != 3,
                f"not an MPEG-1 Layer III frame at offset {i}")
        br = _BITRATES_V1[bri]
        sr = _SR_V1[sri]
        fsize = 144 * br * 1000 // sr + pad
        frames.append((br, sr, 1 if chan == 3 else 2))
        i += fsize
    require(i == len(data), "trailing bytes after last frame")
    return frames


def verify_chime_format(data, bitrate_kbps, name):
    """Assert one of our chimes matches the documented format:
    whole MPEG-1 L3 frames, 48 kHz, mono, one constant bitrate,
    no Xing/Info header frame."""
    frames = parse_mp3_frames(data)
    require(frames, f"{name}: no frames")
    require(all(br == bitrate_kbps and sr == 48000 and ch == 1
                for br, sr, ch in frames),
            f"{name}: frame format drift "
            f"(want {bitrate_kbps} kbps / 48 kHz / mono throughout)")
    # A Xing/Info header would sit in the first frame's side-info
    # area (offset 21 for mono MPEG-1); check the first 40 bytes.
    require(b"Xing" not in data[:40] and b"Info" not in data[:40],
            f"{name}: Xing/Info header frame present")
    return len(frames)


# ---------------------------------------------------------------- prompt tables
def generate_prompt_table(lang_doc, insert_entry):
    """Serialise one prompt table from its source entries plus the
    declared insertion. Returns (table_bytes, table_without_insert)
    so the caller can verify the transcription against stock."""
    entries = [(int(e["id"], 16),
                int(e["rid"], 16) if e["rid"] is not None else None)
               for e in lang_doc["entries"]]
    if insert_entry is not None:
        iid, irid = insert_entry
        ids = [pid for pid, _ in entries]
        at = ids.index(0x29) + 1
        require(ids[at - 1] == 0x29 and iid not in ids,
                "prompt insertion point is not after 0x29")
        full = entries[:at] + [(iid, irid)] + entries[at:]
    else:
        full = entries

    def serialise(ents):
        out = bytearray([len(ents)])
        for pid, rid in ents:
            out.append(pid)
            if rid is None:
                out.append(0)
            else:
                out.append(1)
                out += struct.pack("<H", rid)
        return bytes(out)

    return serialise(full), serialise(entries)


def build_prompt_tables(stock_tables):
    """Generate both prompt tables from prompt-tables.json.
    stock_tables: {file name: stock bytes} for the faithfulness
    check. Returns {file name: our table bytes}."""
    doc = json.loads(PROMPT_TABLES.read_text())
    ins = doc["our_change"]["insert"]
    iid = int(ins["id"], 16)
    out = {}
    for lang in doc["languages"]:
        fname = lang["file"]
        val = doc["our_change"]["values"][fname]
        irid = int(val, 16) if val is not None else None
        table, without = generate_prompt_table(lang, (iid, irid))
        require(without == stock_tables[fname],
                f"{fname}: source transcription does not reproduce "
                f"the stock table — refusing to build on it")
        out[fname] = table
    return out


# ---------------------------------------------------------------- ROFS segment
def rofs_entries(rofs):
    magic, _, _, count = struct.unpack_from("<4sIII", rofs, 0)
    require(magic == b"ROFS", "Bad ROFS magic")
    out = []
    for i in range(count):
        entry = bytearray(rofs[HEADER_LEN + ENTRY_LEN * i:
                               HEADER_LEN + ENTRY_LEN * (i + 1)])
        offset, size = struct.unpack_from("<II", entry, 40)
        out.append((entry, bytes(rofs[offset:offset + size])))
    return out


def entry_key(entry):
    rid = struct.unpack_from("<H", entry, 0)[0]
    name = bytes(entry[4:36].split(b"\0")[0])
    return rid, name


def inventory(rofs):
    """[(rid, name, size, sha256)] for an assembled segment — the
    audit view of a ROFS."""
    out = []
    for entry, content in rofs_entries(rofs):
        rid, name = entry_key(entry)
        out.append((rid, name.decode(), len(content),
                    hashlib.sha256(content).hexdigest()))
    return out


def our_chime_contents():
    """Load our generated chime assets, verifying each against the
    provenance manifest and the format spec. Returns
    {file name: (bytes, frame count)}."""
    manifest = json.loads((ASSETS / "manifest.json").read_text())
    require(manifest.get("generated_by") == "generate_chimes.py",
            "rofs asset manifest is not our generated set")
    out = {}
    for f in manifest["files"]:
        data = (ASSETS / f["name"]).read_bytes()
        require(hashlib.sha256(data).hexdigest() == f["sha256"],
                f"{f['name']}: bytes differ from the generated "
                f"asset manifest — regenerate with "
                f"generate_chimes.py")
        frames = verify_chime_format(data, f["bitrate_kbps"],
                                      f["name"])
        require(frames == f["frames"],
                f"{f['name']}: frame count drift")
        out[f["name"]] = (data, frames)
    return out


def build_rofs(stock_raw, bounds):
    """Assemble the custom ROFS segment. stock_raw is the full
    stock raw image; bounds the model's segment bounds. Returns
    (segment bytes, inventory list)."""
    stock_rofs = bytes(stock_raw[bounds[3]:bounds[4]])
    stock_entries = rofs_entries(stock_rofs)
    stock_tables = {name.decode(): content
                    for entry, content in stock_entries
                    for _rid, name in [entry_key(entry)]
                    if name.endswith(b".bin") and b"Config" not in name}
    tables = build_prompt_tables(stock_tables)
    chimes = our_chime_contents()
    replacements = {name: data for name, (data, _n) in chimes.items()}
    replacements.update(tables)

    files = []
    extra = None
    for entry, content in stock_entries:
        key = entry_key(entry)
        name = key[1].decode()
        if name in replacements:
            content = replacements[name]
        if key[1] == SLIDE_TEMPLATE_NAME:
            extra = entry.copy()
            struct.pack_into("<H", extra, 0, SLIDE_UP_RID)
            extra[4:36] = (SLIDE_UP_NAME + b"\0").ljust(32, b"\xff")
        if key[1] == INSERT_BEFORE and extra is not None:
            require(SLIDE_UP_NAME.decode() in replacements,
                    "Slide_Up content missing from our assets")
            files.append((extra,
                          replacements[SLIDE_UP_NAME.decode()]))
        files.append((entry, content))
    require(extra is not None, "Slide_Normal template entry not found")

    # Inventory contract: stock order + the one insertion.
    expected = [entry_key(e) for e, _ in stock_entries]
    at = expected.index((0x7100, INSERT_BEFORE))
    expected.insert(at, (SLIDE_UP_RID, SLIDE_UP_NAME))
    require([entry_key(e) for e, _ in files] == expected,
            "ROFS inventory differs from stock + Slide_Up insertion")

    rofs_len = bounds[4] - bounds[3]
    out = bytearray(b"\xff" * rofs_len)
    pos = HEADER_LEN + ENTRY_LEN * len(files)
    for index, (entry, content) in enumerate(files):
        pos = (pos + 3) & ~3
        require(pos + len(content) <= rofs_len,
                f"ROFS overflow at index {index}")
        struct.pack_into("<II", entry, 40, pos, len(content))
        out[HEADER_LEN + ENTRY_LEN * index:
            HEADER_LEN + ENTRY_LEN * (index + 1)] = entry
        out[pos:pos + len(content)] = content
        pos += len(content)
    used = (pos + 4095) & ~4095
    struct.pack_into("<4sIII", out, 0, b"ROFS", used, used,
                     len(files))
    segment = bytes(out)
    require([entry_key(e) for e, _ in rofs_entries(segment)]
            == expected, "ROFS round-trip inventory mismatch")
    return segment, inventory(segment)
