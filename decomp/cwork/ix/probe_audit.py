#!/usr/bin/env python3
"""ix probe_audit — compile each Tier B probe with the exact
recorded rustc configuration (fw_opt_driver_rs.rust_compile)
and audit the undefined-symbol surface with the toolchain nm.
The chain's refusal rule (_link_extract) is symbol-based: any
undefined symbol that is not an ext_<addr8> binding refuses the
candidate. A probe with an empty undefined surface therefore
passes the chain's symbol gate by construction; a probe whose
surface names a core helper is refused, and the symbol is the
evidence."""
import json, re, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
PROBES = HERE / "probes"
OUT = HERE / "probe-objs"
RUSTC = Path.home() / ".cargo" / "bin" / "rustc"
NM = Path.home() / "workspace/airreps/decomp-tools" / \
    "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" / "bin" / \
    "arm-none-eabi-nm"

def main():
    OUT.mkdir(exist_ok=True)
    rows = []
    for src in sorted(PROBES.glob("probe_*.rs")):
        obj = OUT / (src.stem + ".o")
        cmd = [str(RUSTC), "--edition", "2021", "--crate-type",
               "lib", "--emit", "obj", "--target",
               "thumbv7em-none-eabi", "-C", "opt-level=s",
               "-C", "codegen-units=1", "-C", "panic=abort",
               "-C", "overflow-checks=off", "-C", "debuginfo=0",
               "-C", "target-cpu=cortex-m4", str(src), "-o",
               str(obj)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        row = {"probe": src.stem, "compiled": r.returncode == 0}
        if r.returncode != 0:
            row["error"] = (r.stderr or "").strip().splitlines()[-1]
            rows.append(row); print(row); continue
        nm = subprocess.run([str(NM), "-u", str(obj)],
                            capture_output=True, text=True)
        undef = [ln.split()[-1] for ln in nm.stdout.splitlines()
                 if ln.split()]
        nm2 = subprocess.run([str(NM), "-S", str(obj)],
                             capture_output=True, text=True)
        text_sizes = {}
        for ln in nm2.stdout.splitlines():
            parts = ln.split()
            if len(parts) == 4 and parts[2] in ("T", "t"):
                text_sizes[parts[3]] = int(parts[1], 16)
        row["undefined"] = undef
        row["text_sizes"] = text_sizes
        # Orphan-tripwire replication (cprobe._check_obj_orphans):
        # the entry section's relocations must not reference any
        # other text symbol defined by the same object.
        entry = src.stem
        defined = set(text_sizes) - {entry}
        orphans = []
        if defined:
            READELF = str(NM).replace("arm-none-eabi-nm",
                                 "arm-none-eabi-readelf")
            rr = subprocess.run([READELF, "-r", "-W", str(obj)],
                                capture_output=True, text=True)
            cur = None
            for ln in rr.stdout.splitlines():
                m = re.search(r"Relocation section '([^']+)'", ln)
                if m:
                    cur = m.group(1); continue
                if cur and (cur.endswith(f".text.{entry}")
                            or cur in (".rel.text", ".rela.text")):
                    parts = ln.split()
                    if len(parts) >= 5 and parts[4] in defined:
                        orphans.append(parts[4])
        row["orphan_calls"] = sorted(set(orphans))
        rows.append(row)
        print(f"{src.stem}: undef={undef} orphans={row['orphan_calls']} text={text_sizes}")
    (HERE / "probe-audit.json").write_text(
        json.dumps(rows, indent=1) + "\n")

if __name__ == "__main__":
    main()
