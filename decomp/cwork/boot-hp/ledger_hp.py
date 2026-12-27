import json, copy
P = 'decomp/ledger-bootregion.json'
led = json.load(open(P))
fns = led['functions']

def set_row(addr, form, text_key, text, source=None):
    f = fns[addr]
    old = f.get('c_conversion')
    new = {"by": "Task HP", "date": "2026-12-27", "form": form,
           text_key: text, "results": "decomp/cwork/RESULTS-HP.md"}
    if source: new["source"] = source
    if old: new["prior"] = old
    f['c_conversion'] = new
    f['tier'] = "C-semantic" if form == "C-semantic" else f.get('tier')
    if form == "C-semantic":
        f['tier'] = "C-semantic"

set_row('0x080061d0', 'C-semantic', 'proof',
    "semantic PASS (gcc13@-Os, call-stubbing runner): 207 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 103 plan(s)); full block coverage 15/15; frame-private stack bytes differed in 207 case(s) (not gated, band model). Task HP: HO's r0 divergence is convicted as two tooling defects, both fixed — the gen_band umlal/smlal/umaal render dropped the low word's carry into the high word (unparenthesised accumulator), and the stub runner executed the candidate's own bytes at an in-span callee address instead of abstracting the call. The underflow/overflow arms are covered by the directed double-pattern family added to bootregion_probe.py (DIRECTED_CASES[0x080061D0]).",
    source="src/boot/boot_080061d0.c")
set_row('0x08006424', 'C-semantic', 'proof',
    "semantic differential agreement (gcc13@-Os, call-stubbing runner) under the entry model recorded here: identity family 104 cases compared — the only divergences (cases 14 and 82) are mechanically attributed to the entry value of r5, which the original reads after the stubbed call to 0x08006592 (sub.w r4, r4, r5 at 0x08006444 feeds the exponent test at 0x08006542 whose bhi arm restarts the body); re-running each diverging case with entry r5 at the candidate model's 0 restores agreement, the full r5-zeroed family agrees 104/104, the directed family (103 cases, r4-r12 zero) agrees, the steered family (224 runs, r5 zeroed) agrees; full block coverage 20/20 over the union of runs. The dependence is an artefact of the identity-stub abstraction: 0x08006592 never returns to the call site in real execution (all its exits go to shared tails or the shared pop exits), so the post-call block is unreachable outside the abstraction, and the candidate's entry model fixes callee-saved locals at 0. HO's raw r0 divergence (orig 0xFE59ABBE / cand 0x00000000 on the first seeded case) is separately convicted as the stub runner's in-span callee execution, fixed in bootregion_probe.py (see RESULTS-HP item 1).",
    source="src/boot/boot_08006424.c")
set_row('0x080068b0', 'C-semantic', 'proof',
    "semantic PASS (gcc13@-Os, call-stubbing runner): 104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 5/5; frame-private stack bytes differed in 104 case(s) (not gated, band model). The 64-bit division wrapper: zero-divisor arms return the -1 pair through the shared exit at 0x08006ba4; the main arm sets up the remainder slot and calls 0x080068e0 (abstracted). HO's INCONCLUSIVE does not reproduce with the descent capped at the census extent end 0x08006ba8.",
    source="src/boot/boot_080068b0.c")
set_row('0x080063ac', 'asm', 'reason',
    "Task HP: re-classed, stays asm. Frame-consuming tail entry of the 0x080061d0 unit: it has no prologue of its own; its exits are the caller's shared pop {r4, r5, r6, pc} sites or the shared tail's bx lr at 0x080063aa. Standalone entry under the AAPCS compare: r0 agrees on every compared case; the compared-state divergences are exactly the callee-saved r5/r6 residues the original leaves on the bx lr exit (a computed value, e.g. 0xfffffff4, where a compiled candidate restores its entry value), and in 56 of 104 seeded cases the standalone-entered original does not return at all (it pops a caller frame that does not exist). Not an AAPCS entry; the residue is the firmware's real behaviour at the shared-tail exit and is not reproducible by a compiled C candidate for this entry. Its blocks are differentially covered inside the 0x080061d0 unit proof (promoted this tranche).")
set_row('0x08006592', 'asm', 'reason',
    "Task HP: re-classed, stays asm. Frame-consuming tail entry of the 0x08006424 unit, same class as 0x080063ac: no prologue of its own; exits are the caller's shared pop sites or shared-tail branches; standalone entry diverges only on callee-saved r5/r6 residue at exit (e.g. 0x1f4 / 0xfffffff2) with r0 agreeing on every compared case, and the standalone-entered original does not return in 56 of 104 seeded cases. Its first instruction clobbers r5 (and.w r5, ip, r3, lsr #20) and it never returns to its call site at 0x08006440 — every exit goes to a shared tail or a pop exit — which is also the fact the 0x08006424 entry-model proof rests on. Not an AAPCS entry; stays asm.")
set_row('0x08006ba8', 'asm', 'reason',
    "Task HP: stays asm; CN's baseline corrected and the remainder classed per cluster. With the sysram state pages zeroed by entry pokes (0x04015000/0x04016000 pages + the one-time-init flag byte at 0x0401664C), all 104 seeded cases complete and agree (unpoked, only 20 of 104 complete — the rest hang in state-dependent polls); block coverage 91/401, plus the 0x08006eba peripheral-config block under b84c->0 steering (92/401) and isolated blocks under an a40c output-byte sweep. The remaining ~309 blocks sit behind the routine's service-dispatch loop-carried state: the registry walk at 0x08007362-0x080073a0 scans 0x30-byte {key, subkey, fnptr} entries and calls through the planted pointer (blx r6 at 0x08007390), with a mailbox poll at 0x0800737e the seeded state never satisfies; the handler clusters ([0x800761c, 35], [0x8007830, 63], [0x8007bcc, 11], [0x8007cbc, 10], [0x8007d72, 15], [0x8007eac, 21], [0x800801e, 113]) are reachable only over multiple dispatch iterations with session state carried in the sysram structs, and the decompressor arms behind the a40c callee's output state. Those input shapes are formable in principle (plant registry entries with real in-extent handler addresses via pokes, then steer successive dispatch rounds) but need a per-entry derivation of the registry layout and session-state evolution that exceeds this tranche; CN's named abs_writes steering (absolute-address callee fill, 4 blocks in CN's accounting) is likewise still unbuilt. Recorded as the parser's open route in RESULTS-HP item 2.")
json.dump(led, open(P, 'w'), indent=1)
print("ledger updated")
for a in ('0x080061d0','0x08006424','0x080068b0','0x080063ac','0x08006592','0x08006ba8'):
    f = fns[a]
    print(a, f['c_conversion']['form'], f['tier'])
