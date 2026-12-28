#!/usr/bin/env python3
"""Task LK regression tests — the registry renumbering
hazard (Task IT2 §3) and the ported-holder divergence
(Task LJ addendum), replayed against
gen_name_registry.assign_clean_names.

Pre-fix behaviour (documented, not re-run): the generator
derived every clean name from the current symbol set, so
when a symbol left its collision group — by migration to
its clean name, or by its holder being Rust-ported — the
group renumbered and a survivor inherited the departed
name (generation then failed on the duplicate, or, in the
LJ case, silently rewrote the survivor's registry entry).

Each test builds a synthetic population, assigns once
with no state (the names a first generation would write),
then applies the departure WITH that assignment as the
carried state and asserts the survivors' names are
unchanged. Run: python3 test_lk.py (exit 0 = all pass).
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "cleanup"))
import gen_name_registry as gen  # noqa: E402

FAILURES = []


def check(name, cond, detail=""):
    print(f"{'PASS' if cond else 'FAIL'} {name} {detail}")
    if not cond:
        FAILURES.append(name)


def population(specs):
    """specs: {symbol: (rows, subsystem, base)} ->
    (rows, sym_info) in the generator's shapes."""
    rows, sym_info = {}, {}
    for symbol, (addrs, sub, base) in specs.items():
        for a in addrs:
            rows[a] = {"symbol": symbol, "source": "x",
                       "subsystem": sub}
        sym_info[symbol] = {
            "base": base, "basis": "symbol",
            "defining_address": addrs[0], "rows": list(addrs)}
    return rows, sym_info


def assign(rows, sym_info, previous):
    _, conflicts, _ = gen.assign_clean_names(
        rows, sym_info, previous)
    assert not conflicts, conflicts
    return {a: sym_info[r["symbol"]]["clean_name"]
            for a, r in rows.items()}


def t1_member_migrates_numeric():
    """The lc_fn_3 pattern: B migrates to its clean name
    (its symbol becomes the name itself); C must not slide
    into B's name."""
    specs = {
        "word_copy_loop__08200001": (["0x08200001"], "app",
                                     "word_copy_loop"),
        "word_copy_loop__08200002": (["0x08200002"], "app",
                                     "word_copy_loop"),
        "word_copy_loop__08200003": (["0x08200003"], "app",
                                     "word_copy_loop"),
    }
    rows, sym_info = population(specs)
    first = assign(rows, sym_info, {})
    check("T1 first generation",
          first == {"0x08200001": "word_copy_loop",
                    "0x08200002": "word_copy_loop_2",
                    "0x08200003": "word_copy_loop_3"},
          str(first))
    # B migrates: its symbol IS its clean name now
    specs2 = dict(specs)
    del specs2["word_copy_loop__08200002"]
    specs2["word_copy_loop_2"] = (["0x08200002"], "app",
                                  "word_copy_loop_2")
    rows2, sym_info2 = population(specs2)
    second = assign(rows2, sym_info2, first)
    check("T1 survivors keep names after migration",
          second == first, str(second))


def t2_holder_ported():
    """The 0x0825ef5c pattern (Task LJ): the base-name
    holder is Rust-ported and drops out of the population
    (its source is rebuilt under a port the registry has
    not caught up with); the survivor must keep its _2 —
    pre-fix it was silently renumbered to the base."""
    specs = {
        "update_byte__08200001": (["0x08200001"], "app",
                                  "update_byte"),
        "update_byte__08200002": (["0x08200002"], "app",
                                  "update_byte"),
    }
    rows, sym_info = population(specs)
    first = assign(rows, sym_info, {})
    check("T2 first generation",
          first == {"0x08200001": "update_byte",
                    "0x08200002": "update_byte_2"}, str(first))
    specs2 = {"update_byte__08200002":
              (["0x08200002"], "app", "update_byte")}
    rows2, sym_info2 = population(specs2)
    second = assign(rows2, sym_info2, first)
    check("T2 survivor keeps _2 after holder leaves",
          second == {"0x08200002": "update_byte_2"},
          str(second))
    # and when the holder re-enters as a Rust port (same
    # symbol text, rust subsystem), it rejoins WITHOUT
    # taking the survivor's name or the carried base: the
    # base is occupied by nobody here — the survivor holds
    # _2, the holder's own carried name is the base, so it
    # lands back on it exactly.
    specs3 = dict(specs2)
    specs3["update_byte__08200001"] = (["0x08200001"],
                                       "rust", "update_byte")
    rows3, sym_info3 = population(specs3)
    third = assign(rows3, sym_info3, first)
    check("T2 holder rejoins on its carried name",
          third == first, str(third))


def t3_fresh_cannot_take_carried():
    """A fresh symbol whose family root equals a carried
    name is assigned around it, never onto it."""
    specs = {
        "store_byte__08200001": (["0x08200001"], "app",
                                 "store_byte"),
    }
    rows, sym_info = population(specs)
    first = assign(rows, sym_info, {})
    specs2 = dict(specs)
    specs2["store_byte__08200009"] = (["0x08200009"], "bt",
                                      "store_byte")
    rows2, sym_info2 = population(specs2)
    second = assign(rows2, sym_info2, first)
    check("T3 carried name survives a fresh arrival",
          second["0x08200001"] == "store_byte" and
          second["0x08200009"] != "store_byte" and
          second["0x08200009"].startswith("store_byte"),
          str(second))


def t4_idempotent():
    """Assigning twice (second run's state = first run's
    output) is a fixed point, labels included."""
    specs = {
        "scan_loop__08200001": (["0x08200001"], "app",
                                "scan_loop"),
        "scan_loop__08200002": (["0x08200002"], "app",
                                "scan_loop"),
        "scan_loop__08200003": (["0x08200003"], "bt",
                                "scan_loop"),
        "fn_08200004": (["0x08200004"], "app", None),
    }
    rows, sym_info = population(specs)
    first = assign(rows, sym_info, {})
    labels1 = {s: i["disambiguation"]
               for s, i in sym_info.items()}
    rows2, sym_info2 = population(specs)
    second = assign(rows2, sym_info2, first)
    labels2 = {s: i["disambiguation"]
               for s, i in sym_info2.items()}
    check("T4 regeneration is a fixed point",
          first == second and labels1 == labels2,
          f"{first} / {labels1} vs {second} / {labels2}")


def t5_genuine_rename_flows():
    """A record renamed to an unrelated descriptive name
    (new family) is NOT carried — naming progress still
    lands; its old group-mates keep their names."""
    specs = {
        "copy_block__08200001": (["0x08200001"], "app",
                                 "copy_block"),
        "copy_block__08200002": (["0x08200002"], "app",
                                 "copy_block"),
    }
    rows, sym_info = population(specs)
    first = assign(rows, sym_info, {})
    specs2 = dict(specs)
    del specs2["copy_block__08200001"]
    specs2["dma_copy_block__08200001"] = (
        ["0x08200001"], "app", "dma_copy_block")
    rows2, sym_info2 = population(specs2)
    second = assign(rows2, sym_info2, first)
    check("T5 genuine rename lands, group-mate keeps name",
          second == {"0x08200001": "dma_copy_block",
                     "0x08200002": "copy_block_2"},
          str(second))


if __name__ == "__main__":
    t1_member_migrates_numeric()
    t2_holder_ported()
    t3_fresh_cannot_take_carried()
    t4_idempotent()
    t5_genuine_rename_flows()
    print(f"{5 - len(FAILURES)}/5 groups pass"
          if not FAILURES else f"FAILURES: {FAILURES}")
    sys.exit(1 if FAILURES else 0)
