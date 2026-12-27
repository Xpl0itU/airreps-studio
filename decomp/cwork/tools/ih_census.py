#!/usr/bin/env python3
"""Task IH census: unprototyped ()-declaration scan of decomp/src.

Scope: every .c file under decomp/src EXCLUDING src/reference/**
(raw Ghidra reference is not candidate material, Task IG's
boundary).  Three compile probes plus a source-pattern pass:

  gcc13-strict   chain flags + -Werror=strict-prototypes
                 (diagnostic: "function declaration isn't a
                 prototype", reported at the declaration line)
  gcc15-strict   gcc15 with -std=gnu17 -Werror=strict-prototypes
                 (same diagnostic in the newer front end)
  gcc15-c23      gcc15 default dialect (gnu23): () declares
                 (void), so calls with arguments error with
                 "too many arguments to function 'NAME'" and a
                 "declared here" note at the declaration
  pattern        regex over .c/.h for `... name();` declarations
                 (catches callees never called with arguments,
                 which the C23 probe cannot see, and headers,
                 which no probe compiles standalone)

A hit is in class when the flagged line is a declaration
(ends in `();`), not a definition.  Enrichment adds call
sites, the callee kind (ext_/fn_/other) and the ledger
record(s) whose shipped source contains the declaration.
"""
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
SRC = DECOMP / "src"
REF = SRC / "reference"

COMPILERS = {
    "gcc13": Path.home() / "workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-gcc",
    "gcc15": Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-gcc",
}
BASE_FLAGS = [
    "-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
    "-fno-builtin", "-ffunction-sections", "-fdata-sections",
    "-nostdlib", "-Wall", "-Wno-unused", "-Wno-parentheses",
    "-Wno-misleading-indentation", "-Wno-format", "-Wno-sign-compare",
    "-Wno-unused-result", "-fsyntax-only",
]
STRICT = re.compile(
    r"^(.*?):(\d+):(\d+): error: function declaration isn't a "
    r"prototype")
TOOMANY = re.compile(
    r"^(.*?):(\d+):(\d+): error: too many arguments to function "
    r"'([^']+)'")
DECLHERE = re.compile(
    r"^(.*?):(\d+):(\d+): note: declared here")
DECLPAT = re.compile(
    r"^\s*(?:extern\s+)?[A-Za-z_][A-Za-z0-9_ \*]*?"
    r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(\s*\)\s*;")


def version(cc):
    return subprocess.run([str(cc), "--version"], capture_output=True,
                          text=True, check=True).stdout.splitlines()[0]


def chunks(files, n=100):
    for i in range(0, len(files), n):
        yield files[i:i + n]


def run_batch(job):
    probe, cc, extra, batch = job
    cmd = [str(cc), *BASE_FLAGS, *extra, *[str(p) for p in batch]]
    r = subprocess.run(cmd, capture_output=True, text=True)
    strict, toomany, notes = [], [], []
    lines = r.stderr.splitlines()
    for i, line in enumerate(lines):
        m = STRICT.match(line)
        if m:
            strict.append({"file": str(Path(m.group(1)).resolve()
                                       .relative_to(REPO)),
                           "line": int(m.group(2))})
            continue
        m = TOOMANY.match(line)
        if m:
            entry = {"file": str(Path(m.group(1)).resolve()
                                 .relative_to(REPO)),
                     "line": int(m.group(2)),
                     "callee": m.group(4), "decl_line": None}
            for nxt in lines[i + 1:i + 6]:
                nm = DECLHERE.match(nxt)
                if nm and Path(nm.group(1)).resolve() == \
                        Path(m.group(1)).resolve():
                    entry["decl_line"] = int(nm.group(2))
                    break
            toomany.append(entry)
    return {"probe": probe, "strict": strict, "toomany": toomany,
            "returncode": r.returncode}


def pattern_pass(files):
    hits = []
    for p in files:
        try:
            text = p.read_text(errors="ignore")
        except OSError:
            continue
        for i, line in enumerate(text.splitlines(), 1):
            m = DECLPAT.match(line)
            if m and "(" in line and "return" not in line:
                hits.append({
                    "file": str(p.resolve().relative_to(REPO)),
                    "line": i, "callee": m.group(1),
                    "text": line.strip()})
    return hits


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else \
        HERE.parent / "ih-census.json"
    files = sorted(p for p in SRC.rglob("*.c")
                   if REF not in p.parents)
    hfiles = sorted(p for p in SRC.rglob("*.h")
                    if REF not in p.parents)
    probes = [
        ("gcc13-strict", COMPILERS["gcc13"],
         ["-Werror=strict-prototypes"]),
        ("gcc15-strict", COMPILERS["gcc15"],
         ["-std=gnu17", "-Werror=strict-prototypes"]),
        ("gcc15-c23", COMPILERS["gcc15"], []),
    ]
    result = {
        "method": {
            "scope": "all .c files under decomp/src excluding "
                     "src/reference/**; pattern pass also over .h",
            "files_checked": len(files),
            "headers_checked": len(hfiles),
            "base_flags": BASE_FLAGS,
            "probes": [p[0] for p in probes],
        },
        "compilers": {n: {"version": version(c), "path": str(c)}
                      for n, c in COMPILERS.items()},
        "probes": {},
    }
    texts = {}
    def text_of(rel):
        if rel not in texts:
            texts[rel] = (REPO / rel).read_text(
                errors="ignore").splitlines()
        return texts[rel]

    for name, cc, extra in probes:
        jobs = [(name, cc, extra, b) for b in chunks(files)]
        strict, toomany = [], []
        with ThreadPoolExecutor(max_workers=2) as ex:
            for part in ex.map(run_batch, jobs):
                strict.extend(part["strict"])
                toomany.extend(part["toomany"])
        # classify strict hits: declaration (line matches the
        # (); pattern) vs definition/other
        decl_hits, other_hits = [], []
        seen = set()
        for h in strict:
            key = (h["file"], h["line"])
            if key in seen:
                continue
            seen.add(key)
            line = text_of(h["file"])[h["line"] - 1]
            m = DECLPAT.match(line)
            entry = {**h, "text": line.strip(),
                     "callee": m.group(1) if m else None}
            (decl_hits if m else other_hits).append(entry)
        result["probes"][name] = {
            "strict_decl_hits": decl_hits,
            "strict_non_decl_hits": other_hits,
            "toomany_hits": toomany,
        }
    pat = pattern_pass(files + hfiles)
    result["pattern_hits"] = pat
    # unified in-class set: (file, callee) from pattern pass,
    # corroborated by probes
    probe_pairs = set()
    for name, p in result["probes"].items():
        for h in p["strict_decl_hits"]:
            if h["callee"]:
                probe_pairs.add((h["file"], h["callee"]))
        for h in p["toomany_hits"]:
            probe_pairs.add((h["file"], h["callee"]))
    pat_pairs = {(h["file"], h["callee"]) for h in pat}
    result["summary"] = {
        "pattern_pairs": sorted(map(list, pat_pairs)),
        "probe_pairs": sorted(map(list, probe_pairs)),
        "pattern_only": sorted(map(list, pat_pairs - probe_pairs)),
        "probe_only": sorted(map(list, probe_pairs - pat_pairs)),
        "in_class_pairs": sorted(map(list, pat_pairs | probe_pairs)),
        "files_affected": sorted({f for f, _ in
                                  pat_pairs | probe_pairs}),
    }
    out.write_text(json.dumps(result, indent=1) + "\n")
    print(json.dumps(result["summary"], indent=1))


if __name__ == "__main__":
    main()
