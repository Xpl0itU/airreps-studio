#!/usr/bin/env python3
"""Task IT pilot variant builder.

For each pilot record (pilot-pool.json), produce the migrated
source under cwork/it/variants/<addr>.<ext>:

  * the entry symbol is replaced by the registry clean name
    (whole-token, everywhere in the file, comments included);
  * every ext_<addr> callee token whose callee is named in the
    registry is replaced by the callee's clean name;
  * any remaining address-shaped token (ext_<hex>, _<8 hex>,
    fn_<hex>) is reported as a leftover for manual resolution --
    the build refuses to certify a variant with leftovers.

Nothing in src/ is touched here; variants are staged into the
tree only after the pilot gates pass.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REG = json.loads((DECOMP / "cleanup" / "name-registry.json").read_text())
POOL = json.loads((HERE / "pilot-pool.json").read_text())
OUT = HERE / "variants"
OUT.mkdir(exist_ok=True)

ADDRTOK = re.compile(r"_[0-9a-f]{8}\b")
EXTTOK = re.compile(r"ext_([0-9a-f]{8})")

# Documented per-file comment fixes: the only address-shaped
# tokens the mechanical pass cannot rewrite are provenance
# citations in header comments. Each replacement keeps the
# information (what the citation pointed at) without the
# address-shaped file name. The three Rust ports cite C twin
# paths that no longer exist on disk (the ports superseded
# them; the text survives in git history). The 0x0834312a
# header cites its Task CX candidate artefact in cwork,
# which is not a source identifier.
EXTRA_SUBS = {
    "0x081cf78c": [("`src/app/081c/app_fn_081cf78c.c`",
                    "the superseded C rewrite (see git history)")],
    "0x0835be7c": [("`src/app/0835/app_fn_0835be7c.c`",
                    "the superseded C rewrite (see git history)")],
    "0x08364062": [("`src/app/0836/app_fn_08364062.c`",
                    "the superseded C rewrite (see git history)")],
    "0x0834312a": [("candidate source: "
                    "decomp/cwork/residue2/fn_0834312a__0834312a.c.",
                    "candidate source: the Task CX residue2 "
                    "candidate for this address (cwork/residue2/).")],
}


def whole_token_sub(text, old, new):
    return re.sub(r"(?<![A-Za-z0-9_])" + re.escape(old) +
                  r"(?![A-Za-z0-9_])", new, text)


def main():
    report = {}
    bad = 0
    for addr, row in sorted(POOL.items()):
        src = (DECOMP / row["src"]).read_text()
        text = src
        text = whole_token_sub(text, row["symbol_base"],
                               row["symbol_var"])

        def ext_sub(m):
            ca = "0x" + m.group(1)
            ce = REG["entries"].get(ca)
            if ce is None or not ce["named"]:
                raise SystemExit(
                    f"{addr}: callee {ca} has no clean name; "
                    "record is not callee-closed")
            return ce["clean_name"]
        text = EXTTOK.sub(ext_sub, text)
        for old, new in EXTRA_SUBS.get(addr, []):
            if old not in text:
                raise SystemExit(f"{addr}: extra sub source "
                                 f"missing: {old!r}")
            text = text.replace(old, new)
        leftovers = sorted(set(ADDRTOK.findall(text)))
        ext_left = sorted(set(EXTTOK.findall(text)))
        ext = ".rs" if row["kind"] == "rs" else ".c"
        (OUT / f"{addr}{ext}").write_text(text)
        report[addr] = {"leftovers_underscore_hex": leftovers,
                        "leftovers_ext": ext_left,
                        "changed": text != src}
        if leftovers or ext_left:
            bad += 1
            print(f"{addr}: LEFTOVERS {leftovers} {ext_left}")
    (HERE / "variant-report.json").write_text(
        json.dumps(report, indent=1, sort_keys=True))
    print(f"variants written: {len(report)}; with leftovers: {bad}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
