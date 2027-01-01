#!/usr/bin/env python3
"""OZ P3-B2S step 1: exhaustive byte-check of the B2 placed set.

For every placed record with a gate account on file, recompile
the GATE-form blob through the gate's own path (oa_reloc
relocated compile via fw_opt_driver_rs, recipe env from the
gate account; B2R's check_blob2 method extended to the
population) and byte-compare against the packaged segment
(p3b2/segment-v8-ext.bin, byte-identical to packaged CM4 per
B2 §6) at the record's build position.

Sets:
- relocated (277, from p3b2r/diagnosis.json placed277):
  gate account = account/verify JSON whose cave == build cave.
- in-span (114, population route in-span): gate form per the
  JV4 placed-a recipe (jv4-placed-a.json), compiled at the
  stock entry; build layout from the B2 build's link-map.

Output: bytecheck.json with per-record verdicts.
Run with the decomp-tools venv python."""
import glob, json, os, re, sys
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
OZ = DECOMP / "cwork/oz"
BASE = 0x81CA000
SEG = (OZ / "p3b2/segment-v8-ext.bin").read_bytes()

# ---------- gate account index (addr, cave) ----------
def acct_info(d, f):
    gate = d.get("gate") or d.get("reloc_gate") or {}
    cave = d.get("cave") or gate.get("cave")
    cand = gate.get("cand_blob_bytes")
    if cand is None:
        return None
    return {"file": str(Path(f).relative_to(OZ)), "cave": cave,
            "cand": cand, "recipe_env": d.get("recipe_env") or {},
            "build_used": d.get("build_used")}

INDEX = {}
for pat in ("p1*/account-*.json", "p1*/verify-*.json",
            "p3inc*/account*.json", "p3b2/account-*.json"):
    for f in sorted(glob.glob(str(OZ / pat))):
        if "control" in f:
            continue
        try:
            d = json.loads(Path(f).read_text())
        except Exception:
            continue
        info = acct_info(d, f)
        if not info or not info["cave"]:
            continue
        INDEX.setdefault((d["addr"], int(info["cave"], 16)), []).append(info)

def pick_account(addr, cave):
    cands = INDEX.get((addr, int(cave, 16)), [])
    if not cands:
        return None
    # prefer the account whose cand matches a PASS verdict file
    # order: p3b2 (latest re-gates) > p3inc > p1* ; within, last
    def rank(it):
        p = it["file"]
        return (0 if p.startswith("p3b2/") else
                1 if p.startswith("p3inc") else 2, p)
    return sorted(cands, key=rank)[0]

def form_of(env):
    if env.get("NY_RS_TARGET_DIR"):
        return "json-ny"
    if env.get("NY_RS_OPT") == "3":
        return "o3"
    return "standing"

# ---------- link-map layouts ----------
def parse_linkmap():
    txt = (DECOMP / "build/segment/865-custom/link-map.txt").read_text()
    secs = []  # (name, addr, size)
    lines = txt.splitlines()
    for i, ln in enumerate(lines):
        m = re.match(r"^ (\.\S+)\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s", ln)
        if m and int(m.group(3), 16) > 0:
            secs.append((m.group(1), int(m.group(2), 16),
                         int(m.group(3), 16)))
            continue
        m = re.match(r"^ ?(\.\S+)\s*$", ln)
        if m and i + 1 < len(lines):
            m2 = re.match(r"^\s+(0x[0-9a-f]+)\s+(0x[0-9a-f]+)\s*$",
                          lines[i + 1])
            if m2 and int(m2.group(2), 16) > 0:
                secs.append((m.group(1), int(m2.group(1), 16),
                             int(m2.group(2), 16)))
    return secs

SECS = parse_linkmap()

def layout_for(symbol, link):
    hits = [(n, a, s) for (n, a, s) in SECS
            if symbol in n and a >= link and a < link + 8192]
    hits.sort(key=lambda x: x[1])
    return hits

# ---------- worker ----------
RS = None
LED = None

def init_worker():
    global RS, LED
    sys.path.insert(0, str(HERE))
    import compile_blob
    RS = compile_blob.load_rs()
    LED = json.loads((DECOMP / "ledger.json").read_text())
    globals()["CB"] = compile_blob

def do(task):
    addr, link, form, layout_len, tag = task
    try:
        blob = CB.compile_blob(RS, LED, addr, link, form,
                               f"b2sbc_{tag}")
    except Exception as ex:
        return {"addr": addr, "error": str(ex)[:300]}
    off = link - BASE
    seg_slice = SEG[off:off + len(blob)]
    return {"addr": addr, "gate_len": len(blob),
            "seg_equal_gate_len": seg_slice == blob,
            "layout_len": layout_len,
            "size_equal": len(blob) == layout_len,
            "differ": (seg_slice != blob) or
                      (layout_len is not None and len(blob) != layout_len)}

def main():
    diag = json.loads((OZ / "p3b2r/diagnosis.json").read_text())
    pop = json.loads((OZ / "p3b1/population.json").read_text())
    jv4a = json.loads((HERE / "jv4-placed-a.json").read_text())
    jv4_recipe = {r["addr"]: r["rs_recipe"] for r in jv4a["in_span"]}
    led = json.loads((DECOMP / "ledger.json").read_text())

    tasks, meta = [], {}
    # relocated
    for x in diag["placed277"]:
        addr, cave = x["addr"], x["cave"]
        acc = pick_account(addr, cave)
        m = {"addr": addr, "route": "relocated", "link": cave,
             "layout_len": x["layout_sum"], "account": acc}
        meta[addr + cave] = m
        if acc is None:
            m["status"] = "no_gate_account"
            continue
        form = form_of(acc["recipe_env"])
        m["form"] = form
        m["account_cand"] = acc["cand"]
        tasks.append((addr, int(cave, 16), form, x["layout_sum"],
                      addr[2:] + "r"))
    # in-span
    for r in pop["records"]:
        if r["route"] != "in-span":
            continue
        addr = r["address"]
        sym = Path(led[addr]["c_conversion"]["source"]).stem
        lay = layout_for(sym, int(addr, 16))
        lay_len = (lay[-1][1] + lay[-1][2] - int(addr, 16)) if lay else None
        recipe = jv4_recipe.get(addr) or \
            (r["recipe"]["rs"] if isinstance(r.get("recipe"), dict)
             else "standing")
        form = {"json": "json-ny", "o3": "o3"}.get(recipe, "standing")
        lz = OZ / ".." / ".." / "cwork"  # placeholder, resolved below
        m = {"addr": addr, "route": "in-span", "link": addr,
             "layout_len": lay_len, "form": form,
             "account": {"file": "jv4 recipes/lz accounts (branch jv4)",
                         "cand": None, "recipe_env": {}}}
        meta[addr + addr] = m
        tasks.append((addr, int(addr, 16), form, lay_len,
                      addr[2:] + "i"))
    print("tasks", len(tasks), "meta", len(meta), flush=True)
    with Pool(6, initializer=init_worker) as pool:
        for res in pool.imap_unordered(do, tasks):
            key = None
            for k, m in meta.items():
                if m["addr"] == res["addr"] and "result" not in m:
                    # disambiguate by route order: tasks appended
                    # relocated first, in-span second; addr unique
                    # across sets in practice
                    key = k
                    break
            meta[key]["result"] = res
            print(res["addr"], res.get("differ"),
                  res.get("gate_len"), res.get("layout_len"),
                  res.get("error", ""), flush=True)
    out = list(meta.values())
    json.dump(out, open(HERE / "bytecheck.json", "w"), indent=1)
    diff = [m for m in out if m.get("result", {}).get("differ")]
    print("TOTAL", len(out), "DIFFER", len(diff))

if __name__ == "__main__":
    main()
