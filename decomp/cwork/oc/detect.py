#!/usr/bin/env python3
# OC phase 2 (static leg): census of the NX exit-tail-call class over the
# whole in-C census. Static only; no dynamic runs.
# Method (mirrors decomp/cwork/nx/r2/disasm_cfg.py):
#   stock image = nx/r2/stock-unpacked.raw, CM4 segment via fota_pack
#   MODELS['865'] bounds, flash base 0x081CA000 (sha256 cc95be57...).
# Per in-C record (ledger c_conversion form C-semantic/C-byte):
#   Capstone-disassemble the ledger span, split blocks on leaders
#   (entry, in-span branch targets, post-branch fallthroughs), and take
#   EXIT TAIL BRANCHES = a block whose terminal insn is an unconditional
#   b/bal with an out-of-span immediate target, or a bx <reg!=lr>.
#   Classify each target:
#     (b) TRIVIAL constant loader: body is <=5 insns of mov/movw/movt/
#         ldr-literal writing r0 only, ending bx lr (checked FIRST: a
#         loader may live inside another record's span, cf. 0x0828ca10).
#     (d) target outside the flash CM4 image, or unresolved bx reg
#         (RAM/ROM veneer shape).
#     (a) REAL CALLEE: target is a ledger record start whose body has a
#         prologue push or >8 bytes with calls/stores/returns of its own.
#     (c) MID-FUNCTION: target strictly inside another record's span.
#     UNKNOWN otherwise (never silently clean).
#   C-twin check: twin source = ledger c_conversion.source if a .c in
#   tree, else src/app/<bank>/app_fn_<addr>.c, else git-history recovery
#   (fn_diff_test.recover_c_source route, cached under /tmp/oc2-csrc).
#   Comments are stripped; the twin "calls" the target if the target's
#   8-hex-digit address appears as a token, or the target's registry
#   symbol / clean_name appears as a word.
# AFFECTED = >=1 exit of class a/c/d whose target the twin never calls.
import csv, json, re, subprocess, sys
from bisect import bisect_right
from pathlib import Path

DECOMP = Path(__file__).resolve().parent.parent.parent
REPO = DECOMP.parent
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_GRP_JUMP  # noqa: E402
from capstone.arm import ARM_OP_IMM, ARM_OP_REG  # noqa: E402

BASE = 0x081CA000
raw = (DECOMP / "cwork/nx/r2/stock-unpacked.raw").read_bytes()
_b = fp.MODELS["865"]["bounds"]
CM4 = raw[_b[1]:_b[2]]
END = BASE + len(CM4)
import hashlib  # noqa: E402
assert hashlib.sha256(CM4).hexdigest().startswith("cc95be57"), "stock CM4 mismatch"

L = json.loads((DECOMP / "ledger.json").read_text())
REG = json.loads((DECOMP / "cleanup/name-registry.json").read_text()).get("entries", {})
FAILED = set()
with open(DECOMP / "cwork/nx/nx-master-account.csv") as f:
    for row in csv.DictReader(f):
        if row["class"] == "FAILED":
            FAILED.add(row["record"].lower())

POP = {a: v for a, v in L.items()
       if (v.get("c_conversion") or {}).get("form") in ("C-semantic", "C-byte")}
spans = sorted((int(a, 16) & ~1, (int(a, 16) & ~1) + (v.get("size") or 0), a)
               for a, v in L.items() if v.get("size"))
starts = [s for s, _, _ in spans]

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.detail = True
BR_AFTER = {"b", "bal", "bx", "bl", "blx", "cbz", "cbnz", "tbb", "tbh",
            "pop", "ldmia", "bne", "beq", "bcs", "bcc", "bmi", "bpl",
            "bvs", "bvc", "bhi", "bls", "bge", "blt", "bgt", "ble"}
COND_B = {"bne", "beq", "bcs", "bcc", "bmi", "bpl", "bvs", "bvc",
          "bhi", "bls", "bge", "blt", "bgt", "ble"}


def mn(ins):
    return ins.mnemonic.split('.')[0]


def disasm(addr, size):
    return list(md.disasm(CM4[addr - BASE: addr - BASE + size], addr))


def containing(addr):
    i = bisect_right(starts, addr) - 1
    while i >= 0 and spans[i][0] >= addr - 0x10000:
        s, e, a = spans[i]
        if s <= addr < e:
            return a, s, e
        if e <= addr and s < addr - 0x10000:
            break
        i -= 1
    return None


def is_trivial_loader(t):
    """Body at t: <=5 insns, only constant materialisation into r0,
    terminated by bx lr. Returns True/False."""
    if not (BASE <= t < END):
        return False
    insns = disasm(t, 16)
    n = 0
    for ins in insns:
        n += 1
        if n > 5:
            return False
        m = mn(ins)
        if m == "bx" and ins.op_str.strip() == "lr":
            return n >= 2  # at least one materialising insn + bx lr
        if m in ("mov", "movs", "movw", "movt"):
            if not ins.op_str.strip().startswith("r0"):
                return False
            continue
        if m == "ldr":
            # ldr r0, [pc, #imm] only
            if not re.match(r"r0,\s*\[pc", ins.op_str.strip()):
                return False
            continue
        return False
    return False


def is_real_callee(t, size):
    insns = disasm(t, min(size, 64))
    if not insns:
        return False
    if mn(insns[0]) in ("push", "stmdb", "vpush"):
        return True
    body = insns[:24]
    has_call = any(mn(i) in ("bl", "blx") for i in body)
    has_store = any(mn(i).startswith(("str", "stm")) for i in body)
    has_ret = any(mn(i) == "bx" or (mn(i) == "pop" and "pc" in i.op_str)
                  for i in body)
    return size > 8 and (has_call or has_store) and has_ret or (size > 8 and has_call)


def classify(t, src_start, src_end):
    if t is None:
        return "UNKNOWN", "bx reg target unresolved: indirect through memory/table, runtime-decided (NX residue shape); not counted affected"
    if not (BASE <= t < END):
        return "d", "target outside flash CM4 image"
    if is_trivial_loader(t):
        return "b", "trivial constant loader body"
    c = containing(t)
    if c is None:
        # ledger gap: some real functions in flash have no ledger record
        i = bisect_right(starts, t)
        gap_end = spans[i][0] if i < len(spans) else END
        if is_real_callee(t, min(gap_end - t, 512)):
            return "a", "target in ledger gap; body is a real function (prologue/calls)"
        return "UNKNOWN", "target in no ledger span and body not a real-callee shape"
    ca, cs, ce = c
    if t == cs:
        sz = L[ca].get("size") or 0
        if is_real_callee(t, sz):
            return "a", f"record start {ca}, real body"
        # not a real function body: if a larger span also contains t,
        # it is a mid-function block of that span (cf. NX F6 0x081de118)
        for s2, e2, a2 in spans:
            if s2 < t < e2 and a2 != ca:
                return "c", f"inside span of {a2} ({s2:#x}-{e2:#x}); own record {ca} has no real-callee body"
        if sz <= 32:
            for bi in disasm(t, sz):
                if mn(bi) in ("b", "bal"):
                    for op in bi.operands:
                        if op.type == ARM_OP_IMM:
                            bt = op.imm & ~1
                            c2 = containing(bt)
                            if c2 and c2[0] != ca:
                                return "c", (f"continuation block: body branches back "
                                             f"into {c2[0]} at {bt:#x} (cf. NX F6 shape)")
        return "UNKNOWN", f"record start {ca} but body neither loader nor real-callee shape"
    if cs < t < ce:
        return "c", f"inside span of {ca} ({cs:#x}-{ce:#x})"
    return "UNKNOWN", "unclassified"


def find_exits(addr, size):
    """-> (exits, cond_out_count) exits: list of dicts."""
    start, end = addr, addr + size
    insns = disasm(start, size)
    if insns:
        dec_end = insns[-1].address + insns[-1].size
        if dec_end < end:
            end = dec_end  # ledger size spans a data/literal tail (NX R2 note)
    leaders = {start}
    for ins in insns:
        m = mn(ins)
        if m in BR_AFTER or ins.group(CS_GRP_JUMP):
            for op in ins.operands:
                if op.type == ARM_OP_IMM:
                    t = op.imm & ~1
                    if start <= t < end:
                        leaders.add(t)
            nxt = ins.address + ins.size
            if start <= nxt < end:
                leaders.add(nxt)
    blocks = sorted(leaders)
    bins_of = {}
    for bi, bs in enumerate(blocks):
        be = blocks[bi + 1] if bi + 1 < len(blocks) else end
        bins_of[bs] = [i for i in insns if bs <= i.address < be]
    # reachability from entry over in-span edges; TBB/TBH records keep
    # all blocks (table targets are not statically enumerable)
    has_tbb = any(mn(i) in ("tbb", "tbh") for i in insns)
    reach = set()
    if has_tbb:
        reach = set(blocks)
    else:
        stack = [start]
        blkset = set(blocks)
        while stack:
            bs = stack.pop()
            if bs in reach or bs not in blkset:
                continue
            reach.add(bs)
            bins = bins_of.get(bs) or []
            if not bins:
                continue
            term = bins[-1]
            m = mn(term)
            nxt = term.address + term.size
            if m not in ("b", "bal", "bx"):
                if nxt in blkset:
                    stack.append(nxt)
            if m in ("b", "bal", "bx") or m in COND_B or m in ("cbz", "cbnz", "bl", "blx"):
                for op in term.operands:
                    if op.type == ARM_OP_IMM:
                        t = op.imm & ~1
                        if t in blkset:
                            stack.append(t)
    exits, cond_out = [], 0
    for bi, bs in enumerate(blocks):
        if bs not in reach:
            continue
        bins = bins_of[bs]
        if not bins:
            continue
        term = bins[-1]
        m = mn(term)
        if m in COND_B:
            for op in term.operands:
                if op.type == ARM_OP_IMM and not (start <= (op.imm & ~1) < end):
                    cond_out += 1
            continue
        if m in ("b", "bal"):
            tgt = None
            for op in term.operands:
                if op.type == ARM_OP_IMM:
                    tgt = op.imm & ~1
            if tgt is not None and not (start <= tgt < end):
                cls, note = classify(tgt, start, end)
                exits.append(dict(site=term.address, kind=m, target=tgt,
                                  cls=cls, note=note,
                                  pop_lr=any(mn(i) == "pop" and "lr" in i.op_str
                                             for i in bins)))
        elif m == "bx":
            reg = term.op_str.strip()
            if reg != "lr":
                # track literal loads and mov copies over the whole span
                vals = {}
                for i in insns:
                    if i.address >= term.address:
                        break
                    imn = mn(i)
                    parts = [x.strip() for x in i.op_str.split(",")]
                    dst = parts[0] if parts else ""
                    if imn == "pop":
                        for r in re.findall(r"r\d+|ip|lr", i.op_str):
                            vals.pop(r, None)
                        continue
                    if imn in ("cmp", "cmn", "tst", "teq", "str", "strb", "strh",
                               "strd", "stm", "stmia", "stmdb", "b", "bal", "bl",
                               "blx", "cbz", "cbnz", "nop", "it", "ite", "itt",
                               "ittt", "push", "svc", "bkpt", "cpsid", "cpsie",
                               "msr", "dsb", "isb", "dmb"):
                        continue
                    if imn == "ldr" and "[pc" in i.op_str:
                        mm = re.search(r"\[pc,\s*#(-?0x[0-9a-f]+|\d+)\]", i.op_str)
                        if mm:
                            imm = int(mm.group(1), 0)
                            la = ((i.address + 4) & ~3) + imm
                            if BASE <= la < END - 4:
                                vals[dst] = int.from_bytes(
                                    CM4[la - BASE: la - BASE + 4], "little") & ~1
                                continue
                        vals.pop(dst, None)
                    elif imn in ("mov", "movs") and len(parts) == 2 and not parts[1].startswith("#"):
                        if parts[1] in vals:
                            vals[dst] = vals[parts[1]]
                        else:
                            vals.pop(dst, None)
                    elif dst.startswith("r") or dst in ("ip", "lr", "sp"):
                        # any other instruction writing dst clobbers it
                        vals.pop(dst, None)
                tgt = vals.get(reg)
                cls, note = classify(tgt, start, end)
                exits.append(dict(site=term.address, kind=f"bx {reg}", target=tgt,
                                  cls=cls, note=note,
                                  pop_lr=any(mn(i) == "pop" and "lr" in i.op_str
                                             for i in bins)))
    return exits, cond_out


# ---------- C twin resolution ----------
CACHE = Path("/tmp/oc2-csrc")
CACHE.mkdir(exist_ok=True)


def git(*args):
    return subprocess.run(["git", "-C", str(REPO), *args],
                          capture_output=True, text=True)


def twin_text(addr, row):
    src = (row.get("c_conversion") or {}).get("source")
    if src and src.endswith(".c") and (DECOMP / src).exists():
        return (DECOMP / src).read_text(errors="replace"), src
    reg_src = (REG.get(f"0x{addr:08x}") or {}).get("source")
    if reg_src and reg_src.endswith(".c"):
        if (DECOMP / reg_src).exists():
            return (DECOMP / reg_src).read_text(errors="replace"), reg_src
        cache2 = CACHE / Path(reg_src).name
        if cache2.exists():
            return cache2.read_text(errors="replace"), f"git-history:{reg_src}"
        log = git("log", "--all", "--format=%H", "-1", "--", f"decomp/{reg_src}")
        rev = log.stdout.strip()
        if rev:
            show = git("show", f"{rev}:decomp/{reg_src}")
            if show.returncode != 0:
                show = git("show", f"{rev}^:decomp/{reg_src}")
            if show.returncode == 0 and show.stdout:
                cache2.write_text(show.stdout)
                return show.stdout, f"git-history:{reg_src}"
    bank = f"{addr >> 16:04x}"
    rel = f"src/app/{bank}/app_fn_{addr:08x}.c"
    if (DECOMP / rel).exists():
        return (DECOMP / rel).read_text(errors="replace"), rel
    cache = CACHE / f"app_fn_{addr:08x}.c"
    if cache.exists():
        return cache.read_text(errors="replace"), f"git-history:{rel}"
    log = git("log", "--all", "--format=%H", "-1", "--", f"decomp/{rel}")
    rev = log.stdout.strip()
    if rev:
        show = git("show", f"{rev}:decomp/{rel}")
        if show.returncode != 0:
            show = git("show", f"{rev}^:decomp/{rel}")
        if show.returncode == 0 and show.stdout:
            cache.write_text(show.stdout)
            return show.stdout, f"git-history:{rel}"
    return None, None


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", " ", text)
    return text


def twin_calls(text, target):
    if text is None or target is None:
        return False
    body = strip_comments(text)
    if re.search(rf"(?<![0-9a-f]){target:08x}(?![0-9a-f])", body):
        return True
    ent = REG.get(f"0x{target:08x}", {})
    for name in (ent.get("symbol"), ent.get("clean_name")):
        if name and re.search(rf"\b{re.escape(name)}\s*\(", body):
            return True
    nm = (L.get(f"0x{target:08x}") or {}).get("name")
    if nm and re.search(rf"\b{re.escape(nm)}\s*\(", body):
        return True
    return False


def main():
    cache_f = DECOMP / "cwork/oc/exits-cache.json"
    if cache_f.exists():
        exits_map = {a: v for a, v in json.loads(cache_f.read_text()).items()}
    else:
        exits_map = {}
        for a in sorted(POP):
            addr = int(a, 16) & ~1
            ex, co = find_exits(addr, POP[a].get("size") or 0)
            exits_map[a] = [ex, co]
        cache_f.write_text(json.dumps(exits_map))
    rows = []
    stats = dict(pop=len(POP), with_exits=0, affected=0, rendered_clean=0,
                 unknown_records=0, twin_missing=0)
    for a in sorted(POP):
        addr = int(a, 16) & ~1
        row = POP[a]
        size = row.get("size") or 0
        exits, cond_out = exits_map[a]
        for e in exits:
            if e["target"] is not None:
                e["target"] = int(e["target"])
        det = [e for e in exits if e["cls"] in ("a", "c", "d", "UNKNOWN")]
        twin = None
        twin_src = None
        if exits:
            twin, twin_src = twin_text(addr, row)
        parts = []
        affected = False
        any_acd = False
        all_acd_called = True
        has_unknown = False
        for e in exits:
            called = twin_calls(twin, e["target"]) if e["target"] is not None else False
            e["called"] = called
            tstr = f"{e['target']:#010x}" if e["target"] is not None else "unresolved"
            parts.append(f"{tstr}:{e['cls']}:{'called' if called else 'not-called'}"
                         f"@{e['site']:#x}/{e['kind']}")
            if e["cls"] in ("a", "c", "d"):
                any_acd = True
                if not called:
                    affected = True
                    all_acd_called = False
            elif e["cls"] == "UNKNOWN":
                has_unknown = True
                if not called:
                    all_acd_called = False
        notes = []
        if cond_out:
            notes.append(f"cond_out_branches={cond_out} (not counted as exits)")
        for e in exits:
            notes.append(f"{e['note']}")
        if exits and twin is None:
            notes.append("TWIN_NOT_FOUND")
            affected = False
            stats["twin_missing"] += 1
        if has_unknown:
            stats["unknown_records"] += 1
            notes.append("has UNKNOWN-class exit (not counted affected)")
        if exits:
            stats["with_exits"] += 1
        if affected:
            stats["affected"] += 1
        rendered = bool(exits) and any_acd and all_acd_called and not affected
        if rendered:
            stats["rendered_clean"] += 1
        rows.append(dict(
            address=a, in_nx_failed=a in FAILED, tail_exits=len(exits),
            exits="; ".join(parts),
            twin_calls_target=(any_acd and all_acd_called),
            affected=affected, twin_source=twin_src or "",
            detector_notes=" | ".join(dict.fromkeys(notes))))
    out = DECOMP / "cwork/oc/phase2-census.csv"
    with open(out, "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["address", "in_nx_failed", "tail_exits",
                                          "exits", "twin_calls_target", "affected",
                                          "twin_source", "detector_notes"])
        w.writeheader()
        w.writerows(rows)
    json.dump(stats, open(DECOMP / "cwork/oc/phase2-stats.json", "w"), indent=1)
    print(json.dumps(stats))
    # control set summary
    caught = [r["address"] for r in rows if r["in_nx_failed"] and r["affected"]]
    missed = [r["address"] for r in rows if r["in_nx_failed"] and not r["affected"]]
    print("NX FAILED in pop:", sum(1 for r in rows if r["in_nx_failed"]))
    print("caught (affected):", len(caught))
    print("not caught:", missed)


if __name__ == "__main__":
    main()
