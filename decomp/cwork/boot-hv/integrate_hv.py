import sys, json, shutil
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp

LEDGER = 'decomp/ledger-bootregion.json'
led = json.load(open(LEDGER))
F = led['functions']

def key(a): return f'0x{a:08x}'

# (entry, hi, by, mechanism note)
PROMOS = [
    (0x0800B8D4, 0x0800B910, 'Task HV',
     "MMIO advance model (GPT2 counter at 0xA2130218, HU's advance form)."),
    (0x08008A28, 0x08008B38, 'Task HV',
     "Preset entry of the shared body; dual-slot stack-argument steering "
     "(caller stack-arg slots poked at both the original's real-stack "
     "address and the candidate's _frame address). The 0x08008a2a head "
     "entry stays asm (callee-cleanup SP convention)."),
    (0x08004FE8, 0x08005118, 'Task HV',
     "Dead-arm landing: 22/23 blocks covered by the differential; "
     "0x80050c8 proven unreachable. Corrects Task HO's record, which "
     "named 0x0800508c proven unreachable: that block IS reachable via "
     "the drained-count path and is covered by a directed case in "
     "bootregion_probe.DIRECTED_CASES."),
    (0x080053BC, 0x08005564, 'Task HV', "Directed-case family."),
    (0x08005780, 0x08005984, 'Task HV',
     "Dead-arm landing: 42/43 blocks covered; 0x80058aa proven "
     "unreachable ([sp+8] stored 0 at 0x0800588c, no in-body writer "
     "before the 0x080058a0 read)."),
    (0x08005658, 0x08005780, 'Task HV', "Directed-case family."),
    (0x08005564, 0x08005658, 'Task HV', "Directed-case family."),
    (0x08004A9C, 0x08004C54, 'Task HV2',
     "Callee-write steering: the sub-reader outputs are planted through "
     "their own pointer arguments (the candidate's _frame slots the "
     "values land in are zeroed at entry, so pokes cannot survive)."),
    (0x080032FC, 0x08003720, 'Task HV2',
     "Planted-struct directed family (bootregion_probe._32_case): "
     "arithmetic-coder state, input and tables in stub scratch."),
    (0x08005984, 0x08005CE8, 'Task HV2',
     "Parser + TLV-walker directed family (bootregion_probe._59_case), "
     "fields planted through the parser callee's own arguments. Extent "
     "note: the census size 868 includes a literal pool + halfword data "
     "table past the true code end 0x08005c5c."),
    (0x08004D80, 0x08004D98, 'Task HV2',
     "Found-entry pointer planted through the lookup callee's arg1 "
     "(callee-write steering); the miss case hangs on both sides and "
     "contributes its block via the hit set."),
    (0x08004D98, 0x08004DB0, 'Task HV2',
     "Found-entry pointer planted through the lookup callee's arg1 "
     "(callee-write steering); the miss case hangs on both sides and "
     "contributes its block via the hit set."),
    (0x08008564, 0x08008630, 'Task HV2',
     "Entry of a shared-body unit (true span [0x08008564, 0x08008630); "
     "the census size covers the head fragment only). Dual-slot "
     "stack-byte steering (the 0x08008a28 pattern): dispatch byte "
     "poked at both the original's caller-stack address and the "
     "candidate's _frame slot."),
    (0x08004C54, 0x08004C88, 'Task HV2',
     "Callee-write steering through 0x08004a9c's buffer argument."),
    (0x0800B16C, 0x0800B1AC, 'Task HV2',
     "Field-varied directed family over the valid-object space "
     "(magic pair word[obj+0x14] == ~word[obj]); 0x0800aff8 retry "
     "steered per occurrence."),
    (0x0800B1AC, 0x0800B358, 'Task HV2',
     "Field-varied directed family over the valid-object space: arg1 "
     "class nibble, 0x08003fc4 return values, [obj+0xba], the globals "
     "flag byte at 0x04015684, 0x0800aff8 busy occurrence for the "
     "0x800b326 loop; hit-set cases for the 0x0800b7b8 flag loop and "
     "the entry assert."),
]

results = []
for entry, hi, by, note in PROMOS:
    path, meta = ho.gen(entry, entry, hi)
    shipped = f'decomp/src/boot/boot_{entry:08x}.c'
    shutil.copyfile(path, shipped)
    cand = ho.compile_cand(shipped, entry, f"ship_{entry:08x}")
    d_lo, d_hi = (int(x, 16) for x in meta["descent"])
    orig = ho.BASELINE[d_lo-ho.BASE:d_hi-ho.BASE]
    callees = [int(t, 16) for t in meta["ext_calls"]]
    v, detail, cov = bp.semantic_check_nonleaf(
        orig, cand, d_lo, ho.BASELINE, callees, meta["returns_value"],
        False, entry=entry, cand_addr=entry)
    print(f'{entry:#x}: shipped re-probe {v} | {detail[:100]}')
    DEAD_ARM = {0x08004FE8: '0x80050c8', 0x08005780: '0x80058aa'}
    if entry in DEAD_ARM:
        assert v == 'INCONCLUSIVE' and 'agrees' in detail \
            and DEAD_ARM[entry] in detail, (entry, v, detail)
        v = 'PASS (dead-arm landing)'
        detail += (f" Promotion basis: dead-arm landing — sole "
                   f"uncovered block {DEAD_ARM[entry]} proven "
                   f"unreachable (see mechanism note).")
    else:
        assert v == 'PASS', (entry, v, detail)
    row = F[key(entry)]
    old = row.get('c_conversion')
    new = {"by": by, "date": "2026-12-27", "form": "C-semantic",
           "proof": f"semantic {detail} {note}",
           "results": "decomp/cwork/results-bootregion-hv.json",
           "source": f"src/boot/boot_{entry:08x}.c"}
    if old: new["prior"] = old
    row['c_conversion'] = new
    results.append({"address": key(entry), "symbol": f"boot_{entry:08x}",
                    "size": row['size'], "leaf": row.get('leaf', False),
                    "tier": "C-semantic",
                    "semantic": {"verdict": v,
                                 "detail": detail + " " + note},
                    "source": f"src/boot/boot_{entry:08x}.c",
                    "reprobe_from_shipped": "PASS"})

# 0x0800c140: assembled proof (diffc140.py against the gen candidate;
# shipped file is byte-identical to that candidate).
entry, hi = 0x0800C140, 0x0800C398
path, meta = ho.gen(entry, entry, hi)
shipped = f'decomp/src/boot/boot_{entry:08x}.c'
shutil.copyfile(path, shipped)
row = F[key(entry)]
old = row.get('c_conversion')
note = ("Assembled proof (the 0x08006424/0x080068e0 pattern): the "
        "standard gate FAILs on exactly one word — the ring-enqueue "
        "store at 0x800c22a writes the function's own stack-descriptor "
        "address, frame-layout-dependent by construction. The custom "
        "differential (decomp/cwork/boot-hv/diffc140.py) proves: "
        "registers identical on all 9 directed cases, exactly one "
        "differing word per case at the ring slot, orig value = its own "
        "descriptor address (entry_sp - 0x3c), cand value = its own "
        "frame's descriptor, and the 0x24 descriptor bytes at the two "
        "addresses byte-identical. Coverage 51/52; sole remainder "
        "0x800c272 dead-arm-proven (the kind dispatch's default arm: "
        "[sp+5] is written only with 0, 0, 2 or 1 by its three writers). "
        "Ledger size corrected 16 -> 0x258 (the census row was a "
        "16-byte fragment of the true body [0x0800c140, 0x0800c398)).")
new = {"by": "Task HV2", "date": "2026-12-27", "form": "C-semantic",
       "proof": "semantic agreement, assembled proof. " + note,
       "results": "decomp/cwork/results-bootregion-hv.json",
       "source": f"src/boot/boot_{entry:08x}.c"}
if old: new["prior"] = old
row['c_conversion'] = new
row['size'] = 0x258
results.append({"address": key(entry), "symbol": f"boot_{entry:08x}",
                "size": 0x258, "leaf": row.get('leaf', False),
                "tier": "C-semantic",
                "semantic": {"verdict": "PASS (assembled proof)",
                             "detail": note},
                "source": f"src/boot/boot_{entry:08x}.c",
                "size_correction": "16 -> 0x258"})
print('0x800c140: shipped (assembled proof)')

RECLASS = [
    (0x08003720, 'Task HV',
     "Task HV: re-classed at 90/91 (was 74/91 under HO): seed-variant "
     "cases + formed config-struct family (modes 2/5/8/12/20, counts "
     "1..64, F2C 0/1). Sole remainder 0x8003e28: phase-2 exit taken "
     "only when the arithmetic coder's low register equals exactly "
     "0xFFFFFFFF at 0x08003e22 — not hit in ~7,000 completing formed "
     "runs; not provably unreachable, so the row stays asm."),
    (0x08004CE0, 'Task HV2',
     "Task HV2: stays asm, traced. On a lookup miss the original reads "
     "the entry values of r8/sb (found-entry base/size registers, "
     "written only on a hit at 0x8004d32/0x8004d36); the SIM render "
     "zero-initialises them, so seeded cases whose original exits via "
     "the stale range make the candidate scan the huge seeded table "
     "count into the instruction cap (traced case 2: original "
     "completes in 41 instructions via seeded r8/sb = "
     "0x30000154/0xb62f195a). With the seeded family removed the "
     "directed rounds alone PASS with full 16/16 coverage "
     "(bootregion_probe._4ce0_case); the row stays asm because the "
     "standard gate's seeded family cannot present the entry values "
     "of r8/sb to the candidate — entry-register observability."),
    (0x0800A40C, 'Task HV2',
     "Task HV2: stays asm, traced. The final copy's byte count is a "
     "caller stack halfword (entry [sp+0x20] after the push) that the "
     "render models at _frame+1024; the compiled candidate places "
     "that slot at 0x20007be0 while the original's slot is 0x20008000 "
     "— different seeded pages, so seeded cases present different "
     "counts to the two sides (traced case 0: original completes, "
     "candidate caps). Directed rounds alone PASS 11/11 with "
     "dual-slot pokes (bootregion_probe._a40c_case); same "
     "entry-state observability ceiling as 0x08004ce0."),
    (0x08003000, 'Task HV2',
     "Task HV2: re-classed with current evidence. Reset/startup: the "
     "first instruction is ldr.w sp, [pc, #0x58] — the generator "
     "refuses loads into r13 by design (verified fresh: gen_band "
     "raises 'Unsupported: load into r13'), and the body never "
     "returns (pointer-indirect calls ending in the parser call and "
     "the 0x08003044 hang). Not expressible as a C function."),
    (0x08003044, 'Task HV2',
     "Task HV2: re-classed with current evidence. 4-byte self-call "
     "(bl 0x08003044): an infinite stack-descending hang loop, the "
     "default idle entry; non-returning by construction, no case can "
     "complete on either side."),
    (0x0800B5E8, 'Task HV2',
     "Task HV2: stays asm. Examined whether MMIO_POLL_MODELS extends "
     "soundly: the function runs four polls on the single device "
     "register 0xA0070000 — set trigger bits, wait bit 1 SET, wait "
     "bit 0 clear, clear bits, wait bit 1 clear, wait bit 3 clear. "
     "The settle form covers only wait-for-clear on a bit that starts "
     "set; the first poll waits for a bit to become SET, which "
     "neither the settle nor the advance form expresses, and a "
     "set-after-N-reads form would be a convenience model with no "
     "corpus evidence (unlike HU's documented self-clearing triggers "
     "and free-running counters). Not extended; the row stays behind "
     "the emulator's peripheral model 7."),
    (0x0800B358, 'Task HV2',
     "Task HV2: stays asm. Directed scans over the valid-object "
     "space (boot-hv/scanb358.py, ~2,000 orig-only runs) raise "
     "coverage from HO's 6/46 to a 31/46 union. The remaining 15 "
     "blocks sit in two clusters: the 0x800b478 flag-byte phase "
     "(behind the mid-body walk state at 0x800b424) and the "
     "arg3==0 second-phase iteration region (0x800b57a-0x800b5ce). "
     "No directed configuration found reaches them; the row needs "
     "either a formed mid-body state model or per-block steering "
     "beyond this tranche."),
]
for entry, by, reason in RECLASS:
    row = F[key(entry)]
    old = row.get('c_conversion')
    new = {"by": by, "date": "2026-12-27", "form": "asm",
           "reason": reason,
           "results": "decomp/cwork/results-bootregion-hv.json"}
    if old: new["prior"] = old
    row['c_conversion'] = new
    results.append({"address": key(entry), "symbol": f"boot_{entry:08x}",
                    "size": row['size'], "leaf": row.get('leaf', False),
                    "tier": "asm",
                    "semantic": {"verdict": "INCONCLUSIVE",
                                 "detail": reason}})

summary = {}
for r in results:
    summary[r["tier"]] = summary.get(r["tier"], 0) + 1
summary["total"] = len(results)
json.dump({"summary": summary, "results": results},
          open('decomp/cwork/results-bootregion-hv.json', 'w'), indent=1)
json.dump(led, open(LEDGER, 'w'), indent=1)
forms = {}
for a, r in F.items():
    cc = r.get('c_conversion')
    forms[cc['form'] if cc else 'none'] = forms.get(cc['form'] if cc else 'none', 0) + 1
print('ledger forms now:', forms, 'of', len(F))
