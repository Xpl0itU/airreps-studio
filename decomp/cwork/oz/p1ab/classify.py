import json
from pathlib import Path
OUT = Path.home()/"workspace/airreps/oz-wt/decomp/cwork/oz/p1ab"
CLS = {
 "0x081f7560": {"class": "C defect (shared C-twin + Rust vs stock; tail-class signature)",
   "evidence": "In-place standing AND recipe gates FAIL identically (comparable 1, failures 34, first case all-zero r0 differs) - relocation and recipe excluded. fn_diff joint_fail a=34/35, b=61/62: C leg fails the same cases vs stock, so the Rust port mirrors a C-twin defect. Worklist tail_exits=7.",
   "first_failing_case": "case all-zero: r0 differs (gate fail_detail, identical in-place and relocated)"},
 "0x081d7460": {"class": "C defect (shared C-twin + Rust vs stock)",
   "evidence": "In-place standing AND recipe gates FAIL identically (comparable 0, failures 35, first case all-zero r0 differs) - relocation and recipe excluded. fn_diff joint_fail a=35/35, b=62/62: C leg fails every comparable case vs stock identically.",
   "first_failing_case": "case all-zero: r0 differs (gate fail_detail, identical in-place and relocated)"},
 "0x081ec024": {"class": "testability (comparable shortfall vs stale ledger baseline; no failures)",
   "evidence": "Relocated and in-place gates agree exactly: comparable 29, failures 0, blocks 8/8, verdict C-semantic, under both standing and recipe builds. Ledger baseline 35 comparable is not reproduced by the current chain for this record in any geometry; fn_diff corpus a also comparable 29, IDENTICAL, joint_fail 0. No divergent case exists.",
   "first_failing_case": "none - 0 failures; shortfall is 6 cases non-comparable (35 baseline -> 29) in gate and fn_diff corpus a alike"},
 "0x081d7d6e": {"class": "testability (artefact span: trivial entry inside a 1402 B census span)",
   "evidence": "Candidate blob 2 B (return_first_arg trivial entry; worklist coverage_class ARTEFACT, recipe size 6 B) against census span 1402 B. Gate verdict no-comparable (0 comparable, 0 failures); fn_diff UNTESTABLE, 0 comparable in corpora a+b. No case could form, so no port behaviour was contradicted.",
   "first_failing_case": "none - no comparable case formed (gate no-comparable; fn_diff UNTESTABLE)"},
}
for addr, c in CLS.items():
    p = OUT/f"account-{addr[2:]}.json"; a = json.load(open(p)); a["classification"] = c; json.dump(a, open(p, "w"), indent=1)
    print("classified", addr)
