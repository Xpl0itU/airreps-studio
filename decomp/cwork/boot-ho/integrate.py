import json
from pathlib import Path
DATE = '2026-12-27'
RES = 'decomp/cwork/results-bootregion-ho.json'
ledp = Path('decomp/ledger-bootregion.json')
led = json.loads(ledp.read_text())
L = led['functions']
final = json.load(open('decomp/cwork/boot-ho/run-final.json'))
built = json.load(open('decomp/cwork/boot-ho/built.json'))

UNION_NOTE = {
 '0x0800b8c0': " Coverage is over the union body: this entry's own "
   "differential agrees on all 105 cases; the blocks outside its "
   "reachable set from this entry (0x800b866, 0x800b86e, 0x800b87a, "
   "0x800b87e, 0x800b8ae) are proven unreachable from it (it enters "
   "the shared body only by the tail branch at 0x0800b8ca with "
   "r0 == 0x36 fixed, so the r0 > 0xd0 arms cannot be taken) and "
   "are covered by the head entry 0x0800b84c's proof (15/15 blocks).",
}
SF_NOTE = (" Coverage is over the union body of the shared extent "
  "[0x08005e64, 0x080061d0): this entry's differential agrees on "
  "all cases; the uncovered blocks are the double-precision arms "
  "of the shared body (0x8005fce, 0x8005ff4, 0x8005ffc, 0x8006000, "
  "0x800601e, 0x8006036), covered by the head entry 0x08005e64's "
  "Task CN proof (full block coverage 41/41) and unreachable from "
  "this entry under its entry-state invariants (r1 == 0 at the "
  "shared-body join for the single-precision entries; the preset "
  "exponent base in r4 for the 0x8005ff4 chain).")
MEMBERS = {
 '0x080031b0': '0x080031a0', '0x08004a44': '0x08004a3e',
 '0x080084b6': '0x080084b4', '0x0800ac72': '0x0800ac70',
 '0x0800b6be': '0x0800b6bc', '0x0800b84e': '0x0800b84c',
 '0x0800ba4e': '0x0800ba4c',
}
results = []
def promote(key, proof, source):
    e = L[key]
    e['tier'] = 'C-semantic'
    e['c_conversion'] = {'by': 'Task HO', 'date': DATE,
                        'form': 'C-semantic', 'proof': proof,
                        'results': RES, 'source': source}
    results.append({'address': key, 'symbol': e['name'],
                    'size': e['size'], 'leaf': e['leaf'],
                    'tier': 'C-semantic',
                    'semantic': {'verdict': 'PASS', 'detail': proof,
                                 'candidate': 'gcc13@-Os',
                                 'source': source}})
ROW_OF_ENTRY = {
 '0x08006694': '0x08006692', '0x0800669c': '0x08006692',
 '0x080066a0': '0x08006692', '0x080067e0': '0x080067e0',
 '0x08006800': '0x080067e0', '0x08006808': '0x080067e0',
 '0x08006824': '0x080067e0', '0x0800682c': '0x080067e0',
}
row_proofs = {}
for key, info in final.items():
    if key == '0x08003216':
        continue
    row = ROW_OF_ENTRY.get(key, key)
    unit = info['source']
    proof = 'semantic PASS (gcc13@-Os, call-stubbing runner): ' + info['detail']
    if key in UNION_NOTE:
        proof += UNION_NOTE[key]
    if key in ('0x080060dc', '0x080060e6', '0x08006106', '0x08006152',
               '0x0800616c', '0x0800617c'):
        proof = ('semantic differential agreement (gcc13@-Os, '
                 'call-stubbing runner): ' + info['detail'] + SF_NOTE)
    row_proofs.setdefault(row, []).append((key, proof, unit))
for row, parts in row_proofs.items():
    if len(parts) == 1 and parts[0][0] == row:
        promote(row, parts[0][1], parts[0][2])
    else:
        joined = ' | '.join(f"entry {k}: {p}" for k, p, _ in parts)
        if row == '0x080067e0':
            joined += (" | block 0x08006818 is a continuation of the "
                       "0x08006800/0x08006808 routines (fall-through "
                       "from 0x08006810 with r3 preset by the body), "
                       "covered by their proofs; as a putative entry "
                       "it diverges on entry-r3 bits, confirming it "
                       "is not callable.")
        promote(row, joined, parts[0][2])
if False:
    pass
for key, info in {}.items():
    unit = info['source']
    proof = 'semantic PASS (gcc13@-Os, call-stubbing runner): ' + info['detail']
    if key in UNION_NOTE:
        proof += UNION_NOTE[key]
    if key in ('0x080060dc', '0x080060e6', '0x08006106', '0x08006152',
               '0x0800616c', '0x0800617c'):
        proof = ('semantic differential agreement (gcc13@-Os, '
                 'call-stubbing runner): ' + info['detail'] + SF_NOTE)
    promote(key, proof, unit)
for key, head in MEMBERS.items():
    h = final[head]
    proof = (f"member of the shared-body unit proven at head "
             f"{head} (Task HO): the unit proof covers this row's "
             f"blocks (unit span proof: {h['detail']})")
    promote(key, proof, h['source'])
# 0x080031fc: second routine appended to HN's record
e = L['0x080031fc']
cc = e['c_conversion']
cc['proof'] += (" Task HO: the extent's second routine (entry "
  "0x08003216, counter accumulate over the struct at 0x04015000 "
  "+0x168) proven as an entry of the parent extent: semantic PASS "
  "(gcc13@-Os, call-stubbing runner): 104 seeded cases (0 "
  "skipped), full block coverage 1/1; its C source is appended to "
  "boot_080031fc.c in this tranche. The 0x08003214 bx lr is a "
  "2-byte return stub between the two routines, not an entry.")
cc['results'] = RES
results.append({'address': '0x080031fc', 'symbol': e['name'],
                'size': e['size'], 'leaf': e['leaf'],
                'tier': 'C-semantic',
                'semantic': {'verdict': 'PASS',
                             'detail': 'second routine 0x08003216 proven by Task HO (see RESULTS-HO)',
                             'candidate': 'gcc13@-Os',
                             'source': 'src/boot/boot_080031fc.c'}})
ledp.write_text(json.dumps(led, indent=1))
json.dump({'promoted': len(results)}, open('/tmp/promoted.json', 'w'))
print('promoted rows:', len(results))
from collections import Counter
print(Counter((v.get('c_conversion') or {}).get('form', 'none') for v in L.values()))
