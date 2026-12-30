#!/usr/bin/env python3
"""MT-A z-size sweep: for every contained-entry / guard-A refused
record in the base ON report, compile its port at opt-level=s and
opt-level=z with the EXACT build_segment recipe and audit the
object exactly as rust_port_entries does (strip .ARM.exidx /
.ARM.extab, exactly one defined text symbol, force entry-section
alignment 2, audited span = .text.<entry> size, extra nonzero
allocated sections recorded as the build treats them).

G' (contained only) = first census entry strictly inside the
s-span, minus the entry address; victim set = the landed guard's
own definition (contained_entry_violations: any census entry of
any form strictly inside the span, except Rust candidates).
Output: cwork/mt/sweep.json.
"""
import json, re, subprocess, sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(DECOMP / "tools"))
import pipeline as P  # noqa: E402

RUSTC = str(Path.home() / ".cargo" / "bin" / "rustc")
OBJDUMP = str(P.TC_BIN / "arm-none-eabi-objdump")
WORK = DECOMP / "cwork" / "jv3" / "sweep-obj"
WORK.mkdir(parents=True, exist_ok=True)


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"{cmd[0]} failed: {r.stderr[-300:]}")
    return r.stdout


def audit(src: Path, opt: str, tag: str):
    """Mirror rust_port_entries' compile+audit at one opt level.
    Returns (text_size, entry, extra_sections, defined_count)."""
    text = src.read_text(errors="ignore")
    target = ("thumbv7em-none-eabihf"
              if re.search(r"\bf32\b|\bf64\b", text)
              else "thumbv7em-none-eabi")
    obj = WORK / f"{tag}_{opt}.o"
    try:
        r = subprocess.run(
            [RUSTC, "--edition", "2021", "--crate-type", "lib",
             "--emit", "obj", "--target", target,
             "-C", f"opt-level={opt}", "-C", "codegen-units=1",
             "-C", "panic=abort", "-C", "overflow-checks=off",
             "-C", "debuginfo=0", "-C", "target-cpu=cortex-m4",
             str(src), "-o", str(obj)],
            capture_output=True, text=True, timeout=900)
    except subprocess.TimeoutExpired:
        return None, None, ["rustc timeout 900s"], 0, None
    if r.returncode != 0:
        return None, None, ["rustc failed: " +
                            (r.stderr.strip().splitlines() or [""])[-1][:160]], 0, None
    for line in run([OBJDUMP, "-h", str(obj)]).splitlines():
        p = line.split()
        if len(p) >= 3 and (p[1].startswith(".ARM.exidx")
                            or p[1].startswith(".ARM.extab")):
            run([P.OBJCOPY, f"--remove-section={p[1]}", str(obj)])
    defined = []
    for line in run([P.NM, str(obj)]).splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "Tt":
            defined.append(parts[2])
    if len(defined) != 1:
        # Diagnostic only (MS-A's z figures were entry-section
        # sizes): the size of the non-outlined entry's section,
        # when identifiable. The build's audit refuses this
        # object outright; this number decides nothing.
        diag = None
        named = [d for d in defined
                 if not d.startswith("OUTLINED_FUNCTION")]
        if len(named) == 1:
            for line in run([OBJDUMP, "-h", str(obj)]).splitlines():
                p = line.split()
                if len(p) >= 3 and p[1] == f".text.{named[0]}":
                    diag = int(p[2], 16)
        return None, None, [f"{len(defined)} defined text symbols"], len(defined), diag
    entry = defined[0]
    run([P.OBJCOPY, "--set-section-alignment",
         f".text.{entry}=2", str(obj)])
    extra, text_size = [], None
    for line in run([OBJDUMP, "-h", str(obj)]).splitlines():
        p = line.split()
        if len(p) >= 3 and p[1].startswith("."):
            try:
                size = int(p[2], 16)
            except ValueError:
                continue
            if p[1] == f".text.{entry}":
                text_size = size
            if size and p[1] != f".text.{entry}" \
                    and p[1] not in (".comment", ".ARM.attributes",
                                     ".symtab", ".strtab", ".shstrtab") \
                    and not p[1].startswith((".debug", ".note")):
                extra.append(p[1])
    return text_size, entry, extra, 1, None


def main():
    report = json.loads((DECOMP / "cwork/jv3/on-report-1.json").read_text())
    ledger = json.loads(P.LEDGER.read_text())
    census = {f["address"]: f
              for f in json.loads(P.CENSUS.read_text())["functions"]}
    census_addrs = sorted(census)
    rust_cands = {int(k, 16) for k, row in ledger.items()
                  if ((row.get("c_conversion") or {}).get("source")
                      or "").endswith(".rs")}

    def classify(reason):
        if reason.startswith("contained-entry guard"):
            return "contained-entry"
        if "would displace promoted entry" in reason:
            return "guard-A displacement"
        if "allocated sections" in reason:
            return "audit"
        return "other"

    records, skipped = [], []
    refused = report["rust_ports"]["refused"]
    prog_path = DECOMP / "cwork/jv3/sweep-progress.jsonl"
    done = {}
    if prog_path.exists():
        for line in prog_path.read_text().splitlines():
            if line.strip():
                rec = json.loads(line)
                done[rec["addr"]] = rec
    prog = prog_path.open("a")
    for i, item in enumerate(refused):
        if item["addr"] in done:
            records.append(done[item["addr"]])
            continue
        cls = classify(item["reason"])
        if cls not in ("contained-entry", "guard-A displacement", "audit"):
            skipped.append({"addr": item["addr"], "class": cls,
                            "reason": item["reason"]})
            continue
        addr = int(item["addr"], 16)
        row = ledger.get(f"0x{addr:08x}") or {}
        rel = (row.get("c_conversion") or {}).get("source") or ""
        src = DECOMP / rel
        tag = re.sub(r"[^A-Za-z0-9]+", "_", rel)
        ccfg = ((row.get("c_conversion") or {}).get(
            "probe_semantic_build") or "")
        m2 = re.search(r"-O([sz])\b", ccfg)
        recorded_opt = m2.group(1) if m2 else None
        if recorded_opt == "s":
            s_size, s_entry, s_extra, s_def, s_diag = None, None, None, None, None
            z_size, z_entry, z_extra, z_def, z_diag = audit(src, "z", tag)
        elif recorded_opt == "z":
            s_size, s_entry, s_extra, s_def, s_diag = audit(src, "s", tag)
            z_size, z_entry, z_extra, z_def, z_diag = None, None, None, None, None
        else:
            s_size, s_entry, s_extra, s_def, s_diag = audit(src, "s", tag)
            z_size, z_entry, z_extra, z_def, z_diag = audit(src, "z", tag)
        rec = {"addr": item["addr"], "refusal_class": cls,
               "source": rel, "entry": s_entry or z_entry,
               "S_s": s_size, "S_z": z_size,
               "extra_sections_s": s_extra, "extra_sections_z": z_extra,
               "z_entry_text_bytes_diag": z_diag,
               "s_entry_text_bytes_diag": s_diag,
               "standing_refusal": "recovery blocked by standing "
                                   "placement refusal" in item["reason"]}
        m = re.search(r"displace promoted entry 0x([0-9a-f]+)", item["reason"])
        rec["displaced"] = ("0x" + m.group(1).zfill(8)) if m else None
        if cls == "guard-A displacement" and m:
            disp = int(m.group(1), 16)
            rec["fits_s_disp"] = bool(s_size is not None and addr + s_size <= disp)
            rec["fits_z_disp"] = bool(z_size is not None and addr + z_size <= disp)
        if cls == "contained-entry" and s_size:
            victims = [v for v in census_addrs
                       if addr < v < addr + s_size
                       and v not in rust_cands]
            rec["victims"] = [f"0x{v:08x}" for v in victims]
            rec["G_prime"] = (victims[0] - addr) if victims else None
            rec["fits_z"] = bool(z_size is not None and victims
                                 and z_size <= victims[0] - addr)
            rec["overshoot_s"] = s_size - (victims[0] - addr) if victims else None
        else:
            rec["victims"] = None
            rec["G_prime"] = None
            rec["fits_z"] = None
            rec["overshoot_s"] = None
        rec["shrinks_z"] = bool(s_size is not None and z_size is not None
                                and z_size < s_size)
        records.append(rec)
        prog.write(json.dumps(rec) + "\n")
        prog.flush()
        if (i + 1) % 50 == 0:
            print(f"{i + 1}/{len(refused)}", flush=True)

    contained = sorted((r for r in records
                        if r["refusal_class"] == "contained-entry"),
                       key=lambda r: (r["overshoot_s"] is None,
                                      r["overshoot_s"] or 0))
    guarda = sorted((r for r in records
                     if r["refusal_class"] == "guard-A displacement"),
                    key=lambda r: r["addr"])
    out = {"base_report": "cwork/jv3/on-report-1.json",
           "base_segment_sha256": report["built_sha256"],
           "summary": {
               "refused_total": len(refused),
               "contained_swept": len(contained),
               "contained_fits_z": sum(1 for r in contained if r["fits_z"]),
               "guardA_swept": len(guarda),
               "guardA_shrinks_z": sum(1 for r in guarda if r["shrinks_z"]),
               "skipped": len(skipped)},
           "records": records,
           "skipped_records": skipped}
    dest = DECOMP / "cwork/jv3/sweep.json"
    dest.write_text(json.dumps(out, indent=1))
    print(json.dumps(out["summary"], indent=1))
    print("wrote", dest)


if __name__ == "__main__":
    main()
