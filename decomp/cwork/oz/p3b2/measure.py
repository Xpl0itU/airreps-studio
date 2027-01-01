#!/usr/bin/env python3
"""OZ P3-B2: measure compiled layout (fit) sizes for the 48 leftover
records (12 no-cave + 36 in-segment joint refusals) via
build_segment.oa_rescue_entries at provisional caves with generous
cave_len. Output: fit.json {addr: {cave_span, layout} or refusal}."""
import importlib.util, json, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))

A3A = ["0x0823ca1c", "0x0825d514", "0x0823cce8", "0x081d014c",
       "0x082aeb40", "0x08294340", "0x082827a8", "0x082d901c",
       "0x082deafc", "0x082dec90", "0x08309870", "0x0833b188"]
OVERLAP19 = ["0x081ca9e8", "0x081ca9fc", "0x081cd35c", "0x081cd370",
             "0x081cd7ec", "0x081ce3d0", "0x081ce434", "0x081ce4d0",
             "0x081ce4e4", "0x081ce4f4", "0x081ce5cc", "0x081ce5e4",
             "0x081d0134", "0x081f7560", "0x081faf6c", "0x0823d220",
             "0x082704d0", "0x0828d720", "0x082de130"]
LAYOUT17 = ["0x081cb170", "0x081cb500", "0x081cc1d4", "0x081cc1e6",
            "0x081cc200", "0x081cc354", "0x081cc7f0", "0x081ccce0",
            "0x081cd36a", "0x081cd37e", "0x081d053c", "0x081d7460",
            "0x08228f20", "0x08228f34", "0x0822a578", "0x08265370",
            "0x0828f154"]
ALL = A3A + OVERLAP19 + LAYOUT17

recipes = json.loads((HERE / "recipes-measure.json").read_text())
spec = importlib.util.spec_from_file_location(
    "build_segment", DECOMP / "tools" / "build_segment.py")
bs = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bs)
bs.JV4_RECIPES = recipes

work = HERE / "measure-work"
(work / "obj").mkdir(parents=True, exist_ok=True)
recs = []
for i, a in enumerate(ALL):
    recs.append({"entry": a, "cave": hex(0x08380000 + i * 0x10000),
                 "cave_len": 0x8000})
entries, placed, refused = bs.oa_rescue_entries(work, recs)
out = {}
for p in placed:
    out[p["addr"]] = {"cave_span": p["cave_span"], "layout": p["layout"],
                      "source": p["source"], "config": p["config"]}
for r in refused:
    out[r["addr"]] = {"refused": r["reason"]}
(HERE / "fit.json").write_text(json.dumps(out, indent=1, sort_keys=True))
print("placed", len(placed), "refused", len(refused))
for a in ALL:
    print(a, out.get(a, {}).get("cave_span", out.get(a, {}).get("refused")))
