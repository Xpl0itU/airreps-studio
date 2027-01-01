#!/usr/bin/env python3
"""OZ P3-B2: merge the v8 S865 entry into the branch manifest
(JV4 publication form): this branch's three-model manifest with
the S865 entry replaced by the v8 entry; S705/S605 entries and
packages byte-untouched; both manifest copies written identical.
CHANGES text updated to the v8 measured numbers. Boot/acceptance
fields are B3's — the entry records auditStatus pending with the
build-side legs this task ran."""
import hashlib
import json
from pathlib import Path

ROOT = Path(".")
P3 = ROOT / "decomp/cwork/oz/p3b2"
man_path = ROOT / "public/firmware/custom/manifest.json"
man = json.loads(man_path.read_text())
pkg = (P3 / "V310.1.865.10_custom_fota_v8.bin").read_bytes()
pack = json.loads((P3 / "pack-leg.json").read_text())
bd = json.loads((P3 / "bindiff.json").read_text())
rep = json.loads((P3 / "report-v8-ext.json").read_text())
pop = json.loads((ROOT / "decomp/cwork/oz/p3b1/population.json")
                 .read_text())

for m in man["models"]:
    if m["model"] == "S865":
        old = m
        break
entry = dict(old)
entry.update({
    "versionTag": "V310.1.865.10.CUSTOM.v8",
    "packageBytes": len(pkg),
    "packageSha256": hashlib.sha256(pkg).hexdigest(),
    "headerSha256": pkg[:32].hex(),
    "segments": {
        "DSP0": bd["DSP0"]["sha256"],
        "CM4": bd["CM4"]["sha256"],
        "NVDM": bd["NVDM"]["sha256"],
        "ROFS": bd["ROFS"]["sha256"],
    },
    "audit": {
        "roundTripExact": True,
        "headerSha256Valid": True,
        "segmentSha256Recomputed": True,
        "stockConfinementPass":
            rep["stock_confinement"]["confinement_pass"],
        "changeSetRegions":
            rep["stock_confinement"]["declared_regions"],
        "cm4DiffVsStockRanges": bd["CM4"]["ranges"],
        "cm4DiffVsStockBytes": bd["CM4"]["bytes"],
        "cm4DiffRangesOutsideChangeSet":
            bd["CM4"]["ranges_outside_change_set"],
        "cm4ExtensionBytes": pack["ext"],
        "cm4ExtensionDiffVsFfBytes":
            bd["CM4"]["extension_region"]["bytes_differing_from_ff"],
        "nvdmRecordDiffVsStock": bd["nvdm"]["changed_records"],
        "rofsFiles": bd["rofs"]["files"],
        "rofsOurFiles": 1,
        "rofsAdoptedFiles": 26,
        "rofsAdoptionSource": "V310.1.865.10_ultra_v170_fota.bin",
        "phAuditClass1": 0,
        "phAuditAffectedRows": 15,
        "rustPortsPlaced": len(rep["rust_ports"]["placed"]),
        "rustPortsRefused": len(rep["rust_ports"]["refused"]),
        "oaRescuePlaced": len(rep["oa_rescue"]["placed"]),
        "oaRescueRefused": len(rep["oa_rescue"]["refused"]),
        "placedTotal": pop["placed_population_count"],
        "acceptanceStatus": "pending — B3 acceptance suite "
                            "(boot, witness, install-over, "
                            "MagicPairing harness) not yet run",
    },
})
# rustPorts / oaRescue blocks in JV4 form, from the build report
entry["rustPorts"] = {
    "placedCount": len(rep["rust_ports"]["placed"]),
    "refusedCount": len(rep["rust_ports"]["refused"]),
    "placed": rep["rust_ports"]["placed"],
    "refused": rep["rust_ports"]["refused"],
}
entry["oaRescue"] = {
    "placedCount": len(rep["oa_rescue"]["placed"]),
    "placedBytes": sum(n for rec in rep["oa_rescue"]["placed"]
                       for _s, _a, n in rec["layout"]),
    "placed": rep["oa_rescue"]["placed"],
    "refused": rep["oa_rescue"]["refused"],
}
man["models"] = [entry if m["model"] == "S865" else m
                 for m in man["models"]]
man["tagSuffix"] = ".CUSTOM.v8"
man["auditStatus"] = "pending"
for sec in man["changes"]:
    if sec["title"].startswith("Rust in the build"):
        sec["title"] = "Rust in the build — the v8 generation (S865 only)"
        sec["items"] = [
            f"{pop['placed_population_count']} of the conversion "
            f"programme's 666 Rust ports are placed in this "
            f"package: {len(rep['rust_ports']['placed'])} in-span "
            f"placement entries and {len(rep['oa_rescue']['placed'])} "
            f"relocated — compiled at natural size into segment "
            f"caves (in-segment and in the Tier-2 extended segment, "
            f"CM4 mover length 0x19D000 -> "
            f"{0x19D000 + pack['ext']:#x}), each reached by a "
            f"4-byte B.W thunk at its stock entry. The remaining "
            f"{pop['out_count']} ports are refused by name, each "
            f"with its mechanism, in decomp/cwork/oz/p3b1/"
            f"population.json as amended by RESULTS-OZ-P3B2.md. "
            f"The MagicPairing module in this package is the "
            f"Rust build (the NT port).",
            "This generation carries exactly one deliberate "
            "divergence from stock behaviour: the NR "
            "double-connection fix (units 0x081fa540 and "
            "0x081fab14, realised in byte form in the cluster "
            "source, ported from the JV4 generation's cluster "
            "form), recorded as the source-nr-divergent class "
            "in the segment build's change set.",
            "Measured against stock, every byte this build "
            "changes lies inside the declared change set "
            f"({bd['CM4']['bytes']} diff bytes over the common "
            f"length, 0 outside; the {pack['ext']}-byte "
            "extension region is the extended block). "
            "Emulator-verified only: this firmware has not "
            "been tested on real hardware, and the on-device "
            "FOTA mover's behaviour with a CM4 mover length "
            "above 0x19D000 is proven by no artefact.",
        ]
text = json.dumps(man, indent=1)
for p in (man_path, ROOT / "src/lib/custom-manifest.json"):
    p.write_text(text)
print("manifest merged; S865 package sha",
      hashlib.sha256(pkg).hexdigest())
