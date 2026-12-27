#!/usr/bin/env python3
"""Task IG census: implicit-function-declaration scan of decomp/src.

Method: every .c file under decomp/src is passed to both ARM GCC
front ends in batches of 100 with -fsyntax-only and
-Werror=implicit-function-declaration.  GCC reports the first use
of each implicitly declared callee in a translation unit; this
script de-duplicates those diagnostics by (file, callee), then
finds every textual call site of that callee in the file.  A hit is
classified as the func_/fn_ self-call class when swapping that
prefix yields a function defined in the same source.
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

COMPILERS = {
    "gcc13": Path.home() / "workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-gcc",
    "gcc15": Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-gcc",
}
FLAGS = [
    "-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
    "-fno-builtin", "-ffunction-sections", "-fdata-sections",
    "-nostdlib", "-Wall", "-Wno-unused", "-Wno-parentheses",
    "-Wno-misleading-indentation", "-Wno-format", "-Wno-sign-compare",
    "-Wno-unused-result", "-Werror=implicit-function-declaration",
    "-fsyntax-only",
]
DIAG = re.compile(
    r"^(.*?):(\d+):(\d+): error: implicit declaration of function "
    r"'([^']+)'(?:; did you mean '([^']+)')?")
ERROR = re.compile(r"^(.*?):(\d+):(\d+): error: (.*)$")
DEFN = re.compile(
    r"^\s*(?:[A-Za-z_][\w\s\*]*?)\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{",
    re.M)


def version(cc):
    return subprocess.run([str(cc), "--version"], capture_output=True,
                          text=True, check=True).stdout.splitlines()[0]


def chunks(files, n=100):
    for i in range(0, len(files), n):
        yield files[i:i + n]


def run_batch(job):
    name, cc, batch = job
    cmd = [str(cc), *FLAGS, *[str(p) for p in batch]]
    r = subprocess.run(cmd, capture_output=True, text=True)
    hits = []
    other = []
    for line in r.stderr.splitlines():
        m = DIAG.match(line)
        if m:
            hits.append({
                "file": str(Path(m.group(1)).resolve().relative_to(REPO)),
                "line": int(m.group(2)),
                "column": int(m.group(3)),
                "callee": m.group(4),
                "suggestion": m.group(5),
            })
            continue
        m = ERROR.match(line)
        if m:
            other.append({
                "file": str(Path(m.group(1)).resolve().relative_to(REPO)),
                "line": int(m.group(2)),
                "message": m.group(4),
            })
    return {"compiler": name, "returncode": r.returncode,
            "hits": hits, "other_errors": other}


def defined_symbols(text):
    return sorted(set(DEFN.findall(text)))


def enrich(hit):
    path = REPO / hit["file"]
    text = path.read_text(errors="ignore")
    callee = hit["callee"]
    sites = []
    for i, line in enumerate(text.splitlines(), 1):
        if re.search(rf"\b{re.escape(callee)}\s*\(", line):
            sites.append(i)
    defs = defined_symbols(text)
    swapped = None
    if callee.startswith("func_"):
        swapped = "fn_" + callee[5:]
    elif callee.startswith("fn_"):
        swapped = "func_" + callee[3:]
    return {
        **hit,
        "call_sites": sites,
        "defined_symbols": defs,
        "prefix_swapped": swapped,
        "self_call_prefix_class": bool(swapped and swapped in defs),
        "true_entry_if_class": swapped if swapped and swapped in defs else None,
    }


def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else HERE.parent / "ig-census.json"
    files = sorted(SRC.rglob("*.c"))
    result = {
        "method": {
            "scope": "all .c files under decomp/src",
            "files_checked": len(files),
            "batch_size": 100,
            "flags": FLAGS,
            "diagnostic_unit": "first implicit use per (translation unit, callee); call_sites lists every textual call of that callee in the file",
        },
        "compilers": {},
    }
    for name, cc in COMPILERS.items():
        jobs = [(name, cc, batch) for batch in chunks(files)]
        raw_hits = []
        other_errors = []
        nonzero = 0
        with ThreadPoolExecutor(max_workers=2) as ex:
            for part in ex.map(run_batch, jobs):
                nonzero += part["returncode"] != 0
                raw_hits.extend(part["hits"])
                other_errors.extend(part["other_errors"])
        dedup = {}
        for hit in raw_hits:
            dedup[(hit["file"], hit["callee"])] = hit
        hits = [enrich(h) for _, h in sorted(dedup.items())]
        result["compilers"][name] = {
            "version": version(cc),
            "path": str(cc),
            "batches": len(jobs),
            "batches_nonzero": nonzero,
            "diagnostic_rows": len(raw_hits),
            "distinct_file_callee_hits": len(hits),
            "files_affected": len({h["file"] for h in hits}),
            "self_call_prefix_hits": sum(h["self_call_prefix_class"] for h in hits),
            "other_error_diagnostics": len(other_errors),
            "other_errors_sample": other_errors[:50],
            "hits": hits,
        }
    sets = {
        name: {(h["file"], h["callee"]) for h in c["hits"]}
        for name, c in result["compilers"].items()
    }
    result["comparison"] = {
        "union_distinct_file_callee_hits": len(set.union(*sets.values())),
        "intersection_distinct_file_callee_hits": len(set.intersection(*sets.values())),
        "gcc13_only": sorted(map(list, sets["gcc13"] - sets["gcc15"])),
        "gcc15_only": sorted(map(list, sets["gcc15"] - sets["gcc13"])),
    }
    out.write_text(json.dumps(result, indent=1) + "\n")
    print(json.dumps({
        "files_checked": result["method"]["files_checked"],
        "gcc13": {k: result["compilers"]["gcc13"][k] for k in
                  ("diagnostic_rows", "distinct_file_callee_hits", "files_affected", "self_call_prefix_hits", "other_error_diagnostics")},
        "gcc15": {k: result["compilers"]["gcc15"][k] for k in
                  ("diagnostic_rows", "distinct_file_callee_hits", "files_affected", "self_call_prefix_hits", "other_error_diagnostics")},
        "comparison": {k: v for k, v in result["comparison"].items()
                       if not isinstance(v, list)},
    }, indent=1))


if __name__ == "__main__":
    main()
