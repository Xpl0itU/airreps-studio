#!/usr/bin/env python3
"""Function census of the S605 CM4 application segment — traversal-based.

The S605 counterpart of tools/census.py (S865), run under the same
method so the two inventories are comparable: CFG traversal from
proven roots (known entries + scatter-translated vector-table
entries), bl/blx targets become entries, pc-relative literal pools
are marked as data, saturation, a pointer-target phase (data words
holding entry|1 become "probable" roots), then a prologue scan of
unexplored non-data bytes for pointer-only functions ("heuristic"
tier), traversed likewise, to a fixpoint. The traversal engine is
census.py's own Census class, imported — not reimplemented — so the
discovery semantics are identical by construction. As a self-check
this tool first re-runs the S865 census in-process and refuses to
write any S605 output unless it reproduces the shipped
census-s865.json exactly (address set, sizes, confidences).

Adaptations vs census.py, each forced by the S605 image and each
verified from the package/image itself (see the segment_layout
block written into the output summary):

  * Image: unpacked_V310.1.605.27_host-stock_fota.bin.raw (stock
    package SHA-256 a7f2fe02..., provenance-verified corpus copy).
  * APP_RAW = 0xBE000, APP_LEN = 0x199000 (S865: 0xA8000/0x19D000).
    Proven by the package header: the four mover entries (src in
    file coordinates, length, flash destination) and the TLV 0x0014
    region SHA-256s, which match the raw slices at exactly these
    bounds. APP_BASE is unchanged (0x081CA000): the CM4 mover
    destination is 0x1CA000 on both models, as are the NVDM
    (0x408000) and ROFS (0x46F000) destinations; only the DSP0 and
    CM4 lengths differ.
  * Vector table: located by the same signature scan the S865 app
    map used (initial SP 0x04030000 followed by the reset pointer
    0x081CA001) -> flash 0x0833E5AC, the single candidate in the
    segment (S865 hardcodes its map-derived 0x08342828).
  * Scatter WINDOWS decoded from S605's own reset literal pool (the
    reset instruction stream is byte-identical to S865's; only the
    pool values differ): SRAM copy [0x04000000, +0x243CC) from
    0x0833E5AC (same size as S865), second window part 1
    [0x14200000, +0x6D20) from 0x08335424, part 2 [0x14206D20,
    +0x20E0) from 0x0833C144 — part 2 is 0x1C0 bytes shorter than
    S865's because the second RAM copy ends at 0x14208E00 on S605
    (0x14208FC0 on S865).
  * KNOWN roots from S605's reset decode: reset / scatter_copy /
    scatter_zero sit at the same offsets as S865 (the two helpers
    are byte-identical to S865's proven forms); cache_setup
    0x08264670 (reset's bl target), pre_main 0x08264640 and main
    0x0825FE90 (reset's final blx/bx literal-pool pointers).
  * tiers_initial starts at zero across the board: census.py's
    hardcoded S865 values (one byte-identical scatter_copy, one
    semantically verified nvdm checksum) are S865 harness results
    and do not transfer. S605 content overlap with S865 is reported
    separately (overlap_with_s865) and is not a tier claim.

Cross-checks written into the summary:
  * segment_layout — movers + region SHA-256 verification.
  * registry_scanner — the boot-region registry scanner's presence
    from the image side: the DUMMYEND magic pair (0x4D4D5544 /
    0x444E4559) as literal-pool words, their owning census
    function, and the structural comparison with S865's build_index.
  * target_605 — every TARGET_605 address (airoha_targets.h) and
    every catalogue patch site checked against census boundaries,
    in three classes (function start required / inside an extent /
    data, must not be a start).
  * overlap_with_s865 — per-function content match against the
    S865 census: exact extent bytes, and a normalised instruction
    stream (literal pools excluded; call and out-of-function
    branch immediates replaced by tokens), overall and by
    confidence tier. Names are inherited into the ledger only
    where an S605 function content-matches an S865 function whose
    name is semantic (names.json confidence known/evidence, name
    not embedding its own address) or one of census.py's KNOWN.

Outputs: decomp/census-s605.json and decomp/ledger-s605.json
(the per-model ledger precedent: ledger.json is S865's;
ledger-bootregion.json is the boot region's).
Pure static analysis; no target code is executed.
"""
import hashlib
import json
import struct
import sys
from collections import Counter, defaultdict
from datetime import datetime, timezone
from pathlib import Path

from capstone.arm import ARM_OP_IMM

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
sys.path.insert(0, str(HERE))
import census as census_mod  # noqa: E402  (the S865 tool; engine + constants)

FIRMWARE = Path.home() / "workspace/airreps/firmware"
PKG_605 = FIRMWARE / "V310.1.605.27_host-stock_fota.bin"
RAW_605 = FIRMWARE / "unpacked_V310.1.605.27_host-stock_fota.bin.raw"
RAW_865 = FIRMWARE / "unpacked_V310.1.865.10_fota.bin.raw"
OUT_CENSUS = DECOMP / "census-s605.json"
OUT_LEDGER = DECOMP / "ledger-s605.json"

APP_BASE = 0x081CA000
APP_RAW_605, APP_LEN_605 = 0xBE000, 0x199000
APP_RAW_865, APP_LEN_865 = 0xA8000, 0x19D000

KNOWN_605 = {
    0x081CA000: "reset", 0x081CA180: "scatter_copy", 0x081CA190: "scatter_zero",
    0x08264670: "cache_setup", 0x08264640: "pre_main", 0x0825FE90: "main",
}
WINDOWS_605 = [(0x04000000, 0x0833E5AC, 0x243CC),   # SRAM copy (vector table + data/code)
               (0x14200000, 0x08335424, 0x6D20),    # second window, part 1
               (0x14206D20, 0x0833C144, 0x20E0)]    # second window, part 2
VT_865 = 0x08342828

DUMMY_WORD, END_WORD = 0x4D4D5544, 0x444E4559


# ---------------------------------------------------------------- layout

def parse_package_layout(pkg_bytes):
    """Decode the FOTA header TLVs; return movers + stored region SHAs."""
    tlvs = {}
    off = 0x100
    while off < 0x400:
        t, l = struct.unpack_from("<HH", pkg_bytes, off)
        if t == 0xFFFF:
            break
        tlvs[t] = pkg_bytes[off + 4:off + 4 + l]
        off += 4 + l
    movers = []
    mv = tlvs[0x0012]
    count = struct.unpack_from("<I", mv, 0)[0]
    for i in range(count):
        src, length, dst = struct.unpack_from("<III", mv, 4 + 12 * i)
        movers.append({"src_file_offset": src, "length": length, "dst_flash": dst})
    rh = tlvs[0x0014]
    n = struct.unpack_from("<I", rh, 0)[0]
    region_shas = [rh[4 + 32 * i:4 + 32 * (i + 1)].hex() for i in range(n)]
    version = tlvs[0x0013].split(b"\x00")[0].decode()
    chip = tlvs[0x0020].split(b"\x00")[0].decode()
    return movers, region_shas, version, chip


def segment_layout():
    pkg = PKG_605.read_bytes()
    raw = RAW_605.read_bytes()
    movers, stored_shas, version, chip = parse_package_layout(pkg)
    bounds = [0]
    for m in movers:
        bounds.append(bounds[-1] + m["length"])
    checks = []
    for i, m in enumerate(movers):
        seg = raw[bounds[i]:bounds[i + 1]]
        checks.append({
            "index": i,
            "raw_offset": bounds[i],
            "length": m["length"],
            "dst_flash": m["dst_flash"],
            "src_matches_raw_offset_plus_0x1000": m["src_file_offset"] == bounds[i] + 0x1000,
            "region_sha256_match": hashlib.sha256(seg).hexdigest() == stored_shas[i],
        })
    return {
        "package": PKG_605.name,
        "package_sha256": hashlib.sha256(pkg).hexdigest(),
        "version_tag": version,
        "chip_tlv": chip,
        "header_sha256_valid": hashlib.sha256(pkg[0x100:]).digest() == pkg[:32],
        "movers": checks,
        "cm4": {"raw_offset": bounds[1], "length": movers[1]["length"],
                "base": APP_BASE, "dst_flash": movers[1]["dst_flash"]},
        "all_region_sha256_match": all(c["region_sha256_match"] for c in checks),
    }


def find_vector_table(app):
    pat = struct.pack("<II", 0x04030000, APP_BASE | 1)
    hits, i = [], app.find(pat)
    while i != -1:
        hits.append(APP_BASE + i)
        i = app.find(pat, i + 1)
    return hits


# ---------------------------------------------------------------- census

def translate_runtime(addr, windows):
    for base, flash, size in windows:
        if base <= addr < base + size:
            f = flash + (addr - base)
            return f if APP_BASE <= f < APP_BASE + 0x200000 else None
    return None


def run_census(app, seg_len, known, windows, vt_flash):
    """census.py main()'s phases, parameterised. Returns (cz, funcs)."""
    census_mod.APP_END = APP_BASE + seg_len
    cz = census_mod.Census(app)

    vec_targets = set()
    vt_off = vt_flash - APP_BASE
    for i in range(64):
        v = struct.unpack_from("<I", app, vt_off + 4 * i)[0]
        if v & 1 and v > 0x10000:
            f = translate_runtime(v & ~1, windows)
            if f is not None and APP_BASE <= f < APP_BASE + seg_len:
                vec_targets.add(f)
    for a in known:
        cz.add_entry(a, "known")
    for a in sorted(vec_targets):
        cz.add_entry(a, "vector_table")

    done = set()
    work = list(cz.entries)
    while work:
        e = work.pop()
        if e in done:
            continue
        done.add(e)
        cz.extents[e] = cz.traverse(e)
        work.extend(a for a in cz.entries if a not in done)
        work = list(dict.fromkeys(work))

    cz.call_evidence = "call_target_p"
    ptr_roots = set()
    for off in range(0, seg_len - 4, 4):
        v = struct.unpack_from("<I", app, off)[0]
        if not (v & 1):
            continue
        t = v & ~1
        cand = t if APP_BASE <= t < APP_BASE + seg_len else translate_runtime(t, windows)
        if cand is None or cand in cz.entries or cand in cz.data:
            continue
        if cz.decode(cand) is not None:
            ptr_roots.add(cand)
    for t in sorted(ptr_roots):
        cz.add_entry(t, "pointer_target")
    work = [a for a in cz.entries if a not in done]
    while work:
        e = work.pop()
        if e in done:
            continue
        done.add(e)
        cz.extents[e] = cz.traverse(e)
        work.extend(a for a in cz.entries if a not in done)
    cz.call_evidence = "call_target"

    def scan_prologues():
        found = []
        off = 0
        while off < seg_len - 4:
            addr = APP_BASE + off
            if addr in cz.insns or addr in cz.data or addr in cz.entries:
                off += 2
                continue
            hw = struct.unpack_from("<H", app, off)[0]
            hw2 = struct.unpack_from("<I", app, off)[0]
            if 0xB500 <= hw <= 0xB5FF or hw2 & 0xFFFFFE00 == 0xE92D4000:
                found.append(addr)
            off += 2
        return found

    rounds = 0
    cz.call_evidence = "call_target_h"
    while True:
        cand = scan_prologues()
        new = [c for c in cand if cz.add_entry(c, "prologue_scan")]
        if not new:
            break
        rounds += 1
        for e in new:
            if e not in done:
                done.add(e)
                cz.extents[e] = cz.traverse(e)
        work = [a for a in cz.entries if a not in done]
        while work:
            e = work.pop()
            if e in done:
                continue
            done.add(e)
            cz.extents[e] = cz.traverse(e)
            work.extend(a for a in cz.entries if a not in done)
        if rounds > 6:
            break
    cz.call_evidence = "call_target"

    entry_set = set(cz.entries)
    ptr_refs = Counter()
    for off in range(0, seg_len - 4, 4):
        v = struct.unpack_from("<I", app, off)[0]
        if v & 1 and (v & ~1) in entry_set:
            ptr_refs[v & ~1] += 1

    funcs = []
    for e in sorted(cz.entries):
        ext = cz.extents.get(e, {"size": 0, "has_call": False, "pools": set(), "end": e})
        ev = cz.entries[e]
        if ev & {"known", "vector_table", "call_target"}:
            conf = "confirmed"
        elif ev & {"pointer_target", "call_target_p"} or ptr_refs.get(e, 0) > 0:
            conf = "probable"
        else:
            conf = "heuristic"
        funcs.append({
            "address": e,
            "size": ext["size"],
            "leaf": not ext["has_call"],
            "calls": sorted(cz.calls.get(e, ())),
            "called_by_sites": len(cz.call_sites.get(e, [])),
            "evidence": sorted(ev),
            "confidence": conf,
            "pointer_refs": ptr_refs.get(e, 0),
            "has_literal_pool": bool(ext["pools"]),
            "name": known.get(e),
        })
    site_owner = {}
    for f in funcs:
        for a in range(f["address"], f["address"] + max(f["size"], 2)):
            site_owner.setdefault(a, f["address"])
    callers = defaultdict(set)
    for t, sites in cz.call_sites.items():
        for s in sites:
            o = site_owner.get(s)
            if o is not None and o != t:
                callers[t].add(o)
    for f in funcs:
        f["caller_count"] = len(callers.get(f["address"], ()))
    stats = {
        "pointer_target_roots": len(ptr_roots),
        "vector_table_roots": len(vec_targets),
        "prologue_scan_rounds": rounds,
        "instructions_visited": len(cz.insns),
        "code_bytes_visited": sum(i.size for i in cz.insns.values()),
        "literal_pool_halfwords_marked": len(cz.data),
    }
    return cz, funcs, stats


# ---------------------------------------------------------------- overlap

def extent_hash(app, base, f):
    if f["size"] <= 0:
        return None
    off = f["address"] - base
    return hashlib.sha256(app[off:off + f["size"]]).hexdigest()


def normalised_hash(cz, app, base, f):
    ext = cz.extents.get(f["address"])
    if ext is None or not ext["visited"]:
        return None
    lo, hi = f["address"], f["address"] + f["size"]
    h = hashlib.sha256()
    for addr in sorted(ext["visited"]):
        ins = cz.insns[addr]
        off = addr - base
        raw = app[off:off + ins.size]
        m, ops = ins.mnemonic, ins.operands
        replace = False
        if m in ("bl", "blx") and ops and ops[0].type == ARM_OP_IMM:
            replace = True
        elif m.startswith("b") and m not in ("bic", "bfc", "bfi", "bkpt", "blx") \
                and ops and ops[0].type == ARM_OP_IMM:
            if not (lo <= (ops[0].imm & ~1) < hi):
                replace = True
        elif m in ("cbz", "cbnz") and ops and ops[-1].type == ARM_OP_IMM:
            if not (lo <= (ops[-1].imm & ~1) < hi):
                replace = True
        elif m.startswith("ldr") and ins.op_str.startswith("pc,"):
            replace = True
        h.update(b"\xfe" + bytes([ins.size]) if replace else raw)
    return h.hexdigest()


# ---------------------------------------------------------------- checks

def pool_owners(cz, words):
    owners = {}
    for e, ext in cz.extents.items():
        pools = ext.get("pools", set())
        for w in words:
            if w in pools or (w + 2) in pools:
                owners.setdefault(w, []).append(e)
    return owners


def registry_check(cz605, cz865):
    out = {}
    for label, cz, words in (("s865", cz865, (0x081E5BD8, 0x081E5BF4)),
                             ("s605", cz605, (0x081E5C10, 0x081E5C2C))):
        owners = pool_owners(cz, words)
        both = sorted(set(owners.get(words[0], [])) & set(owners.get(words[1], [])))
        out[label] = {
            "dummy_word": hex(words[0]), "end_word": hex(words[1]),
            "word_spacing": words[1] - words[0],
            "owners_dummy": [hex(a) for a in owners.get(words[0], [])],
            "owners_end": [hex(a) for a in owners.get(words[1], [])],
            "owner_of_both": [hex(a) for a in both],
            "owner_extent_size": (cz.extents[both[0]]["size"] if both else None),
            "pool_offset_in_owner": (words[0] - both[0] if both else None),
        }
    o865, o605 = out["s865"], out["s605"]
    out["comparison"] = {
        "s865_owner_is_build_index_0x081e5ac8": o865["owner_of_both"] == ["0x81e5ac8"],
        "same_word_spacing": o865["word_spacing"] == o605["word_spacing"],
        "same_pool_offset_in_owner": o865["pool_offset_in_owner"] == o605["pool_offset_in_owner"],
        "same_owner_extent_size": o865["owner_extent_size"] == o605["owner_extent_size"],
    }
    return out


def registry_neighbourhood(funcs_by_image):
    """Entries immediately below the scanner owner, per image: on S865
    the 82-byte entry directly below build_index is the registry
    search function (0x081E5A68); a structural mirror on S605 is
    evidence the whole registry cluster is present, not just the
    magic constants."""
    out = {}
    for label, (funcs, owner) in funcs_by_image.items():
        below = sorted(f["address"] for f in funcs if f["address"] < owner)[-3:]
        sizes = {hex(a): next(f["size"] for f in funcs if f["address"] == a)
                 for a in below}
        out[label] = {"entries_below_owner": [hex(a) for a in below],
                      "sizes": sizes}
    out["sizes_match"] = list(out["s865"]["sizes"].values()) == \
        list(out["s605"]["sizes"].values())
    return out


def target_605_check(app, funcs):
    entries = {f["address"] for f in funcs}
    extents = [(f["address"], f["address"] + f["size"]) for f in funcs if f["size"] > 0]

    def owner_of(addr):
        # Smallest containing extent: the census legitimately contains
        # ~100 fall-through mega-extents (>64 KiB, present identically
        # in the shipped S865 census), and first-match ownership would
        # attribute everything to them.
        cands = [(hi - lo, lo) for lo, hi in extents if lo <= addr < hi]
        return min(cands)[1] if cands else None

    hdr = (HERE.parent / "src/magicpairing/airoha_targets.h").read_text()
    sec = hdr.split("#elif defined(TARGET_605)")[1].split("#else")[0]
    defines = {}
    for line in sec.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[0] == "#define":
            try:
                defines[parts[1]] = int(parts[2].rstrip("u"), 0)
            except ValueError:
                pass
    seg_lo, seg_hi = APP_BASE, APP_BASE + APP_LEN_605
    resume = {"ADDR_AACP_FREE_EXIT", "ADDR_AACP_UNK_RESUME", "ADDR_AWS_RX_RESUME"}
    class_a, class_b = {}, {}
    for name, a in sorted(defines.items()):
        if not name.startswith("ADDR_"):
            continue
        if not (seg_lo <= a < seg_hi):
            class_b.setdefault("out_of_segment", []).append([name, hex(a)])
        elif name in resume:
            class_b.setdefault("addr_resume_points", []).append([name, hex(a), hex(owner_of(a) or 0)])
        else:
            class_a[name] = a
    extra_a = {"module_cave_entry": 0x0822FBF8, "hook_aacp_unknown_op": 0x08259590,
               "hook_partner_aws_rx": 0x0825A560, "hook_ble_adv_encrypt": 0x0825DEC0,
               "gate_function_entry": 0x08261EE0}
    class_a.update(extra_a)
    a_results = {}
    for name, a in sorted(class_a.items()):
        a_results[name] = {"address": hex(a), "is_function_start": a in entries,
                           "inside_extent_of": hex(owner_of(a) or 0) if a not in entries else None}
    b_sites = {"aacp_send_bl": 0x08259944, "newton_sub_init_call": 0x08259A3E,
               "inforsp_bl": 0x082799C8, "popup_fallback_1": 0x0825B8B6,
               "popup_fallback_2": 0x0825B912, "swipe_handler_patch": 0x0824E2E8,
               "swipe_branch_1": 0x0824E30A,
               "swipe_branch_2": 0x0824E326, "name_reset_imm_1": 0x0825A872,
               "name_reset_imm_2": 0x0825A87E, "name_reset_imm_3": 0x0825A8A8,
               "name_reset_imm_4": 0x0825A8B2}
    b_results = {}
    for name, a in sorted(b_sites.items()):
        b_results[name] = {"address": hex(a), "is_function_start": a in entries,
                           "inside_extent_of": hex(owner_of(a) or 0)}
    c_sites = {"atci_table_entry": 0x0830D8CC, "link_key_table": 0x0821F224,
               "stock_enc_key": defines.get("STOCK_ENC_KEY_FLASH_ADDR"),
               "caps_packet": 0x08306F68, "name_rodata_1": 0x083136A4,
               "name_rodata_2": 0x083136AD}
    c_results = {}
    for name, a in sorted(c_sites.items()):
        if a is None:
            continue
        c_results[name] = {"address": hex(a), "is_function_start": a in entries,
                           "inside_extent_of": hex(owner_of(a) or 0)}
    atci_val = struct.unpack_from("<I", app, 0x0830D8CC - APP_BASE)[0]
    return {
        "notes": [
            "ADDR_L2CAP_WRITE_U32LE (0x0827FF14) is a real 16-byte leaf "
            "(lsrs/strb byte stores, bx lr) and the bl at the InfoRsp site "
            "0x082799C8 targets it, but it is not a census entry: its "
            "caller's census extent is under-extended (the bl was never "
            "visited), the census's documented limitation. The identical "
            "miss exists in the shipped S865 census for its own "
            "write_u32le (0x0827DDB4) — a symmetric method limitation, "
            "not an S605 anomaly; the module build takes the address "
            "from airoha_targets.h, not from the census.",
            "The swipe patch site 0x0824E2E8 is class B, not a function "
            "start: it decodes as a mid-function instruction (bne) "
            "inside the census function at 0x0824E2CC — upstream's "
            "builder patches the prompt-selection sequence in place.",
        ],
        "class_a_function_starts": a_results,
        "class_a_all_starts_except_noted": all(
            r["is_function_start"] for n, r in a_results.items()
            if n != "ADDR_L2CAP_WRITE_U32LE"),
        "class_a_misses": [n for n, r in a_results.items()
                           if not r["is_function_start"]],
        "class_b_inside_extents": b_results,
        "class_b_all_inside": all(r["inside_extent_of"] != "0x0" for r in b_results.values()),
        "class_b_resume_points": class_b.get("addr_resume_points", []),
        "class_c_data": c_results,
        "class_c_none_starts": all(not r["is_function_start"] for r in c_results.values()),
        "out_of_segment_by_design": class_b.get("out_of_segment", []),
        "atci_entry_value": hex(atci_val),
        "atci_entry_target_is_census_entry": (atci_val & ~1) in entries,
    }


# ---------------------------------------------------------------- main

def summary_for(funcs, stats, seg_len, image_name, extra):
    code_bytes = stats["code_bytes_visited"]
    s = {
        "segment": {"base": APP_BASE, "length": seg_len,
                    "raw_offset": APP_RAW_605, "image": image_name},
        "function_count_total": len(funcs),
        "function_count_confirmed": sum(1 for f in funcs if f["confidence"] == "confirmed"),
        "function_count_heuristic_only": sum(1 for f in funcs if f["confidence"] == "heuristic"),
        "function_count_probable": sum(1 for f in funcs if f["confidence"] == "probable"),
        "pointer_target_roots": stats["pointer_target_roots"],
        "heuristic_with_pointer_ref": sum(1 for f in funcs if f["confidence"] == "heuristic" and f["pointer_refs"] > 0),
        "heuristic_without_any_ref": sum(1 for f in funcs if f["confidence"] == "heuristic" and f["pointer_refs"] == 0 and f["called_by_sites"] == 0),
        "leaf_count": sum(1 for f in funcs if f["leaf"]),
        "leaf_confirmed": sum(1 for f in funcs if f["leaf"] and f["confidence"] == "confirmed"),
        "instructions_visited": stats["instructions_visited"],
        "code_bytes_visited": code_bytes,
        "code_coverage_of_segment": round(code_bytes / seg_len, 4),
        "literal_pool_halfwords_marked": stats["literal_pool_halfwords_marked"],
        "vector_table_roots": stats["vector_table_roots"],
        "prologue_scan_rounds": stats["prologue_scan_rounds"],
        "size_buckets": dict(Counter(
            "<=16" if f["size"] <= 16 else "17-32" if f["size"] <= 32 else
            "33-64" if f["size"] <= 64 else "65-128" if f["size"] <= 128 else
            "129-256" if f["size"] <= 256 else "257-1024" if f["size"] <= 1024 else ">1024"
            for f in funcs)),
        "tiers_initial": {
            "identified/bounded": len(funcs),
            "decompiled-to-C": 0,
            "byte-identical-recompiled": 0,
            "semantically-verified-only": 0,
        },
        "method": ("CFG traversal from proven roots (known entries + scatter-translated "
                   "vector-table entries); bl/blx targets become entries; pc-relative "
                   "literal pools marked as data; saturation, then prologue scan of "
                   "unexplored non-data bytes for pointer-only functions (heuristic "
                   "tier), traversed likewise; repeat to fixpoint. Engine: census.py's "
                   "Census class, shared verbatim; S605 parameters per this tool's "
                   "header (segment bounds proven by package region SHA-256s)."),
        "confidence_notes": [
            "Confirmed = root, vector entry, or direct call target of traversed code: "
            "near-certain function starts; extents cover all traversed paths.",
            "Heuristic = found only by the residual prologue scan (never directly called "
            "from traversed code): mostly genuine callback/vtable functions; a residual "
            "false-positive rate from data decoding as push{lr} remains (on S865 it is "
            "bounded by the Ghidra sample cross-check; no S605 cross-check has run yet).",
            "Extent size spans entry..last visited instruction and includes interleaved "
            "literal-pool bytes (flagged has_literal_pool); functions whose jump tables "
            "(tbb/tbh) hide paths may be under-extended.",
            "Functions reachable only through computed jumps with no prologue and no "
            "direct call are missed: the count is a defensible lower bound for real "
            "functions plus a bounded heuristic margin.",
        ],
    }
    s.update(extra)
    return s


def main() -> int:
    layout = segment_layout()
    if not layout["all_region_sha256_match"] or not layout["header_sha256_valid"]:
        print("FATAL: S605 package layout verification failed")
        return 1
    raw605 = RAW_605.read_bytes()
    app605 = raw605[APP_RAW_605:APP_RAW_605 + APP_LEN_605]
    raw865 = RAW_865.read_bytes()
    app865 = raw865[APP_RAW_865:APP_RAW_865 + APP_LEN_865]

    vt_hits = find_vector_table(app605)
    if len(vt_hits) != 1:
        print(f"FATAL: vector-table signature scan found {len(vt_hits)} candidates")
        return 1
    vt_605 = vt_hits[0]
    print(f"layout ok; S605 vector table at {vt_605:#010x}")

    # --- S865 re-run: validate the shared engine + phase replication --
    cz865, funcs865, stats865 = run_census(app865, APP_LEN_865, census_mod.KNOWN,
                                           census_mod.WINDOWS, VT_865)
    shipped = json.loads((DECOMP / "census-s865.json").read_text())["functions"]
    mine = {f["address"]: f for f in funcs865}
    theirs = {f["address"]: f for f in shipped}
    mismatch = [a for a in set(mine) | set(theirs)
                if a not in mine or a not in theirs
                or mine[a]["size"] != theirs[a]["size"]
                or mine[a]["confidence"] != theirs[a]["confidence"]
                or mine[a]["leaf"] != theirs[a]["leaf"]]
    if mismatch:
        print(f"FATAL: S865 re-run diverges from census-s865.json at {len(mismatch)} "
              f"functions (first: {hex(mismatch[0])}); refusing to ship S605 numbers")
        return 1
    print(f"engine validation ok: S865 re-run reproduces census-s865.json "
          f"({len(funcs865)} functions)")

    # --- S605 census ---------------------------------------------------
    cz605, funcs605, stats605 = run_census(app605, APP_LEN_605, KNOWN_605,
                                           WINDOWS_605, vt_605)
    print(f"S605 census: {len(funcs605)} functions")

    # --- overlap -------------------------------------------------------
    def hash_sets(cz, app, funcs):
        exact, norm = defaultdict(list), defaultdict(list)
        for f in funcs:
            eh = extent_hash(app, APP_BASE, f)
            if eh:
                exact[eh].append(f["address"])
            nh = normalised_hash(cz, app, APP_BASE, f)
            if nh:
                norm[nh].append(f["address"])
        return exact, norm

    ex865, no865 = hash_sets(cz865, app865, funcs865)
    ex605, no605 = hash_sets(cz605, app605, funcs605)

    def compute_overlap(exact_map, norm_map, funcs_from, cz_from, app_from):
        res = {}
        for label, hmap, hfun in (("exact_extent_bytes", exact_map, None),
                                  ("normalised_instruction_stream", norm_map, None)):
            per_conf = Counter()
            tot_conf = Counter()
            matched_from, matched_to = 0, set()
            pair = {}
            for f in funcs_from:
                tot_conf[f["confidence"]] += 1
                hh = extent_hash(app_from, APP_BASE, f) if label == "exact_extent_bytes" \
                    else normalised_hash(cz_from, app_from, APP_BASE, f)
                if hh and hh in hmap:
                    matched_from += 1
                    per_conf[f["confidence"]] += 1
                    matched_to.update(hmap[hh])
                    pair[f["address"]] = hmap[hh]
            res[label] = {
                "s605_functions_matched": matched_from,
                "s605_functions_total": len(funcs_from),
                "fraction": round(matched_from / len(funcs_from), 4),
                "by_confidence": {c: [per_conf[c], tot_conf[c]] for c in tot_conf},
                "distinct_s865_functions_matched": len(matched_to),
                "s865_functions_total": len(funcs865),
            }
            res[label + "_pairs"] = pair
        return res

    ov = compute_overlap(ex865, no865, funcs605, cz605, app605)
    pairs_exact = ov.pop("exact_extent_bytes_pairs")
    pairs_norm = ov.pop("normalised_instruction_stream_pairs")

    # name inheritance (normalised match preferred, exact as fallback)
    names865 = json.loads((DECOMP / "names.json").read_text())
    inherited = {}
    for f in funcs605:
        cands = pairs_norm.get(f["address"]) or pairs_exact.get(f["address"]) or []
        for a865 in cands:
            nm = census_mod.KNOWN.get(a865)
            if nm is None:
                ent = names865.get(f"0x{a865:08x}")
                if ent and ent.get("confidence") in ("known", "evidence") \
                        and f"{a865:08x}" not in ent.get("name", ""):
                    nm = ent["name"]
            if nm:
                inherited[f["address"]] = nm
                break
    for f in funcs605:
        if f["name"] is None and f["address"] in inherited:
            f["name"] = inherited[f["address"]]
    ov["names_inherited_from_s865_content_match"] = len(inherited)
    known_counterparts = {}
    by_norm = defaultdict(list)
    for a605, lst in pairs_norm.items():
        for a865 in lst:
            by_norm[a865].append(a605)
    for a865, nm in census_mod.KNOWN.items():
        if a865 in by_norm:
            known_counterparts[nm] = [hex(x) for x in sorted(by_norm[a865])]
    ov["counterparts_of_s865_known"] = known_counterparts

    # --- cross-checks --------------------------------------------------
    reg = registry_check(cz605, cz865)
    reg["neighbourhood"] = registry_neighbourhood({
        "s865": (funcs865, int(reg["s865"]["owner_of_both"][0], 16)),
        "s605": (funcs605, int(reg["s605"]["owner_of_both"][0], 16))})
    tgt = target_605_check(app605, funcs605)

    extra = {
        "segment_layout": layout,
        "vector_table": {"flash": vt_605, "signature": "[0x04030000, 0x081ca001]",
                         "candidates_found": 1},
        "registry_scanner": reg,
        "target_605": tgt,
        "overlap_with_s865": ov,
    }
    summary = summary_for(funcs605, stats605, APP_LEN_605, RAW_605.name, extra)
    OUT_CENSUS.write_text(json.dumps({"summary": summary, "functions": funcs605}, indent=1))

    ledger = {
        "functions": {
            f"0x{f['address']:08x}": {
                "address": f["address"],
                "caller_count": f["caller_count"],
                "calls": f["calls"],
                "confidence": f["confidence"],
                "evidence": f["evidence"],
                "leaf": f["leaf"],
                "name": f["name"],
                "size": f["size"],
                "tier": "identified/bounded",
            } for f in funcs605
        },
        "generated_by": "tools/census_s605.py",
        "image": RAW_605.name,
        "segment_base": APP_BASE,
        "updated": datetime.now(timezone.utc).isoformat(),
        "version": 1,
        "census": "census-s605.json",
    }
    OUT_LEDGER.write_text(json.dumps(ledger, indent=1))
    print(json.dumps({k: summary[k] for k in
                      ("function_count_total", "function_count_confirmed",
                       "function_count_probable", "function_count_heuristic_only",
                       "leaf_count", "code_coverage_of_segment")}, indent=1))
    print(f"wrote {OUT_CENSUS} and {OUT_LEDGER}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
