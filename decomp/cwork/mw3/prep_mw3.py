#!/usr/bin/env python3
"""MW-SPIKE3 prep: extract CM4 segment slices from the firmware corpus
(never committed) and emit per-model census TSVs for the Ghidra script.

Clean (decided) name = census name present and not an auto fn_*/FUN_*
placeholder. Outputs under the scratch dir (default
~/workspace/airreps/mw3-scratch): segs/<model>.bin, <model>_all.tsv,
<model>_named.tsv with rows: addr_hex \t size \t name_or_empty.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
FIRMWARE = Path.home() / "workspace/airreps/firmware"
SCRATCH = Path(sys.argv[1]) if len(sys.argv) > 1 else \
    Path.home() / "workspace/airreps/mw3-scratch"

MODELS = {
    # model: (census file, load base for the extracted slice)
    "s865": ("census-s865.json", None),
    "s705": ("census-s705.json", None),
    "s605": ("census-s605.json", None),
    "boot": ("census-bootregion.json", 0x08003000),
}


def clean(name):
    return bool(name) and not name.startswith("fn_") \
        and not name.startswith("FUN_")


def decided_names(model):
    """Decided clean name per address, from the registry/ledger of
    record for each model (same definition RESULTS-ML used for
    'bindable': registry named + unambiguous clean_name)."""
    if model == "s865":
        reg = json.loads(
            (DECOMP / "cleanup/name-registry.json").read_text())
        ambig = {d["clean_name"]
                 for d in (reg.get("ambiguous_clean_names") or [])
                 if isinstance(d, dict)}
        return {a: v["clean_name"] for a, v in reg["entries"].items()
                if v.get("named")
                and v.get("clean_name") in reg["by_clean_name"]
                and v.get("clean_name") not in ambig}
    ledger_file = {"s705": "ledger-s705.json", "s605": "ledger-s605.json",
                   "boot": "ledger-bootregion.json"}[model]
    led = json.loads((DECOMP / ledger_file).read_text())
    return {a: v["name"] for a, v in led["functions"].items()
            if clean(v.get("name"))}


def main():
    (SCRATCH / "segs").mkdir(parents=True, exist_ok=True)
    stats = {}
    for model, (census_file, slice_base) in MODELS.items():
        census = json.loads((DECOMP / census_file).read_text())
        seg = census["summary"]["segment"]
        base = seg["base"]
        if model == "boot":
            raw = (Path.home() / "workspace/airreps/fork-rewrite/decomp"
                   / "build/bootregion/reconstruction.bin").read_bytes()
        else:
            raw = (FIRMWARE / seg["image"]).read_bytes()
        blob = raw[seg["raw_offset"]: seg["raw_offset"] + seg["length"]]
        assert len(blob) == seg["length"], (model, len(blob), seg["length"])
        (SCRATCH / "segs" / f"cm4_{model}.bin").write_bytes(blob)
        load_base = slice_base if slice_base is not None else base
        decided = decided_names(model)
        rows_all, rows_named = [], []
        for f in census["functions"]:
            key = f"0x{f['address']:08x}"
            name = decided.get(key, "")
            rows_all.append(
                f"{f['address']:08x}\t{f['size']}\t{name}\n")
            if name:
                rows_named.append(
                    f"{f['address']:08x}\t{f['size']}\t{name}\n")
        (SCRATCH / f"{model}_all.tsv").write_text("".join(rows_all))
        (SCRATCH / f"{model}_named.tsv").write_text("".join(rows_named))
        stats[model] = {"load_base": f"0x{load_base:08x}",
                        "seg_len": seg["length"],
                        "census_functions": len(rows_all),
                        "named_functions": len(rows_named)}
        print(model, stats[model])
    (SCRATCH / "prep_stats.json").write_text(json.dumps(stats, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
