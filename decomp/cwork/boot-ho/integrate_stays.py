import json
from pathlib import Path
DATE = '2026-12-27'
RES = 'decomp/cwork/results-bootregion-ho.json'
ledp = Path('decomp/ledger-bootregion.json')
led = json.loads(ledp.read_text())
L = led['functions']
STAYS = {
 '0x080061d0': "FAIL (semantic divergence): r0 differs (orig 0x00000000, cand 0x00000056) on the wired cases; the generated candidate mistranslates this double-precision body (adc/rrx carry chains and the new umlal emission are the named suspects). Stays asm; the divergence is a candidate/generator defect class, not a candidate defect in the firmware.",
 '0x080063ac': "FAIL at first divergence on callee-saved r5 residue: the original leaves a computed value in r5 at exit (e.g. 0xfffffff4) where a compiled C candidate restores the entry value; r0 agrees on the sampled cases. Not reproducible by a compiled C candidate under the gated AAPCS compare (r4-r11 are compared). Stays asm.",
 '0x08006424': "FAIL (semantic divergence): r0 differs (orig 0xFE59ABBE, cand 0x00000000). Generated candidate mistranslates the carry-chain body (adc/sbc/rrx under wide IT blocks). Stays asm as a generator-defect stay.",
 '0x08006592': "FAIL at first divergence on callee-saved r5 residue (orig leaves shift-count residue, e.g. 0x1f4 / 0xfffffff2; r0 identical on every sampled case, e.g. 0x30000124). Same class as 0x080063ac. Stays asm.",
 '0x080068b0': "INCONCLUSIVE: candidate did not return where the original completed; the family shares its body with 0x080068e0, whose generated descent reaches 0x08006c90 (data bytes inside the out-of-scope parser extent 0x08006ba8). Adjudication deferred to the parser tranche, with which this family is grouped.",
 '0x080068e0': "Not adjudicable in this tranche: the generator's descent from this entry reaches 0x08006c90, undecodable data inside the out-of-scope parser extent 0x08006ba8; the entry's body is entangled with that extent. Deferred to the parser tranche.",
 '0x08003000': "Stays asm: reset/startup code — loads SP from a literal (ldr sp, [pc]), which the generator refuses by design (load into r13), and never returns (pointer-indirect calls ending in the 0x08003044 self-call hang). Non-returning by construction.",
 '0x08003044': "Stays asm: 6-byte self-call hang loop (bl 0x08003044) — the default idle/hang entry; non-returning by construction.",
 '0x08008bc4': "Stays asm: data extent, not code — the census extent contains undecodable bytes (0x08008bd4) and incoherent decode (a bogus wide branch to 0x07f1d758 at 0x08008bc6); the generator refuses it (undecodable at 0x08008bd4). Same class as the data-embedded pair 0x08008d3c / 0x08008e62.",
 '0x08008bc6': "Stays asm: second row of the same data extent as 0x08008bc4 (incoherent decode; generator refuses at 0x08008bd4).",
 '0x08008564': "INCONCLUSIVE (harness limit): differential agrees on all 104 seeded cases, coverage 5/9. The uncovered arms are gated on a caller-stack byte at entry sp+4 and on byte[0x04021d67]; a directed poke steers the original but cannot steer the candidate, whose stack reads come from its own frame model — the directed case then diverges (orig r0=0, cand r0=0xffffffff). A hand-written candidate taking the stack arguments as parameters is the named route; not attempted in this tranche.",
 '0x08008a28': "Stays asm: preset entry (sub sp, #8) of the 0x08008a2a shared body, whose exit path is the callee-cleanup epilogue classed unpromotable in pure C; the original faults on all synthetic inputs under the leaf runner (SP manipulation). Follows the 0x08008a2a verdict.",
 '0x08008c08': "Stays asm: data extent — undecodable byte sequence at 0x08008c18 inside the extent; generator refuses. Not adjudicable as code under the track's evidence rules.",
 '0x08008d3c': "Stays asm: data-embedded extent — undecodable at 0x08008d66 inside the extent; the descent wanders into the promoted 0x08008658 extent, i.e. the row's bytes are data with code-like fragments. Not adjudicable as code.",
 '0x08008e62': "Stays asm: data-embedded extent — undecodable at 0x08008e70; the descent dies after 7 instructions. Not adjudicable as code.",
 '0x08004a9c': "INCONCLUSIVE: differential agrees on all 112 cases, coverage 11/39 — a multi-routine extent (440 bytes) whose remaining arms need planted-table directed families per sub-routine. Deferred; the agreement evidence is recorded in results-bootregion-ho.json.",
 '0x08004c54': "INCONCLUSIVE (harness limit): differential agrees on all 112 cases, coverage 4/6. The uncovered arms need byte[sp+4] == 0x2f in a buffer the stubbed callee 0x08004a9c would fill; under the call-stubbing model neither side's callee writes it, and a poke cannot steer the candidate's frame model (same class as 0x08008564).",
 '0x08004ce0': "INCONCLUSIVE: candidate did not return where the original completed (calls the out-of-scope sysram dispatch 0x080045e0, stubbed symmetrically; the divergence is in completion behaviour under the stub model). Stays asm.",
 '0x080032fc': "INCONCLUSIVE: differential agrees on all 104 cases under the AAPCS compare, coverage 58/89. The leaf runner's case-0 r3 divergence was scratch residue only. The remaining 31 blocks are data-dependent arms of a 1060-byte body; deferred.",
 '0x08003720': "INCONCLUSIVE: differential agrees on all 104 cases under the AAPCS compare, coverage 74/91 (2078-byte body). Remaining arms deferred with the same class as 0x080032fc.",
 '0x080053bc': "INCONCLUSIVE: differential agrees on all 39 comparable cases, coverage 26/33. Multi-arm extent; deferred.",
 '0x08005564': "INCONCLUSIVE: differential agrees on all 104 cases, coverage 5/20 — multi-routine extent; per-entry family treatment deferred.",
 '0x08005658': "INCONCLUSIVE: differential agrees on all 104 cases, coverage 15/27 — multi-routine extent; deferred.",
 '0x08005780': "INCONCLUSIVE: differential agrees on all 128 cases, coverage 33/43 — multi-routine extent; deferred.",
 '0x08005984': "INCONCLUSIVE: differential agrees on all 112 cases, coverage 22/72 — multi-routine extent (868 bytes, several interior routines); deferred.",
 '0x08004d80': "INCONCLUSIVE: only 1 comparable case of 104 (the original faults / does not return on synthetic inputs; it is a table walker needing a planted table like its callee 0x08004c88's directed family). The one comparable case agreed.",
 '0x08004d98': "INCONCLUSIVE: only 1 comparable case of 104 (same class as 0x08004d80). The one comparable case agreed.",
 '0x08004fe8': "INCONCLUSIVE: differential agrees on all 107 cases, coverage 21/23. Block 0x0800508c is proven unreachable (entry r5 != 0 is established at 0x08005012 before the only path to it, and no instruction in between writes r5); block 0x080050c8 (count > 0xff arm) resisted the steering plans tried. Stays asm; the dead-arm invariant is recorded here for a future tranche.",
 '0x0800a40c': "INCONCLUSIVE: candidate did not return where the original completed (calls the out-of-scope busy-wait 0x0800b5e8, stubbed symmetrically). Stays asm.",
 '0x0800b8d4': "INCONCLUSIVE: 0 comparable cases of 104 — the original never returns on synthetic inputs (a poll loop over the 0x0800b8c0 gate reader, stubbed); poll-model class, grouped with the out-of-scope busy-wait family.",
 '0x0800c140': "INCONCLUSIVE: 0 comparable cases of 24 under the leaf runner — the original faults / does not return on synthetic inputs (timer-band function). Stays asm.",
 '0x0800b16c': "INCONCLUSIVE after the HO split: seeded inputs hang in the entry assert (word[obj] == ~word[obj+0x14] magic pair unsatisfied, 0 comparable); the directed valid-object family completes and agrees on 2 comparable cases but covers only the entry blocks of the 64-byte piece. Full adjudication needs a per-piece directed family over the callee-steering space; deferred.",
 '0x0800b1ac': "INCONCLUSIVE after the HO split: same magic-gate class as 0x0800b16c (2 comparable directed cases, agreement, entry-block coverage only over a 428-byte body). Deferred.",
 '0x0800b358': "INCONCLUSIVE after the HO split: same magic-gate class as 0x0800b16c (2 comparable directed cases, agreement, entry-block coverage only over a 656-byte VFP body). Deferred.",
}
for key, reason in STAYS.items():
    e = L[key]
    prev = e.get('c_conversion') or {}
    e['c_conversion'] = {'by': 'Task HO', 'date': DATE, 'form': 'asm',
                        'reason': 'Task HO: ' + reason,
                        'results': RES,
                        **({'prior': prev} if prev.get('by') not in (None, 'Task HO') else {})}
    e['tier'] = 'asm-bytes'
ledp.write_text(json.dumps(led, indent=1))
# results file: promotions read back from the ledger + stays
results = []
for key, e in L.items():
    cc = e.get('c_conversion') or {}
    if cc.get('by') == 'Task HO':
        if cc.get('form') == 'C-semantic':
            results.append({'address': key, 'symbol': e['name'],
                            'size': e['size'], 'leaf': e['leaf'],
                            'tier': 'C-semantic',
                            'semantic': {'verdict': 'PASS',
                                         'detail': cc['proof'],
                                         'candidate': 'gcc13@-Os',
                                         'source': cc['source']}})
        else:
            results.append({'address': key, 'symbol': e['name'],
                            'size': e['size'], 'leaf': e['leaf'],
                            'tier': 'asm',
                            'semantic': {'verdict': 'STAY',
                                         'detail': cc['reason'],
                                         'candidate': 'gcc13@-Os'}})
from collections import Counter
doc = {'summary': dict(Counter(r['tier'] for r in results)),
       'results': sorted(results, key=lambda r: r['address'])}
doc['summary']['total'] = len(results)
Path(RES).write_text(json.dumps(doc, indent=1))
print('results rows:', len(results), doc['summary'])
from collections import Counter as C
print(C((v.get('c_conversion') or {}).get('form', 'none') for v in L.values()))
