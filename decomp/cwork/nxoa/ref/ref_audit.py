#!/usr/bin/env python3
"""NXOA-REF legs 1-3: independent reference audit + static exit-form census.

Own audit logic. Only reused library machinery (per brief): build_segment's
reference_site_index + thumb_branch_target. Everything else (classification,
cross-checks, exit census) is written for this audit.

Method notes
------------
Leg1/2 site index: reference_site_index does a linear Thumb decode from the
segment base plus aligned-word scan (target and target|1). Word sites whose
4 bytes overlap a thunk window are not branch sites; for the candidate-side
thunk-interior check, sites *located inside* any thunk window
(entry < site < entry+4) are excluded as decode artefacts of the B.W second
halfword, and word sites overlapping a window are excluded likewise.
Targets checked for thunk interior: entry+1, entry+2, entry+3 (strict
interior of the 4-byte window); entry+4 targets reported separately.

Leg3 exit census: Capstone linear disassembly of (a) the exact census span
(stock) and (b) the cave .text extent only (manifest 'text'; tier2 layout
text=120). An exit instruction is:
  return: bx lr / pop{...,pc} / pop.w{...,pc} / ldr pc,[sp],#imm / mov pc,*
  tail:   unconditional b/b.w (cc=AL) or bx <reg != lr> whose target lies
          outside the function's own extent. Conditional branches and
          in-extent branches (loops/joins) are not exits; bl/blx are calls.
Per stock tail exit (site,target) the port is classified:
  preserved          port has a tail exit to the same target
  divergent-tail     no tail to that target, but the port tail-calls a
                     target the stock record itself calls with bl
                     (tail-chain restructuring; NOT a plain return)
  return-substituted no port tail to that target and not divergent-tail;
                     the port's exits are plain returns (a bl to the
                     target, if any, is followed by a return path)
Record CONVICTION (per brief): any stock tail exit return-substituted.
"""
import json, sys
from pathlib import Path
sys.path.insert(0, "decomp/tools")
from build_segment import reference_site_index, thumb_branch_target
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_LITTLE_ENDIAN
from capstone.arm import ARM_CC_AL

BASE = 0x081CA000
OA = Path("decomp/cwork/oa")
OUT = Path("decomp/cwork/nxoa/ref")
stock = open("/home/hatch/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw",
             "rb").read()[688128:688128+1691648]
cand1 = (OA/"tier1/segment-tier1.bin").read_bytes()
cand2 = (OA/"tier2-probe/segment-probe.bin").read_bytes()
census = {f["address"]: f["size"] for f in
          json.loads(Path("decomp/census-s865.json").read_text())["functions"]}
census_addrs = sorted(census)
refc = json.loads((OA/"oa-refcensus.json").read_text())["records"]
man = {x["entry"]: x for x in json.loads((OA/"tier1/tier1-manifest.json").read_text())}
verd = [x for x in json.loads((OA/"tier1/verdicts.json").read_text()) if x.get("rescued")]
recs = []
for v in verd:
    m = man[v["entry"]]
    recs.append(dict(entry=int(v["entry"],16), cave=int(v["cave"],16),
                     span=m["census_span"], text=m["text"], need=m["need"],
                     cand=cand1, tier=1, baseline=v["baseline"]["comparable"]))
recs.append(dict(entry=0x082a13e4, cave=0x8367000, span=90, text=120, need=132,
                 cand=cand2, tier=2, baseline=30))
assert len(recs) == 48, len(recs)
hx = lambda a: f"0x{a:08x}"

# ---------- site indexes ----------
w_stock, b_stock = reference_site_index(stock, BASE)
def sites_of(w, b, t):
    return sorted(set(w.get(t, [])) | set(w.get(t | 1, [])) | set(b.get(t, [])))
def kind_of(w, b, t, s):
    ks = []
    if s in b.get(t, []): ks.append("branch")
    if s in w.get(t, []) or s in w.get(t | 1, []): ks.append("word")
    return "+".join(ks)
w_c1, b_c1 = reference_site_index(cand1, BASE)
w_c2, b_c2 = reference_site_index(cand2[:len(stock)], BASE)
cand_index = {1: (w_c1, b_c1), 2: (w_c2, b_c2)}
thunk_windows = [(r["entry"], r["entry"]+4) for r in recs]

# ---------- leg 3 helpers ----------
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_LITTLE_ENDIAN); md.detail = True
def exits(code, addr, lo, hi):
    """returns (tail_exits, return_exits, call_targets)"""
    tails, rets, calls = [], [], set()
    insns = list(md.disasm(code, addr))
    for idx, i in enumerate(insns):
        mn, ops = i.mnemonic, i.op_str
        if mn in ("bl", "blx") and i.operands and i.operands[0].type == 2:
            calls.add(i.operands[0].imm)
        is_ret = (mn == "bx" and ops.strip() == "lr") or \
                 (mn in ("pop", "pop.w") and "pc" in ops) or \
                 (mn == "ldr" and ops.startswith("pc,")) or \
                 (mn == "mov" and ops.startswith("pc,"))
        if is_ret:
            rets.append((i.address, f"{mn} {ops}"))
        is_tail = False; tgt = None
        if mn in ("b", "b.w") and i.cc == ARM_CC_AL and i.operands \
                and i.operands[0].type == 2:
            tgt = i.operands[0].imm; is_tail = not (lo <= tgt < hi)
        if mn == "bx" and ops.strip() not in ("lr",):
            is_tail = True; tgt = None
        if is_tail:
            # pop+branch evidence: an epilogue pop{...,lr} within prior 4 insns
            popbr = any(p.mnemonic in ("pop", "pop.w") and "lr" in p.op_str
                        for p in insns[max(0, idx-4):idx])
            tails.append(dict(site=i.address, target=tgt,
                              text=f"{mn} {ops}", pop_plus_branch=popbr))
    return tails, rets, calls

rows = []
convictions = []
for r in recs:
    e, span, cave = r["entry"], r["span"], r["cave"]
    lo, hi = e, e + span
    # ---- Leg 1: stock references into span ----
    targets = {}
    for t in range(lo, hi):
        if t == e + 1:
            continue  # word value entry|1 is the Thumb entry pointer, counted under entry
        ss = sites_of(w_stock, b_stock, t)
        if not ss: continue
        cls = "entry" if t == e else ("contained-entry" if t in census else "bare-interior")
        targets[t] = dict(cls=cls, sites=[dict(site=hx(s), kind=kind_of(w_stock, b_stock, t, s),
                                               outside=not (lo <= s < hi)) for s in ss])
    ext_bare = [dict(target=hx(t), site=s["site"], kind=s["kind"])
                for t, d in targets.items() if d["cls"] == "bare-interior"
                for s in d["sites"] if s["outside"]]
    victims = [t for t in targets if targets[t]["cls"] == "contained-entry"]
    # OA cross-check
    oa = refc.get(hx(e)) or refc.get(f"0x{e:x}")
    oa_entry = sorted(s["site"] for s in (oa or {}).get("entry_sites", []))
    my_entry = sorted(s["site"] for t, d in targets.items() if d["cls"] == "entry" for s in d["sites"])
    oa_bare = sorted((s["target"], s["site"]) for s in (oa or {}).get("bare_interior_sites", []))
    my_bare = sorted((hx(t), s["site"]) for t, d in targets.items() if d["cls"] == "bare-interior" for s in d["sites"])
    oa_vict = sorted((oa or {}).get("victim_sites", {}).keys())
    leg1 = dict(entry_sites_mine=my_entry, entry_sites_oa=oa_entry,
                entry_match=my_entry == oa_entry,
                bare_sites_match=my_bare == oa_bare,
                oa_bare_count=len(oa_bare), my_bare_count=len(my_bare),
                victims=[hx(v) for v in victims], oa_victims=oa_vict,
                external_bare_interior=ext_bare,
                oa_eligible=(oa or {}).get("eligible"),
                oa_span=(oa or {}).get("span"),
                targets={hx(t): d for t, d in targets.items()})
    # ---- Leg 2: candidate side ----
    cand = r["cand"]; w_c, b_c = cand_index[r["tier"]]
    seg = cand[:len(stock)] if r["tier"] == 2 else cand
    changed = [off for off in range(span) if seg[e-BASE+off] != stock[e-BASE+off]]
    changed_outside_first4 = [c for c in changed if c >= 4]
    # thunk decode on candidate halfwords
    import struct
    hws = struct.unpack(f"<{len(seg)//2}H", seg[:len(seg)//2*2])
    thunk_tgt = thumb_branch_target(hws, (e-BASE)//2, BASE)
    # entry sites preserved?
    stock_entry_sites = set(sites_of(w_stock, b_stock, e))
    cand_entry_sites = set(sites_of(w_c, b_c, e))
    # thunk interior targets in candidate, excluding in-window sites
    interior_hits = []
    for t in (e+1, e+2, e+3):
        cand_sites = sites_of(w_c, b_c, t)
        if t == e + 1:
            cand_sites = [s for s in cand_sites if s in b_c.get(t, [])]  # branch only; word entry|1 = entry ptr
        for s in cand_sites:
            in_window = any(a <= s < b_ for a, b_ in thunk_windows)
            overlap_word = s in w_c.get(t, []) + w_c.get(t | 1, []) and \
                any(a-3 <= s < b_ for a, b_ in thunk_windows)
            if not in_window and not overlap_word:
                interior_hits.append(dict(target=hx(t), site=hx(s)))
    entry4_sites = [hx(s) for s in sites_of(w_c, b_c, e+4)
                    if not any(a <= s < b_ for a, b_ in thunk_windows)]
    leg2 = dict(changed_offsets_in_span=changed,
                changed_outside_first4=changed_outside_first4,
                thunk_target=hx(thunk_tgt) if thunk_tgt is not None else None,
                thunk_target_is_cave=(thunk_tgt == cave),
                entry_sites_stock=sorted(hx(s) for s in stock_entry_sites),
                entry_sites_candidate=sorted(hx(s) for s in cand_entry_sites),
                entry_sites_preserved=stock_entry_sites <= cand_entry_sites,
                entry_sites_only_stock=sorted(hx(s) for s in stock_entry_sites - cand_entry_sites),
                entry_sites_only_candidate=sorted(hx(s) for s in cand_entry_sites - stock_entry_sites),
                thunk_interior_hits=interior_hits,
                entry_plus4_sites=entry4_sites)
    # ---- Leg 3: exit census ----
    s_tails, s_rets, s_calls = exits(stock[e-BASE:e-BASE+span], e, lo, hi)
    c_lo, c_hi = cave, cave + r["text"]
    c_tails, c_rets, c_calls = exits(cand[cave-BASE:cave-BASE+r["text"]], cave, c_lo, c_hi)
    c_tail_tgts = {t["target"] for t in c_tails if t["target"] is not None}
    per_exit = []
    unclaimed_divergent = sorted(c_tail_tgts & s_calls)
    for t in s_tails:
        if t["target"] in c_tail_tgts:
            cls = "preserved"
        elif unclaimed_divergent:
            cls = "divergent-tail"; unclaimed_divergent.pop(0)
        else:
            cls = "return-substituted"
        per_exit.append(dict(site=hx(t["site"]),
                             target=hx(t["target"]) if t["target"] is not None else None,
                             text=t["text"], pop_plus_branch=t["pop_plus_branch"],
                             port_class=cls,
                             port_bl_to_target=(t["target"] in c_calls)))
    conv = [p for p in per_exit if p["port_class"] == "return-substituted"]
    leg3 = dict(stock_tail_exits=per_exit,
                stock_return_exits=[hx(a) for a, _ in s_rets],
                stock_calls=sorted(hx(c) for c in s_calls),
                port_tail_exits=[dict(site=hx(t["site"]),
                                      target=hx(t["target"]) if t["target"] is not None else None,
                                      text=t["text"], pop_plus_branch=t["pop_plus_branch"])
                                 for t in c_tails],
                port_return_exits=[hx(a) for a, _ in c_rets],
                port_calls=sorted(hx(c) for c in c_calls),
                conviction=bool(conv))
    row = dict(entry=hx(e), cave=hx(cave), tier=r["tier"], span=span,
               text_len=r["text"], baseline_comparable=r["baseline"],
               leg1=leg1, leg2=leg2, leg3=leg3)
    rows.append(row)
    if conv:
        convictions.append(dict(entry=hx(e), cave=hx(cave), exits=conv))

account = dict(task="NXOA-REF legs 1-3", population=len(rows),
               stock_segment_sha256=__import__("hashlib").sha256(stock).hexdigest(),
               cand_tier1_sha256=__import__("hashlib").sha256(cand1).hexdigest(),
               cand_tier2_common_sha256=__import__("hashlib").sha256(cand2[:len(stock)]).hexdigest(),
               rows=rows,
               leg3_convictions=convictions,
               leg1_external_bare=[dict(entry=r["entry"], hits=r["leg1"]["external_bare_interior"])
                                   for r in rows if r["leg1"]["external_bare_interior"]],
               tail_exit_records=[r["entry"] for r in rows if r["leg3"]["stock_tail_exits"]])
(OUT/"ref-account.json").write_text(json.dumps(account, indent=1))
print("rows", len(rows))
print("leg1 entry_match all:", all(r["leg1"]["entry_match"] for r in rows))
print("leg1 bare_match all:", all(r["leg1"]["bare_sites_match"] for r in rows),
      [(r["entry"], r["leg1"]["oa_bare_count"], r["leg1"]["my_bare_count"]) for r in rows if not r["leg1"]["bare_sites_match"]])
print("leg1 external bare:", account["leg1_external_bare"])
print("leg2 changed_outside_first4:", [(r["entry"], r["leg2"]["changed_outside_first4"]) for r in rows if r["leg2"]["changed_outside_first4"]])
print("leg2 thunk ok:", all(r["leg2"]["thunk_target_is_cave"] for r in rows),
      [(r["entry"], r["leg2"]["thunk_target"]) for r in rows if not r["leg2"]["thunk_target_is_cave"]])
print("leg2 entry preserved:", [(r["entry"], r["leg2"]["entry_sites_only_stock"], r["leg2"]["entry_sites_only_candidate"]) for r in rows if not r["leg2"]["entry_sites_preserved"]])
print("leg2 interior hits:", [(r["entry"], r["leg2"]["thunk_interior_hits"]) for r in rows if r["leg2"]["thunk_interior_hits"]])
print("leg2 entry+4 sites:", [(r["entry"], r["leg2"]["entry_plus4_sites"]) for r in rows if r["leg2"]["entry_plus4_sites"]])
print("tail-exit records:", account["tail_exit_records"])
print("CONVICTIONS:", json.dumps(convictions, indent=1))
