#!/usr/bin/env python3
"""me_ratio — LB-analyse recount from two capture files.

Replicates lb_run.analyse's counting exactly: per-case
dicts by key (repeated keys must agree), intersection of
the C-leg and RS-leg key sets, original-count and
per-case status equality across legs asserted and
counted, instruction sums over the intersection.
All counts are EMULATOR numbers (Unicorn/ae2run).

Usage: me_ratio.py <c-capture.json> <rs-capture.json>
"""
import json
import sys


def by_key(cap):
    out = {}
    for e in cap:
        if e["o_insns"] is not None and e["c_insns"] is not None:
            prev = out.get(e["key"])
            assert prev is None or (
                prev["o_insns"] == e["o_insns"]
                and prev["c_insns"] == e["c_insns"]), \
                f"case {e['key']} repeats with different counts"
            out[e["key"]] = e
    return out


def main():
    ck = by_key(json.loads(open(sys.argv[1]).read()))
    rk = by_key(json.loads(open(sys.argv[2]).read()))
    inter = sorted(set(ck) & set(rk))
    o_bad = [k for k in inter
             if ck[k]["o_insns"] != rk[k]["o_insns"]]
    s_bad = [k for k in inter
             if (ck[k]["status"], ck[k]["detail"])
             != (rk[k]["status"], rk[k]["detail"])]
    c_tot = sum(ck[k]["c_insns"] for k in inter)
    r_tot = sum(rk[k]["c_insns"] for k in inter)
    print(json.dumps({
        "cases_c_leg": len(ck), "cases_rs_leg": len(rk),
        "cases_intersection": len(inter),
        "orig_insns": sum(ck[k]["o_insns"] for k in inter),
        "c_insns": c_tot, "rs_insns": r_tot,
        "ratio": round(r_tot / c_tot, 4) if c_tot else None,
        "orig_mismatch_cases": len(o_bad),
        "status_mismatch_cases": len(s_bad),
    }, indent=1))


if __name__ == "__main__":
    main()
