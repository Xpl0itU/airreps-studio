#!/usr/bin/env python3
"""compare.py — field-by-field diff of the TS parity record
(parity-drives.ts output) against the Rust binary's `drives`
output for the same assumption specs. Exit 0 iff every field of
every record matches, digests included.

Usage: compare.py <ts.json> <rust-default.json> <rust-off.json>
       <rust-variant.json>
"""
import json
import sys


def flatten(obj, prefix=""):
    out = {}
    if isinstance(obj, dict):
        for k, v in obj.items():
            out.update(flatten(v, f"{prefix}.{k}" if prefix else k))
    else:
        out[prefix] = obj
    return out


def main() -> int:
    ts = json.load(open(sys.argv[1]))
    pairs = [
        ("default", sys.argv[2]),
        ("off", sys.argv[3]),
        ("variant", sys.argv[4]),
    ]
    bad = 0
    total = 0
    for name, path in pairs:
        rust = json.load(open(path))
        a = flatten(ts[name])
        b = flatten(rust)
        keys = sorted(set(a) | set(b))
        for k in keys:
            total += 1
            if a.get(k) != b.get(k):
                bad += 1
                print(f"MISMATCH [{name}] {k}: TS={a.get(k)!r} Rust={b.get(k)!r}")
    print(f"compare: {total - bad}/{total} fields equal across 3 records")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
