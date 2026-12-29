#!/usr/bin/env python3
"""MT-C sweep2: recompile (a) the 32 z-outliner records from MT-A's
sweep at opt-level=z + -C llvm-args=-enable-machine-outliner=never
and audit exactly as sweep.py / rust_port_entries does; (b) the 20
clean contained z-fits and 5 contained z non-fits at plain z and at
z+lever, byte-comparing the entry section (after the standard
exidx/extab strip + alignment-2 normalisation) and the audited
span. Output: cwork/mt/sweep2.json (additive; sweep.json untouched).
"""
import json, re, subprocess, sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(DECOMP / "tools"))
import pipeline as P  # noqa: E402

RUSTC = str(Path.home() / ".cargo" / "bin" / "rustc")
OBJDUMP = str(P.TC_BIN / "arm-none-eabi-objdump")
WORK = DECOMP / "cwork" / "mt" / "sweep2-obj"
WORK.mkdir(parents=True, exist_ok=True)
LEVER = "-enable-machine-outliner=never"


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"{cmd[0]} failed: {r.stderr[-300:]}")
    return r.stdout


def compile_audit(src: Path, tag: str, lever: bool):
    """Mirror sweep.py audit() at opt-level=z, optionally with the
    outliner lever. Returns dict with audited span, defined text
    symbols, extra sections, and entry-section bytes (hex) after
    strip + alignment-2 normalisation."""
    text = src.read_text(errors="ignore")
    target = ("thumbv7em-none-eabihf"
              if re.search(r"\bf32\b|\bf64\b", text)
              else "thumbv7em-none-eabi")
    obj = WORK / f"{tag}_{'zlever' if lever else 'z'}.o"
    cmd = [RUSTC, "--edition", "2021", "--crate-type", "lib",
           "--emit", "obj", "--target", target,
           "-C", "opt-level=z", "-C", "codegen-units=1",
           "-C", "panic=abort", "-C", "overflow-checks=off",
           "-C", "debuginfo=0", "-C", "target-cpu=cortex-m4"]
    if lever:
        cmd += ["-C", f"llvm-args={LEVER}"]
    cmd += [str(src), "-o", str(obj)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        return {"ok": False, "error": (r.stderr.strip().splitlines()
                                       or [""])[-1][:160]}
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
    out = {"ok": True, "defined_text_symbols": defined,
           "defined_count": len(defined)}
    if len(defined) != 1:
        return out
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
    # Entry-section bytes: objdump -s hex payload, addresses stripped.
    raw = run([OBJDUMP, "-s", "-j", f".text.{entry}", str(obj)])
    hexbytes = []
    for line in raw.splitlines():
        m = re.match(r"\s*[0-9a-f]+\s+((?:[0-9a-f]{2,8}\s*){1,4})", line)
        if m:
            hexbytes.append(re.sub(r"\s+", "", m.group(1)))
    out.update({"entry": entry, "S": text_size, "extra_sections": extra,
                "entry_section_hex": "".join(hexbytes)})
    return out


def main():
    sweep = json.loads((DECOMP / "cwork/mt/sweep.json").read_text())
    recs = sweep["records"]
    by_addr = {r["addr"]: r for r in recs}

    def tag_of(r):
        return re.sub(r"[^A-Za-z0-9]+", "_", r["source"])

    # (a) the 32 outliner records at z+lever
    outliner = [r for r in recs if r["S_z"] is None]
    assert len(outliner) == 32, len(outliner)
    res32 = []
    for r in outliner:
        a = compile_audit(DECOMP / r["source"], tag_of(r), lever=True)
        rec = {"addr": r["addr"], "refusal_class": r["refusal_class"],
               "source": r["source"], "S_z_mt_a": None,
               "z_entry_text_bytes_diag_mt_a":
                   r["z_entry_text_bytes_diag"],
               "G_prime": r["G'"], "defined_text_symbols":
                   a.get("defined_text_symbols"),
               "S_z2": a.get("S"), "extra_sections_z2":
                   a.get("extra_sections")}
        if r["refusal_class"] == "contained-entry" and r["G'"] is not None:
            rec["fits_z2"] = bool(a.get("S") is not None
                                  and a["S"] <= r["G'"])
        else:
            rec["fits_z2"] = None
        res32.append(rec)
        print("32:", r["addr"], a.get("S"), rec["fits_z2"], flush=True)

    # (b) 20 clean contained fits: plain z vs z+lever byte-identity
    clean_fits = [r for r in recs if r.get("fits_z")
                  and not r["standing_refusal"]]
    assert len(clean_fits) == 20, len(clean_fits)

    # (c) 5 contained non-fits with an audited plain-z span (addr order)
    nonfits = sorted((r for r in recs
                      if r["refusal_class"] == "contained-entry"
                      and r["S_z"] is not None and not r.get("fits_z")),
                     key=lambda r: r["addr"])[:5]

    def identity_group(group, label):
        rows = []
        for r in group:
            plain = compile_audit(DECOMP / r["source"], tag_of(r),
                                  lever=False)
            lev = compile_audit(DECOMP / r["source"], tag_of(r),
                                lever=True)
            ident = (plain.get("entry_section_hex")
                     == lev.get("entry_section_hex")
                     and plain.get("S") == lev.get("S")
                     and plain.get("entry_section_hex") is not None)
            rows.append({"addr": r["addr"], "source": r["source"],
                         "S_z_plain": plain.get("S"),
                         "S_z_lever": lev.get("S"),
                         "entry_bytes_identical": ident})
            print(label, r["addr"], plain.get("S"), lev.get("S"),
                  ident, flush=True)
        return rows

    fits_id = identity_group(clean_fits, "fit:")
    nonfits_id = identity_group(nonfits, "nonfit:")

    out = {"lever": f"-C llvm-args={LEVER}",
           "rustc": subprocess.run([RUSTC, "--version"],
                                   capture_output=True,
                                   text=True).stdout.strip(),
           "outliner32": res32,
           "fits20_byte_identity": fits_id,
           "nonfits5_byte_identity": nonfits_id,
           "summary": {
               "outliner_records": len(res32),
               "outliner_single_symbol": sum(
                   1 for r in res32
                   if r["defined_text_symbols"] is not None
                   and len(r["defined_text_symbols"]) == 1),
               "outliner_contained_fits_z2": sum(
                   1 for r in res32 if r["fits_z2"]),
               "fits20_identical": sum(
                   1 for r in fits_id if r["entry_bytes_identical"]),
               "nonfits5_identical": sum(
                   1 for r in nonfits_id if r["entry_bytes_identical"])}}
    dest = DECOMP / "cwork/mt/sweep2.json"
    dest.write_text(json.dumps(out, indent=1))
    print(json.dumps(out["summary"], indent=1))
    print("wrote", dest)


if __name__ == "__main__":
    main()
