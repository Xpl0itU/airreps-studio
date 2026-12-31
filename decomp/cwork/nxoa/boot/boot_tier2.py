#!/usr/bin/env python3
"""NXOA-BOOT Tier-2: adapted copy of oa/tier2-probe/boot_leg.py
+ boot_one.py. Construction identical: EXT=132, extended
bounds, raw rebuilt by inserting segment-probe.bin at CM4 raw
slot, TLV 0x0012 rewritten (CM4 len +=EXT; NVDM/ROFS src +=EXT),
roundtrip asserted. Outputs ONLY under nxoa/boot/.
Split: pack|stock|probe|compare|all"""
import json, struct, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp
OA = DECOMP / "cwork" / "oa" / "tier2-probe"
EXT = 132
CORPUS = Path.home() / "workspace" / "airreps" / "firmware"
cfg = fp.MODELS["865"]; bounds = cfg["bounds"]
ext_bounds = (bounds[0], bounds[1], bounds[2]+EXT, bounds[3]+EXT, bounds[4]+EXT)
kv = fp.key_iv()
GEN = Path.home() / "workspace" / "airreps" / "fork-rewrite"
VITE_NODE = GEN / "node_modules" / ".bin" / "vite-node"
def pack():
    stock_pkg = (CORPUS / cfg["stock_pkg"]).read_bytes()
    assert fp.digest(stock_pkg).hex() == cfg["stock_sha"]
    stock_raw = fp.unpack(stock_pkg, kv, bounds)
    seg = (OA / "segment-probe.bin").read_bytes()
    assert len(seg) == 0x19D000 + EXT, hex(len(seg))
    raw = stock_raw[:bounds[1]] + seg + stock_raw[bounds[2]:]
    assert len(raw) == len(stock_raw) + EXT
    hdr = bytearray(stock_pkg[:0x1000])
    tlv_type, tlv_len, count = struct.unpack_from("<HHI", hdr, 0x12E)
    assert (tlv_type, tlv_len, count) == (0x0012, 0x34, 4), (hex(tlv_type), hex(tlv_len), count)
    entries = [list(struct.unpack_from("<III", hdr, 0x136 + 12*i)) for i in range(4)]
    before = [list(e) for e in entries]
    assert entries[1][1] == 0x19D000 and entries[1][2] == 0x1CA000
    entries[1][1] += EXT; entries[2][0] += EXT; entries[3][0] += EXT
    for i, e in enumerate(entries): struct.pack_into("<III", hdr, 0x136 + 12*i, *e)
    pkg = fp.pack(bytes(hdr), raw, kv, ext_bounds, cfg["stock_tag"])
    assert fp.unpack(pkg, kv, ext_bounds) == raw
    (HERE / "probe-fota.bin").write_bytes(pkg); (HERE / "probe-raw.bin").write_bytes(raw)
    (HERE / "pack-leg-tier2.json").write_text(json.dumps({"ext": EXT, "ext_bounds": [hex(b) for b in ext_bounds], "stock_bounds": [hex(b) for b in bounds], "raw_len_stock": len(stock_raw), "raw_len_probe": len(raw), "mover_table_before": before, "mover_table_after": entries, "roundtrip_unpack_equals_raw": True}, indent=1))
    print("pack ok tier2: raw", len(stock_raw), "->", len(raw), "pkg", len(pkg))
def boot(pkg_path, raw_path):
    import os; env = dict(os.environ); env["CHOKIDAR_USEPOLLING"] = "1"
    proc = subprocess.run([str(VITE_NODE), str(GEN / "emulator" / "cli.ts"), "--pkg", str(pkg_path), "--raw", str(raw_path), "--json"], capture_output=True, text=True, cwd=GEN, env=env)
    if proc.returncode != 0: raise SystemExit(f"emulator boot failed for {pkg_path}: {proc.stderr[-500:]}")
    return json.loads(proc.stdout)
def summary(t):
    return {"instructions": t["instructions"], "cycles": t["cycles"], "reason": t["reason"], "pc": t["pc"], "sp": t["sp"], "ipsr": t["ipsr"], "faultEvents": t["faultEvents"], "dspMailboxWrites": t["dspMailboxWrites"]}
def do_stock():
    t = boot(CORPUS / cfg["stock_pkg"], CORPUS / "unpacked_V310.1.865.10_fota.bin.raw")
    (HERE / "boot-stock-tier2.json").write_text(json.dumps(t, indent=1)); print("stock saved", summary(t))
def do_probe():
    if not (HERE / "probe-fota.bin").exists(): pack()
    t = boot(HERE / "probe-fota.bin", HERE / "probe-raw.bin")
    (HERE / "boot-probe.json").write_text(json.dumps(t, indent=1)); print("probe saved", summary(t))
def do_compare():
    s = summary(json.loads((HERE / "boot-stock-tier2.json").read_text())); p = summary(json.loads((HERE / "boot-probe.json").read_text()))
    c = {"stock": s, "probe": p, "delta_instructions": p["instructions"]-s["instructions"], "delta_cycles": p["cycles"]-s["cycles"], "same_reason_pc_sp_ipsr": all(p[k]==s[k] for k in ("reason","pc","sp","ipsr")), "fault_events_equal": p["faultEvents"]==s["faultEvents"], "identical_in_full": s==p}
    (HERE / "boot-compare-tier2.json").write_text(json.dumps(c, indent=1)); print(json.dumps(c, indent=1))
if __name__ == "__main__":
    w = sys.argv[1] if len(sys.argv)>1 else "all"
    if w=="pack": pack()
    elif w=="stock": do_stock()
    elif w=="probe": do_probe()
    elif w=="compare": do_compare()
    elif w=="all": pack(); do_stock(); do_probe(); do_compare()
    else: raise SystemExit("usage: pack|stock|probe|compare|all")
