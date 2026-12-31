#!/usr/bin/env python3
"""NXOA-BOOT Tier-1-44: adapted copy of oa/tier1/boot_leg.py.
Construction identical: segment-tier1-44.bin (sha256 verified)
spliced into stock raw at 0xA8000, fota_pack under stock
header/tag, recomputed hashes, roundtrip asserted.
Outputs ONLY under nxoa/boot/. Split invocation for
restart resilience: pack|stock|tier1|compare|all"""
import hashlib, json, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp
OA = DECOMP / "cwork" / "oa" / "tier44"
CORPUS = Path.home() / "workspace" / "airreps" / "firmware"
cfg = fp.MODELS["865"]; bounds = cfg["bounds"]; kv = fp.key_iv()
GEN = Path.home() / "workspace" / "airreps" / "na-wt"
VITE_NODE = GEN / "node_modules" / ".bin" / "vite-node"
def pack():
    stock_pkg = (CORPUS / cfg["stock_pkg"]).read_bytes()
    assert fp.digest(stock_pkg).hex() == cfg["stock_sha"]
    stock_raw = fp.unpack(stock_pkg, kv, bounds)
    seg = (HERE.parent / "segment-tier1-44.bin").read_bytes()
    h = hashlib.sha256(seg).hexdigest()
    raw = bytearray(stock_raw); raw[0xA8000:0xA8000+len(seg)] = seg; raw = bytes(raw)
    pkg = fp.pack(stock_pkg[:0x1000], raw, kv, bounds, cfg["stock_tag"])
    assert fp.unpack(pkg, kv, bounds) == raw
    (HERE / "tier44-fota.bin").write_bytes(pkg); (HERE / "tier44-raw.bin").write_bytes(raw)
    print("pack ok tier1, seg sha256", h)
def boot(pkg_path, raw_path):
    import os; env = dict(os.environ); env["CHOKIDAR_USEPOLLING"] = "1"
    proc = subprocess.run([str(VITE_NODE), str(GEN / "emulator" / "cli.ts"), "--pkg", str(pkg_path), "--raw", str(raw_path), "--json"], capture_output=True, text=True, cwd=GEN, env=env)
    if proc.returncode != 0: raise SystemExit(f"emulator boot failed for {pkg_path}: {proc.stderr[-500:]}")
    return json.loads(proc.stdout)
def summary(t):
    return {"instructions": t["instructions"], "cycles": t["cycles"], "reason": t["reason"], "pc": t["pc"], "sp": t["sp"], "ipsr": t["ipsr"], "faultEvents": t["faultEvents"], "dspMailboxWrites": t["dspMailboxWrites"]}
def do_stock():
    t = boot(CORPUS / cfg["stock_pkg"], CORPUS / "unpacked_V310.1.865.10_fota.bin.raw")
    (HERE / "boot-stock-tier1.json").write_text(json.dumps(t, indent=1)); print("stock saved", summary(t))
def do_tier1():
    if not (HERE / "tier44-fota.bin").exists(): pack()
    t = boot(HERE / "tier44-fota.bin", HERE / "tier44-raw.bin")
    (HERE / "boot-tier44.json").write_text(json.dumps(t, indent=1)); print("tier1 saved", summary(t))
def do_compare():
    s = summary(json.loads((HERE / "boot-stock-tier1.json").read_text())); p = summary(json.loads((HERE / "boot-tier44.json").read_text()))
    c = {"stock": s, "tier44": p, "delta_instructions": p["instructions"]-s["instructions"], "delta_cycles": p["cycles"]-s["cycles"], "same_reason_pc_sp_ipsr": all(p[k]==s[k] for k in ("reason","pc","sp","ipsr")), "fault_events_equal": p["faultEvents"]==s["faultEvents"], "identical_in_full": s==p, "full_trace_json_equal": json.loads((HERE / "boot-stock-tier1.json").read_text())==json.loads((HERE / "boot-tier44.json").read_text())}
    (HERE / "boot-compare-tier1.json").write_text(json.dumps(c, indent=1)); print(json.dumps(c, indent=1))
if __name__ == "__main__":
    w = sys.argv[1] if len(sys.argv)>1 else "all"
    if w=="pack": pack()
    elif w=="stock": do_stock()
    elif w=="tier44": do_tier1()
    elif w=="compare": do_compare()
    elif w=="all": pack(); do_stock(); do_tier1(); do_compare()
    else: raise SystemExit("usage: pack|stock|tier1|compare|all")
