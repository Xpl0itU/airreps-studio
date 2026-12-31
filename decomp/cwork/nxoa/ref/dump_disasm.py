#!/usr/bin/env python3
"""NXOA-REF exploratory dump: capstone disasm of stock spans + cave ports."""
import json, sys
from pathlib import Path
sys.path.insert(0, "decomp/tools")
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_LITTLE_ENDIAN
BASE = 0x081CA000
ROOT = Path("decomp/cwork/oa")
stock = open("/home/hatch/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw","rb").read()[688128:688128+1691648]
cand1 = (ROOT/"tier1/segment-tier1.bin").read_bytes()
cand2 = (ROOT/"tier2-probe/segment-probe.bin").read_bytes()
man = {x["entry"]: x for x in json.loads((ROOT/"tier1/tier1-manifest.json").read_text())}
verd = [x for x in json.loads((ROOT/"tier1/verdicts.json").read_text()) if x.get("rescued")]
recs = []
for v in verd:
    e = int(v["entry"],16); m = man[v["entry"]]
    recs.append(dict(entry=v["entry"], cave=v["cave"], span=m["census_span"], need=m["need"], cand=cand1))
recs.append(dict(entry="0x082a13e4", cave="0x8367000", span=90, need=132, cand=cand2))
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_LITTLE_ENDIAN); md.detail=False
out=[]
for r in recs:
    e=int(r["entry"],16); c=int(r["cave"],16)
    sb = stock[e-BASE:e-BASE+r["span"]]
    cb = r["cand"][c-BASE:c-BASE+r["need"]]
    def dis(b,addr):
        return [f"{i.address:#x}: {i.mnemonic} {i.op_str}" for i in md.disasm(b,addr)]
    out.append(dict(entry=r["entry"], cave=r["cave"], stock=dis(sb,e), port=dis(cb,c)))
Path("decomp/cwork/nxoa/ref/disasm-dump.json").write_text(json.dumps(out,indent=1))
for r in out:
    print("==",r["entry"],"->",r["cave"])
    print(" STOCK tail:", " | ".join(r["stock"][-4:]))
    print(" PORT  tail:", " | ".join(r["port"][-4:]))
