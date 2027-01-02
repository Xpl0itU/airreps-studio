#!/usr/bin/env python3
"""OZ P3-B2S step 5 closing byte-check: for the NEW package's
full placed set, every record's packaged bytes must be
byte-identical to a blob that has passed a gate in that exact
form. Evidence classes:
 A. records placed in B2 and unchanged in the new segment
    (bytes at their position identical to B2's segment):
    their B2S step-1 verdict carries (byte-identical to the
    gate-form blob, or step-2 build-form PASS on the exact
    extracted bytes, or JV4 relocation-gate evidence for the
    45 no-OZ-account records whose B2R sample was identical).
 B. recovery records (step 3): gate-form blob recompiled at
    the fresh cave through the gate's own path and compared
    to the new segment (this script's compiles).
 C. step-2 in-span/relocated passers whose position bytes
    changed vs B2 (should not happen): flagged, not assumed.
Output: closing-check.json + summary line n/n.
Run with the decomp-tools venv python, after the rebuild."""
import csv, json, sys
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
OZ = DECOMP / "cwork/oz"
BASE = 0x81CA000
OLD = (OZ / "p3b2/segment-v8-ext.bin").read_bytes()
NEW = (HERE / "segment-w7.bin").read_bytes()
REP = json.loads((HERE / "report-w7.json").read_text())
snap = {r["address"]: r for r in csv.DictReader(
    open(DECOMP / "cwork/nb-benchmarks-snapshot6.csv"))}
BC = {m["addr"]: m for m in
      json.loads((HERE / "bytecheck.json").read_text())}
BCI = json.loads((HERE / "bytecheck-inspan.json").read_text())
ASG = {a["entry"]: a for a in
       json.loads((HERE / "recovery-assignment.json").read_text())}
REC = {}
for f in sorted(HERE.glob("rec190-*.json")):
    d = json.loads(f.read_text())
    REC[d["addr"]] = d["verdict"]
W7R = {}
for a, it in {x["entry"]: x for x in
              json.loads((HERE / "w7-assignment.json")
                         .read_text())}.items():
    if it.get("w7") == "audit-b-relocate":
        acc = json.loads((HERE / f"w7-{a[2:]}.json").read_text())
        if acc["verdict"] == "PASS":
            W7R[a] = it["cave"]
OUT4 = {"0x081cf064", "0x081e05d8", "0x08240a0c", "0x082eb4f2"}
REG = {}
for f in sorted(HERE.glob("regate-*.json")):
    d = json.loads(f.read_text())
    REG[d["addr"]] = d

RS = None
LED = None
CB = None


def init_worker():
    global RS, LED, CB
    sys.path.insert(0, str(HERE))
    import compile_blob
    CB = compile_blob
    RS = compile_blob.load_rs()
    LED = json.loads((DECOMP / "ledger.json").read_text())


def form_of(addr):
    s = snap[addr]
    if s["rs_recipe"] == "json":
        return "json-ny"
    if s["rs_recipe"] == "o3":
        return "o3"
    return "standing"


def do(task):
    addr, cave = task
    try:
        blob = CB.compile_blob(RS, LED, addr, int(cave, 16),
                               form_of(addr), f"b2scc_{addr[2:]}")
    except Exception as ex:
        return {"addr": addr, "error": str(ex)[:200]}
    off = int(cave, 16) - BASE
    return {"addr": addr, "gate_len": len(blob),
            "seg_equal": NEW[off:off + len(blob)] == blob}


def main():
    placed = []
    for x in REP["oa_rescue"]["placed"]:
        placed.append({"addr": x["addr"], "pos": x["cave"],
                       "len": sum(s for _, _, s in x["layout"]),
                       "route": "relocated"})
    for x in REP["rust_ports"]["placed"]:
        placed.append({"addr": x["addr"], "pos": x["addr"],
                       "len": None, "route": "in-span"})
    results = {}
    # class B compiles first
    assert not ({p["addr"] for p in placed} & OUT4), "OUT record placed"
    rec_tasks = [(p["addr"], p["pos"]) for p in placed
                 if (p["addr"] in ASG and REC.get(p["addr"]) == "PASS")
                 or p["addr"] in W7R]
    compiled = {}
    if rec_tasks:
        with Pool(4, initializer=init_worker) as pool:
            for r in pool.imap_unordered(do, rec_tasks):
                compiled[r["addr"]] = r
    n_ok = 0
    for p in placed:
        addr = p["addr"]
        off = int(p["pos"], 16) - BASE
        r = {"addr": addr, "route": p["route"], "pos": p["pos"]}
        if addr in W7R:
            c = compiled.get(addr) or {}
            r["class"] = "B w7-relocated gate-form"
            r["compile"] = c
            r["ok"] = bool(c.get("seg_equal")
                           and c.get("gate_len") == p["len"])
        elif addr in ASG and REC.get(addr) == "PASS":
            c = compiled.get(addr) or {}
            r["class"] = "B recovery gate-form"
            r["compile"] = c
            r["ok"] = bool(c.get("seg_equal")
                           and c.get("gate_len") == p["len"])
        elif addr in REG and REG[addr]["verdict"] == "PASS":
            blob = (HERE / "blobs" / f"{addr[2:]}.bin").read_bytes()
            r["class"] = "A step-2 build-form (gated blob)"
            r["ok"] = NEW[off:off + len(blob)] == blob and \
                OLD[off:off + len(blob)] == blob
        elif p["route"] == "relocated":
            m = BC.get(addr) or {}
            res = m.get("result") or {}
            same_bytes = OLD[off:off + p["len"]] == \
                NEW[off:off + p["len"]]
            if m.get("status") == "no_gate_account":
                r["class"] = "A JV4-evidence (no OZ account)"
                r["ok"] = same_bytes
            else:
                r["class"] = "A step-1 gate-form identical"
                r["ok"] = bool(same_bytes
                               and res.get("differ") is False)
        else:  # in-span, not step-2
            res = BCI.get(addr) or {}
            # in-span placed bytes: compare the record's
            # section span via old/new segment equality over
            # the gate blob length is not available here; use
            # report span: bytes equal over census-audited
            # section is checked by segment diff in the report
            # step — here: old==new over the first gate_len
            # bytes from bytecheck-inspan is impossible (no
            # len stored); use BCI gate_len via re-derivation:
            r["class"] = "A step-1 in-span gate-form identical"
            r["ok"] = bool(res.get("seg_equal"))
            # position bytes unchanged check over res length
            gl = res.get("gate_len")
            if gl:
                r["ok"] = r["ok"] and \
                    OLD[off:off + gl] == NEW[off:off + gl]
        results[addr] = r
        n_ok += 1 if r["ok"] else 0
    json.dump(results, open(HERE / "closing-check-w7.json", "w"),
              indent=1)
    bad = [a for a, r in results.items() if not r["ok"]]
    print("closing check:", n_ok, "/", len(results),
          "OK; failing:", bad)


if __name__ == "__main__":
    main()
