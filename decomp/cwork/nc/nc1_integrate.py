#!/usr/bin/env python3
"""Task NC Stage 1 integration: merge adjudication-nc1a/nc1b payloads into
decomp/ledger.json (c_conversion only), stage PROMOTE sources into
decomp/src/app/<page>/, with the standing guards:
- never overwrite a dissolved row
- a STAY never overwrites a C row (form kept; proof refresh only)
- record-diff after merge must be exactly the payload rows
Usage: nc1_integrate.py [--apply]   (default is dry-run: compose + print)
"""
import json, os, sys, copy

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
ROOT = os.path.normpath(ROOT)  # decomp/
LEDGER = os.path.join(ROOT, "ledger.json")
DATE = "2026-12-29"
WT = {
    "NC1-A": "/home/hatch/workspace/airreps/nc1a-wt",
    "NC1B": "/home/hatch/workspace/airreps/nc1b-wt",
    "MAIN": "/home/hatch/workspace/airreps/fork-rewrite",
    "NC": "/home/hatch/workspace/airreps/nc-wt",
}
BATCHES = [
    ("adjudication-nc1a.json", "Task NC1-A", "NC1-A"),
    ("adjudication-nc1b.json", "Task NC1B", "NC1B"),
]

def find_candidate(task_key, probe_source):
    order = [task_key, "NC", "MAIN"]
    for k in order:
        p = os.path.join(WT[k], "decomp", probe_source)
        if os.path.exists(p):
            return p
    return None

def header_for(addr, label, row):
    f = row["formed"]
    upper = addr.upper().replace("0X", "0x")
    lines = []
    lines.append("/*")
    lines.append(f" * app_fn_{addr[2:]} -- S865 stock function at {upper}.")
    lines.append(" *")
    lines.append(f" * C conversion ({label}, {DATE}) -- promoted to C-semantic")
    lines.append(" * under the no-assembly rule. Acceptance is behavioural")
    lines.append(" * equivalence on the emulator differential runner, NOT byte")
    lines.append(" * identity.")
    lines.append(f" * Proof (ae2_probe VMA runner via the wired ae2run daemon,")
    lines.append(f" * formed-input cases, fresh {label} run, {DATE}):")
    lines.append(f" * {f['comparable']} formed cases completed on the original and")
    lines.append(" * compared identical on the candidate, zero failures. Block")
    lines.append(f" * coverage {f['blocks_covered']}/{f['blocks_total']} (full).")
    lines.append(" * Formed-input generation (tools/ft_formed.py +")
    lines.append(" * tools/gi_formed.py, Task GU configuration: frame")
    lines.append(" * relativization, joint steering depth 12 / budget 48, GI")
    lines.append(" * extensions, firmware build fixes).")
    lines.append(f" * Joint steering drew {f.get('joint_tries', 0)} case(s); steering drew {f.get('steering_tries', 0)} case(s).")
    lines.append(f" * Candidate: {row['probe_source']} (gen_band sim backend),")
    lines.append(f" * build {row.get('probe_semantic_build', 'gcc13@-Os')}; source of record")
    lines.append(f" * for the proof is cwork/{row['probe_source']}.")
    if addr in ("0x081d0004", "0x081d003c", "0x081d00fc"):
        lines.append(" * Note: the Task FV extended divergence was proven a")
        lines.append(" * compare-environment artefact of the Ghidra candidate")
        lines.append(" * (self-referential pool deref overlaid by its own blob);")
        lines.append(" * this sim candidate passes the full gate (RESULTS-NC1B \u00a72).")
    if addr == "0x0825dc38":
        lines.append(" * Note: the Task GC candidate-nontermination does not")
        lines.append(" * reproduce on the current chain; the candidate returns")
        lines.append(" * on every comparable case (RESULTS-NC1B).")
    lines.append(" */")
    return "\n".join(lines) + "\n"

def main():
    apply = "--apply" in sys.argv
    raw = open(LEDGER, "rb").read()
    led = json.loads(raw)
    # round-trip check (standing serialization: indent=1, no trailing NL)
    rt = json.dumps(led, indent=1).encode()
    assert rt == raw.rstrip(b"\n") or rt + b"" == raw, "ledger round-trip mismatch"
    print("round-trip: OK" if rt == raw else "round-trip: OK modulo trailing bytes", file=sys.stderr)
    before = copy.deepcopy(led)
    changed = []
    staged = []
    for fname, label, tkey in BATCHES:
        payload = json.load(open(os.path.join(ROOT, "cwork", fname)))
        for addr, row in payload.items():
            cur = led[addr]["c_conversion"]
            assert cur.get("form") != "dissolved", f"dissolved guard: {addr}"
            verdict = str(row.get("verdict", ""))
            if "PROMOTE" in verdict:
                assert not str(cur.get("form", "")).startswith("C-"), f"already C: {addr}"
                cand_path = find_candidate(tkey, row["probe_source"])
                assert cand_path, f"candidate missing for {addr}: {row['probe_source']}"
                body = open(cand_path).read()
                page = addr[2:6]
                rel = f"src/app/{page}/app_fn_{addr[2:]}.c"
                staged.append((addr, rel, header_for(addr, label, row) + body))
                led[addr]["c_conversion"] = {
                    "by": label,
                    "date": DATE,
                    "form": "C-semantic",
                    "proof": verdict,
                    "source": rel,
                }
            else:
                assert not str(cur.get("form", "")).startswith("C-"), f"STAY over C row: {addr}"
                if verdict.startswith("STAY"):
                    reason = verdict
                elif row.get("nc1b_standing"):
                    reason = row["nc1b_standing"] + f" — refreshed (Task NC1B, {DATE}): " + \
                        f"{row['formed']['comparable']} comparable, coverage {row['formed']['blocks_covered']}/{row['formed']['blocks_total']}"
                else:
                    f = row["formed"]
                    reason = (f"STAY asm: coverage-partial (formed chain, {label}) \u2014 "
                              f"{f['comparable']} comparable cases, zero failures, coverage "
                              f"{f['blocks_covered']}/{f['blocks_total']}")
                led[addr]["c_conversion"] = {
                    "by": label,
                    "date": DATE,
                    "form": "asm",
                    "reason": reason,
                }
            changed.append(addr)
    # record-diff: exactly the payload rows, c_conversion only
    diff = [a for a in led if led[a] != before[a]]
    assert sorted(diff) == sorted(changed), (set(diff) ^ set(changed))
    for a in diff:
        x = dict(before[a]); y = dict(led[a])
        x.pop("c_conversion"); y.pop("c_conversion")
        assert x == y, f"non-c_conversion change in {a}"
    print(f"record-diff: exactly {len(diff)} rows, c_conversion only")
    inc_before = sum(1 for r in before.values() if str((r.get('c_conversion') or {}).get('form','')).startswith('C-'))
    inc_after = sum(1 for r in led.values() if str((r.get('c_conversion') or {}).get('form','')).startswith('C-'))
    print(f"in-C (all rows): {inc_before} -> {inc_after}")
    for addr, rel, content in staged:
        print("STAGE", rel, len(content), "bytes")
    if apply:
        for addr, rel, content in staged:
            p = os.path.join(ROOT, rel)
            os.makedirs(os.path.dirname(p), exist_ok=True)
            assert not os.path.exists(p), f"staged file exists: {rel}"
            open(p, "w").write(content)
        open(LEDGER, "w").write(json.dumps(led, indent=1))
        print("APPLIED")
    else:
        print("dry-run only")

if __name__ == "__main__":
    main()
