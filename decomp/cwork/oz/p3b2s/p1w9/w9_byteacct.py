#!/usr/bin/env python3
"""PR-P1-W9 Step 6: generalised post-build byte-account.
Fix population = every record whose source PC Phase 1 landed on
main (commits c907ca27f..b7005c4bc incl. the Phase 4 addendum
quartets and the OI quartet) + PH's 0x0828f5bc (193fe2378). For
each member placed in v10: fresh-compile the tree source at the
packaged geometry (in-span compile at entry / relocated compile
at cave, bytecheck route) and byte-compare against the v10
segment slice. Plus blob re-gates (W8 leg-2 standard) for
0x0828bc80 and 0x08294ecc on the v10 segment."""
import hashlib, json, os, re, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
P3 = HERE.parent
DECOMP = P3.parent.parent.parent
OUT = HERE
sys.path.insert(0, str(P3))
sys.path.insert(0, str(P3 / "p1w7"))
from regate_w7 import run, recipe_env  # noqa: E402
from regate_build_rust import baseline  # noqa: E402
import compile_blob  # noqa: E402

BASE = 0x81CA000
led = json.load(open(DECOMP / "ledger.json"))
seg = (P3 / "segment-w9.bin").read_bytes()
placed = json.loads((P3 / "placed-w9.json").read_text())
INSPAN = {r["addr"] for r in placed["in_span"]}
CAVES = {r["addr"]: r for r in placed["relocated"]}
by_src = {}
for k, row in led.items():
    src = (row.get("c_conversion") or {}).get("source") or ""
    by_src[src] = k

FIX_FILES = [
    "src/rust/bt_a2dp_remove_a2dp_node__0828d7dc.rs",
    "src/rust/checked_end_pointer__082827a8.rs",
    "src/rust/copy_halfwords_to_indexed_slot__082dec90.rs",
    "src/rust/fn_081d014c.rs", "src/rust/fn_0821283c.rs",
    "src/rust/fn_0825644c.rs", "src/rust/fn_0825d514.rs",
    "src/rust/fn_0825e02c.rs", "src/rust/fn_0828f5a4.rs",
    "src/rust/fn_0828f5bc.rs", "src/rust/fn_08294340.rs",
    "src/rust/fn_082b3e56.rs", "src/rust/fn_082d901c.rs",
    "src/rust/fn_082deafc.rs", "src/rust/fn_08309870.rs",
    "src/rust/fn_0833b188.rs",
    "src/rust/hfp_channel_clear__0828be94.rs",
    "src/rust/index_code_table_write.rs",
    "src/rust/range_check_or_report__081df6e0.rs",
    "src/rust/register_four_handlers__0823ca1c.rs",
    "src/rust/write_record_tail_fields__082d49f8.rs",
]
fix_addrs = sorted({by_src[f] for f in FIX_FILES if f in by_src})
print("fix population records:", len(fix_addrs), flush=True)

RS = compile_blob.load_rs()


def form_of(addr):
    env, _b = recipe_env(addr)
    return ("o3" if env.get("NY_RS_OPT") == "3"
            else "json-ny" if "RUSTC_BOOTSTRAP" in env else "standing")


def inspan_compile(addr):
    for k in ("NY_RS_OPT", "NY_RS_TARGET_DIR", "RUSTC_BOOTSTRAP",
              "NY_RS_EXTRA"):
        os.environ.pop(k, None)
    os.environ.update(compile_blob.form_env(form_of(addr)))
    e = led[addr]
    src_rel = e["c_conversion"]["source"]
    src = DECOMP / src_rel
    symbol = Path(src_rel).stem
    span = int(e["size"])
    m = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)",
                  e["c_conversion"]["proof"])
    build = m.group(1) if m else "gcc13@-Os"
    cname, opt = build.split("@")
    ft = RS.ft
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(DECOMP / "cwork/tools/ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    RS.RS_ENTRY_SYMBOL = symbol
    return RS.rs_compile_candidate(cfg, src, opt, symbol,
                                   int(addr, 16), span, f"w9ba_{addr[2:]}")


rows = {}
for addr in fix_addrs:
    if addr in INSPAN:
        blob = inspan_compile(addr)
        off = int(addr, 16) - BASE
        eq = seg[off:off + len(blob)] == blob
        rows[addr] = {"geometry": "in-span", "blob_len": len(blob),
                      "seg_equal": eq}
    elif addr in CAVES:
        cave = int(CAVES[addr]["cave"], 16)
        blob = compile_blob.compile_blob(RS, led, addr, cave,
                                         form_of(addr), f"w9ba_{addr[2:]}")
        off = cave - BASE
        eq = seg[off:off + len(blob)] == blob
        rows[addr] = {"geometry": "relocated", "cave": CAVES[addr]["cave"],
                      "blob_len": len(blob), "seg_equal": eq}
    else:
        rows[addr] = {"geometry": "not-placed-in-v10"}
    print(addr, rows[addr], flush=True)

# blob re-gates for the 2 remaining W8 leg-2 records on v10 bytes
pin = hashlib.md5(Path(
    "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/"
    "target-v2/release/ae2run").read_bytes()).hexdigest()
assert pin == "e906c9c621c55534af184225483eb8ea", pin
PY = "/home/hatch/workspace/airreps/decomp-tools/venv/bin/python"
report = json.loads((P3 / "report-w9.json").read_text())
spans = {}
for e in report["change_set"]:
    if e["class"] == "source-rust":
        k = "0x%08x" % int(e["addr"], 16)
        spans[k] = max(spans.get(k, 0), e["span"])
regate = {}
for a_hex in ("0x0828bc80", "0x08294ecc"):
    span = spans[a_hex]
    blob = seg[int(a_hex, 16) - BASE: int(a_hex, 16) - BASE + span]
    (OUT / "blobs").mkdir(exist_ok=True)
    bf = OUT / "blobs" / f"v10-{a_hex[2:]}.bin"
    bf.write_bytes(blob)
    INLINE = {"0x08294ecc": ({"comparable": 104, "failures": 0,
                              "blocks_covered": 4, "blocks_total": 4,
                              "tier": "C-semantic"}, "gcc13@-Os")}
    if a_hex in INLINE:
        base, cfg = INLINE[a_hex]
    else:
        base, cfg = baseline(a_hex)
    env, build = recipe_env(a_hex)
    src = led[a_hex]["c_conversion"]["source"]
    sym = Path(src).stem
    acc = {"addr": a_hex, "span_packaged": span,
           "blob_sha256": hashlib.sha256(blob).hexdigest(),
           "baseline": base, "config": cfg}
    run([PY, "cwork/oz/p3b2s/blob_gate_driver.py", a_hex,
         str(led[a_hex]["size"]), src, cfg, sym, a_hex, str(bf)],
        env, OUT / f"w9gate-v10-{a_hex[2:]}.log")
    try:
        acc["gate"] = json.loads((OUT / f"w9gate-v10-{a_hex[2:]}.log")
                                 .read_text().strip().splitlines()[-1])
    except Exception as ex:
        acc["gate_error"] = str(ex)
    if acc.get("gate"):
        g = acc["gate"]
        acc["gate_exact_hold"] = bool(
            g["comparable"] >= base["comparable"] and g["failures"] == 0
            and g["blocks_covered"] == g["blocks_total"]
            and g["blocks_total"] >= base["blocks_total"]
            and g["verdict"] == base["tier"])
    run([PY, "cwork/oz/p3b2s/blob_fn_diff.py", a_hex, a_hex, str(bf),
         "--corpora", "a,b,c",
         "--out", str(OUT / f"w9fndiff-v10-{a_hex[2:]}.json")],
        env, OUT / f"w9fndiff-v10-{a_hex[2:]}.log")
    try:
        rep = json.load(open(OUT / f"w9fndiff-v10-{a_hex[2:]}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        acc["fndiff"] = {"verdict": rep["verdict"],
                         "comparable_total": rep["comparable_total"],
                         "joint_fail_ab": jf}
    except Exception as ex:
        acc["fndiff_error"] = str(ex)
    acc["verdict"] = "PASS" if (
        acc.get("gate_exact_hold")
        and acc.get("fndiff", {}).get("verdict") == "IDENTICAL"
        and acc.get("fndiff", {}).get("joint_fail_ab") == 0) else "FAIL"
    regate[a_hex] = acc
    print(a_hex, acc["verdict"], flush=True)

out = {"fix_population": rows, "leg2_regate": regate}
(OUT / "w9-byteacct.json").write_text(json.dumps(out, indent=1))
placed_rows = {a: r for a, r in rows.items() if "seg_equal" in r}
print("byte-compare: placed fix-pop", len(placed_rows),
      "equal", sum(1 for r in placed_rows.values() if r["seg_equal"]),
      "MISMATCH", [a for a, r in placed_rows.items() if not r["seg_equal"]])
print("DONE", flush=True)
