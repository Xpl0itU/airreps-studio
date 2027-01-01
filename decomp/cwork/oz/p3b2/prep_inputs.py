#!/usr/bin/env python3
"""OZ P3-B2 build inputs:
- recipes-ext-v8.json: B1 recipes-v8.json + per-record rs recipes
  for the staged extended set from account/verify recipe_env
  (NY_RS_OPT=3 -> o3, else json), Tier-2 0x082a13e4 pinned to
  standing (JV4 artefact-B fallback), pulled-9 excluded.
- rescue-ext-staged.json: extended-manifest records minus the
  9 PULLED records (see RESULTS-OZ-P3B2.md s1), {entry,cave,
  cave_len} for build_segment --oa-rescue."""
import glob, json
from pathlib import Path

OZ = Path("decomp/cwork/oz")
PULLED9 = ["0x081ce548", "0x081cef04", "0x08202eb8", "0x08204fc4",
           "0x082954dc", "0x082de568", "0x081d4768", "0x08279960",
           "0x08266534"]

env = {}
for f in sorted(glob.glob(str(OZ / "p1j*/account-*.json"))) \
        + sorted(glob.glob(str(OZ / "p3inc*/account*.json"))):
    d = json.loads(Path(f).read_text())
    if "control" in f:
        continue
    env[d["addr"]] = (d.get("recipe_env") or {}).get("NY_RS_OPT")
for f in sorted(glob.glob(str(OZ / "p1l*/verify-*.json"))):
    d = json.loads(Path(f).read_text())
    env[d["addr"]] = (d.get("recipe_env") or {}).get("NY_RS_OPT")

recipes = json.loads((OZ / "p3b1/recipes-v8.json").read_text())
man = json.loads((OZ / "p3b1/extended-manifest.json").read_text())
rescue = []
for r in man["records"]:
    a = r["address"]
    if a in PULLED9:
        continue
    if a == "0x082a13e4":
        recipes[a] = {"rs": "standing", "c": "o2",
                      "rs_ext_fallback": "JV4 artefact B: o3 layout "
                      "140 B > Tier-2 cave 132 B; standing is the OA "
                      "Tier-2 validated layout (132 B)"}
        rescue.append({"entry": a, "cave": r["cave"], "cave_len": 132})
        continue
    rs = "o3" if env.get(a) == "3" else "json"
    prev = recipes.get(a) or {}
    recipes[a] = {"rs": rs, "c": prev.get("c", "o2")}
    rescue.append({"entry": a, "cave": r["cave"],
                   "cave_len": r["cave_len"]})
json.dump(recipes, open(OZ / "p3b2/recipes-ext-v8.json", "w"),
          indent=1, sort_keys=True)
json.dump(rescue, open(OZ / "p3b2/rescue-ext-staged.json", "w"),
          indent=1)
print("recipes", len(recipes), "rescue staged", len(rescue))
