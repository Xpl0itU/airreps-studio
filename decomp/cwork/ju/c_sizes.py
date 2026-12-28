#!/usr/bin/env python3
"""Task JU: for each of the 49 JC2-refused records, recover the
pre-port C source (named in the port's header; removed from the
tree at port integration) from git, compile it with the segment
build's own C compile line, and measure total .text bytes."""
import json, re, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import pipeline as P

DECOMP = Path(__file__).resolve().parents[2]
ROOT = DECOMP.parent
OUT = Path(__file__).resolve().parent
work = OUT / "c-obj"; (work / "obj").mkdir(parents=True, exist_ok=True)

ref = json.load(open(OUT / "refused49.json"))
led = json.loads(P.LEDGER.read_text())
objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
out = []
for e in ref:
    addr = e["addr"]
    rs = DECOMP / led[addr]["c_conversion"]["source"]
    text = rs.read_text(errors="ignore")
    m = re.search(r"(src/[\w./-]+\.c)", text)
    rec = {"addr": addr, "rs_source": str(rs.relative_to(DECOMP))}
    if not m:
        rec["error"] = "no C path in port header"; out.append(rec); continue
    cpath = "decomp/" + m.group(1)
    rec["c_path"] = cpath
    # last commit that touched the file; take the version at the
    # deletion commit's parent, else at that commit
    log = subprocess.run(["git", "log", "--all", "--oneline", "--", cpath],
                         capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
    src_text = None
    for ln in log:
        sha = ln.split()[0]
        r = subprocess.run(["git", "show", f"{sha}:{cpath}"],
                           capture_output=True, text=True, cwd=ROOT)
        if r.returncode == 0:
            src_text = r.stdout; rec["c_from_commit"] = sha; break
    if src_text is None:
        rec["error"] = "C source not found in git"; out.append(rec); continue
    tmp = work / (addr[2:] + ".c"); tmp.write_text(src_text)
    obj = work / "obj" / (addr[2:] + ".o")
    r = subprocess.run([P.CC, *P.CPU_FLAGS, "-I", str(work), "-c",
                        str(tmp), "-o", str(obj)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        rec["error"] = "C compile failed: " + (r.stderr.strip().splitlines() or [""])[-1][:120]
        out.append(rec); continue
    total = 0; secs = {}
    for line in subprocess.run([objdump, "-h", str(obj)],
                               capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1].startswith(".text"):
            secs[p[1]] = int(p[2], 16); total += int(p[2], 16)
    rec["c_text_total"] = total; rec["c_sections"] = secs
    out.append(rec)
    print(addr, "c_text", total, "span", e["span"], flush=True)
json.dump(out, open(OUT / "c_sizes.json", "w"), indent=1)
print("done", len(out))
