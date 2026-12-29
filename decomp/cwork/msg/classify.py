#!/usr/bin/env python3
"""MS-G classification: for the 77 MS-F newly-refused records, compile the
standing port (chain recipe), measure S, compute G' (first any-form census
victim), overshoot, and diagnose which truncate_proof leg fails."""
import json, re, subprocess, sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
TC = Path.home() / "workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin"
OBJ = DECOMP / "cwork/msg/obj"; OBJ.mkdir(parents=True, exist_ok=True)

msf = (DECOMP / "cwork/RESULTS-MSF.md").read_text()
sec5 = msf.split("## 5.")[1].split("## 6.")[0]
containers = []
for line in sec5.splitlines():
    m = re.match(r"\| (0x[0-9a-f]+) \| (0x[0-9a-f]+) \|", line)
    if m:
        containers.append((int(m.group(1), 16), int(m.group(2), 16)))
assert len(containers) == 77, len(containers)

ledger = json.loads((DECOMP / "ledger.json").read_text())
census = json.loads((DECOMP / "census-s865.json").read_text())["functions"]
census_addrs = sorted(f["address"] for f in census)
census_size = {f["address"]: f["size"] for f in census}
rust_cands = {int(k, 16) for k, row in ledger.items()
              if ((row.get("c_conversion") or {}).get("source") or "").endswith(".rs")}

def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, **kw).stdout

out = {}
for addr, first_victim_listed in containers:
    row = ledger.get(f"{addr:#010x}") or {}
    cc = row.get("c_conversion") or {}
    src = cc.get("source")
    rec = {"addr": hex(addr), "source": src, "census_size": census_size.get(addr),
           "listed_victim": hex(first_victim_listed),
           "placement_refusal": ((row.get("placement") or {}).get("status") == "refused")}
    if not src or not src.endswith(".rs"):
        rec["error"] = "no rust source"; out[hex(addr)] = rec; continue
    tag = f"{addr:08x}"
    obj = OBJ / f"{tag}.o"
    if not obj.exists():
        r = subprocess.run([str(Path.home() / ".cargo/bin/rustc"), "--edition", "2021",
                            "--crate-type", "lib", "--emit", "obj",
                            "--target", "thumbv7em-none-eabi", "-C", "opt-level=s",
                            "-C", "codegen-units=1", "-C", "panic=abort",
                            "-C", "overflow-checks=off", "-C", "debuginfo=0",
                            "-C", "target-cpu=cortex-m4", str(DECOMP / src), "-o", str(obj)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            rec["error"] = "compile: " + r.stderr[-300:]; out[hex(addr)] = rec; continue
        for s in run([str(TC / "arm-none-eabi-objdump"), "-h", str(obj)]).splitlines():
            p = s.split()
            if len(p) >= 2 and p[1].startswith(".ARM.ex"):
                subprocess.run([str(TC / "arm-none-eabi-objcopy"),
                                f"--remove-section={p[1]}", str(obj)])
    # entry symbol + section size
    entry = None; S = None
    for line in run([str(TC / "arm-none-eabi-objdump"), "-h", str(obj)]).splitlines():
        p = line.split()
        if len(p) >= 3 and p[1].startswith(".text."):
            entry = p[1][len(".text."):]; S = int(p[2], 16)
    rec["entry"] = entry; rec["S"] = S
    victims = [v for v in census_addrs if addr < v < addr + S and v not in rust_cands]
    rec["victims"] = [hex(v) for v in victims]
    if victims:
        G = victims[0] - addr
        rec["G"] = G; rec["overshoot"] = S - G
    out[hex(addr)] = rec
    print(hex(addr), "S", S, "G", rec.get("G"), "over", rec.get("overshoot"), flush=True)

(DECOMP / "cwork/msg/classification.json").write_text(json.dumps(out, indent=1))
print("done", len(out))
