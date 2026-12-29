"""Task NW — settle the S705/S605 manifest ROFS counts from the
shipped bytes, the NS-WS1 way: unpack each shipped custom package
with the repo's fota_pack, parse its ROFS with the repo's
rofs_build.inventory, and classify every entry by content against
the model's own stock package and the recorded adoption source
(V310.1.865.10_ultra_v170_fota.bin, the rofsAdoptionSource named in
all three manifest entries).

Classification (NS-WS1's rule, recovered from ns-ws1-bindiff.json):
  1. name in stock inventory with equal content sha256
       -> "content identical to stock"
  2. elif name in ULTRA inventory with equal content sha256
       -> "content == ULTRA (adopted)"
  3. else -> "custom-only (ours)"
Manifest mapping: rofsFiles = total entries,
rofsOurFiles = class 3, rofsAdoptedFiles = class 2.
"""
import sys, json, hashlib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "decomp" / "tools"))
import fota_pack as fp
import rofs_build as rb

CORPUS = Path.home() / "workspace" / "airreps" / "firmware"
ULTRA_PKG = "V310.1.865.10_ultra_v170_fota.bin"
ULTRA_SHA = ("a850748433a7964193827d4a6d7c744f2268cc19f2"
             "bb91d478219970c91ad252")

kv = fp.key_iv()
manifest = json.loads(
    (ROOT / "public" / "firmware" / "custom" / "manifest.json")
    .read_text())
by_model = {m["model"]: m for m in manifest["models"]}


def sha256(b):
    return hashlib.sha256(b).hexdigest()


def rofs_of(package_bytes, bounds):
    raw = fp.unpack(package_bytes, kv, bounds)
    return raw[bounds[3]:bounds[4]]


def inv_by_name(rofs):
    """(inventory list, name -> content sha). Duplicate names are
    tolerated only when every duplicate carries identical content
    (the ui.lz4 pair at rids 0x00fe/0xffff does)."""
    inv = rb.inventory(rofs)
    by_name = {}
    for _rid, name, _size, s in inv:
        assert by_name.setdefault(name, s) == s, \
            f"duplicate name {name} with differing content"
    return inv, by_name


# Adoption source inventory (same package for all three models).
ultra_bytes = (CORPUS / ULTRA_PKG).read_bytes()
assert sha256(ultra_bytes) == ULTRA_SHA, "ULTRA package sha drift"
ultra_inv, ultra_by_name = inv_by_name(
    rofs_of(ultra_bytes, fp.MODELS["865"]["bounds"]))
print(f"ULTRA source {ULTRA_PKG}: {len(ultra_inv)} ROFS entries")

out = {}
for model in ("S705", "S605"):
    code = model[1:]
    cfg = fp.MODELS[code]
    bounds = cfg["bounds"]
    entry = by_model[model]

    custom = (ROOT / "public" / "firmware" / "custom"
              / entry["file"]).read_bytes()
    assert sha256(custom) == entry["packageSha256"], \
        f"{model}: shipped package sha != manifest packageSha256"
    stock = (CORPUS / cfg["stock_pkg"]).read_bytes()
    assert fp.digest(stock).hex() == cfg["stock_sha"], \
        f"{model}: corpus stock package != fota_pack stock_sha pin"

    custom_rofs = rofs_of(custom, bounds)
    assert sha256(custom_rofs) == entry["segments"]["rofs"]["sha256"], \
        f"{model}: unpacked ROFS sha != manifest segments.rofs.sha256"
    stock_inv, stock_by_name = inv_by_name(rofs_of(stock, bounds))
    custom_inv, _ = inv_by_name(custom_rofs)

    files = {}
    counts = {"stock": 0, "adopted": 0, "ours": 0}
    entry_counts = {"stock": 0, "adopted": 0, "ours": 0}
    for rid, name, size, s in custom_inv:
        if stock_by_name.get(name) == s:
            cls, key = "content identical to stock", "stock"
        elif ultra_by_name.get(name) == s:
            cls, key = "content == ULTRA (adopted)", "adopted"
        else:
            cls, key = "custom-only (ours)", "ours"
        entry_counts[key] += 1
        if name not in files:
            counts[key] += 1
            files[name] = {
                "rid": rid, "size": size, "sha256": s, "class": cls,
                "stock_sha256": stock_by_name.get(name),
                "ultra_sha256": ultra_by_name.get(name),
            }
    dropped = [n for _, n, _, _ in stock_inv if n not in files]
    result = {
        "versionTag": entry["versionTag"],
        "packageSha256": entry["packageSha256"],
        "rofsSegmentSha256": sha256(custom_rofs),
        "stockPackage": cfg["stock_pkg"],
        "stockRofsEntries": len(stock_inv),
        "entryRecords": len(custom_inv),
        "total": len(files),
        "adopted": counts["adopted"],
        "stockIdentical": counts["stock"],
        "ours": counts["ours"],
        "entryLevel": {
            "adopted": entry_counts["adopted"],
            "stockIdentical": entry_counts["stock"],
            "ours": entry_counts["ours"],
        },
        "manifestBefore": {
            "rofsFiles": entry["audit"]["rofsFiles"],
            "rofsOurFiles": entry["audit"]["rofsOurFiles"],
            "rofsAdoptedFiles": entry["audit"]["rofsAdoptedFiles"],
        },
        "droppedFromStock": dropped,
        "files": files,
    }
    out[model] = result
    print(f"{model} {entry['versionTag']}: {len(files)} distinct "
          f"files ({len(custom_inv)} entry records) "
          f"-> adopted {counts['adopted']}, stock-identical "
          f"{counts['stock']}, ours {counts['ours']} "
          f"(manifest says {entry['audit']['rofsFiles']}/"
          f"{entry['audit']['rofsOurFiles']}/"
          f"{entry['audit']['rofsAdoptedFiles']}); "
          f"stock ROFS {len(stock_inv)} entries, "
          f"dropped-from-stock {dropped}")

dest = ROOT / "decomp" / "cwork" / "nw" / "nw-rofs-counts.json"
dest.write_text(json.dumps(out, indent=1) + "\n")
print("wrote", dest)
