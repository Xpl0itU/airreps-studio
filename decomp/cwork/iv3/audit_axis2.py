#!/usr/bin/env python3
"""Task IV3 rust-skills axis (Task JM): grade the audited population
against the adopted unsafe-rust-review standard as it applies to
firmware ports (RESULTS-JM 'What changes for running work'):

(a) every unsafe block's justification - helper name, scoped shape,
    or why-comment per idiom standard v2 section 5.6 - must survive
    the claim-vs-code (anti-gullibility) check: the stated invariant
    must be the one the code enforces.
(b) port-header claims classify: AXIOM / INVARIANT / LOCAL FACT
    (the review skill's vocabulary, firmware subset).

Mechanical grading, conservative: a block counts as justified when
it sits inside a documented #[inline(always)] helper (doc comment
present), is an FFI-call-only scoped block (justified by shape per
v2 section 5.1), or carries an adjacent comment. Anything else is
'unjustified_unsafe_block'. Header classification is by the
header's own evidence language: 'traced from the body' / statement-
by-statement transcription = LOCAL FACT claims; references to the
chain's frame model / adjudication = INVARIANT claims; anything
else = unclassified assertion.
"""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
IV3 = ROOT / "decomp/cwork/iv3"


def unsafe_spans(text):
    """(start,end) char spans of unsafe { } blocks, brace-matched
    (copied from audit.py so importing has no side effects)."""
    spans = []
    for m in re.finditer(r"unsafe\s*\{", text):
        i = text.index("{", m.start())
        depth = 0
        j = i
        while j < len(text):
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        spans.append((m.start(), j))
    return spans


def line_of(text, pos):
    return text.count("\n", 0, pos)


def blocks_of(text):
    lines = text.split("\n")
    out = []
    for s, e in unsafe_spans(text):
        ls, le = line_of(text, s), line_of(text, e)
        out.append((ls, le, "\n".join(lines[ls:le + 1])))
    return out, lines


def helper_doc_above(lines, fn_line):
    """True when a /// or //! doc comment or a // comment block sits
    within the 12 lines above fn_line (the helper's justification)."""
    for i in range(max(0, fn_line - 12), fn_line):
        if lines[i].strip().startswith("//"):
            return True
    return False


def grade(text):
    blocks, lines = blocks_of(text)
    # helper fn spans: name -> (start_line, end_line, documented)
    helpers = []
    for m in re.finditer(r"(?:pub\s+)?fn\s+(\w+)\s*\(", text):
        ls = line_of(text, m.start())
        helpers.append((m.group(1), ls, helper_doc_above(lines, ls)))
    unjust = []
    for ls, le, body in blocks:
        # inside a documented helper?
        inside = [h for h in helpers if h[1] <= ls]
        in_helper = None
        for name, hs, doc in inside:
            # crude: nearest preceding fn start
            in_helper = (name, doc)
        if in_helper and in_helper[1]:
            continue
        # FFI-call-only block: body (sans braces/comments) is one
        # ext_ call expression, optionally a let binding
        code = re.sub(r"//[^\n]*", "", body)
        code = re.sub(r"\bunsafe\b\s*\{", "", code).strip().rstrip("}").strip()
        code = re.sub(r"^let\s+(?:mut\s+)?\w+\s*=\s*", "", code)
        if re.fullmatch(r"ext_\w+\([^;]*\)\s*;?", code, re.S):
            continue
        # adjacent comment inside or directly above the block
        seg = lines[max(0, ls - 2):le + 1]
        if any(l.strip().startswith("//") for l in seg):
            continue
        unjust.append(ls + 1)
    # header claim classification
    head = text[: text.find("#![no_std]")] if "#![no_std]" in text else text[:2000]
    cls = []
    if re.search(r"traced from the body|statement by statement|transcribed", head):
        cls.append("LOCAL FACT")
    if re.search(r"chain's|frame model|adjudication|fw-opt", head):
        cls.append("INVARIANT")
    if re.search(r"Rust Reference|std docs|core::ptr.*contract", head):
        cls.append("AXIOM")
    return {
        "unsafe_blocks": len(blocks),
        "unjustified_blocks": unjust,
        "header_claim_classes": cls or ["unclassified"],
    }


def main():
    audit = json.loads((IV3 / "iv3-audit.json").read_text())
    out = {}
    for addr, meta in sorted(audit.items()):
        text = (ROOT / "decomp" / meta["source"]).read_text()
        out[addr] = grade(text)
    (IV3 / "iv3-axis2.json").write_text(json.dumps(out, indent=1, sort_keys=True) + "\n")
    n_unjust = sum(1 for v in out.values() if v["unjustified_blocks"])
    tot_unjust = sum(len(v["unjustified_blocks"]) for v in out.values())
    tot_blocks = sum(v["unsafe_blocks"] for v in out.values())
    from collections import Counter
    cc = Counter(tuple(v["header_claim_classes"]) for v in out.values())
    print(f"ports {len(out)} unsafe_blocks {tot_blocks} "
          f"unjustified {tot_unjust} in {n_unjust} ports")
    for k, v in cc.most_common():
        print("header classes", k, v)


if __name__ == "__main__":
    main()
