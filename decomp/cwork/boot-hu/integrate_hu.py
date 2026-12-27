import json
from pathlib import Path
DATE = '2026-12-27'
RES = 'decomp/cwork/results-bootregion-hu.json'
ledp = Path('decomp/ledger-bootregion.json')
led = json.loads(ledp.read_text())
L = led['functions']

shipped = {r['address']: r for r in
           json.load(open('decomp/cwork/boot-hu/probe-hu-shipped.json'))['results']}

results = []
def promote(key, model_note):
    e = L[key]
    sem = shipped[key]['semantic']
    proof = ('semantic PASS (gcc13@-Os, call-stubbed runner): '
             + sem['detail'] + ' ' + model_note)
    e['tier'] = 'C-semantic'
    e['c_conversion'] = {'by': 'Task HU', 'date': DATE,
                         'form': 'C-semantic', 'proof': proof,
                         'results': RES,
                         'source': f"src/boot/boot_{key[2:]}.c"}
    results.append({'address': key, 'symbol': e['name'],
                    'size': e['size'], 'leaf': e['leaf'],
                    'tier': 'C-semantic',
                    'semantic': {'verdict': 'PASS', 'detail': proof,
                                 'candidate': 'gcc13@-Os',
                                 'coverage': sem.get('coverage'),
                                 'source': f"src/boot/boot_{key[2:]}.c"}})

promote('0x0800bb28',
        'Under the Task HU MMIO poll model declared for this record '
        '(bootregion_probe.MMIO_POLL_MODELS, per-record, default-off): '
        'the six polled registers 0xA2020250/254/258 (command) and '
        '0xA2020260/264/268 (status) read back with the field bits '
        '0/8/16/24 (mask 0x01010101) cleared from the third read of '
        'each address in a run — the self-clearing busy-bit contract '
        'the poll loops require (the function sets the bit, hardware '
        'clears it on completion; only the declared bits are ever '
        'touched, the function\u2019s own writes pass through). '
        'Candidate is the Task CN SIM render with the six polled '
        'registers\u2019 loads volatile-qualified: the unpatched render '
        'let gcc13 prove the poll loops cannot exit and emit b . at '
        '11 sites (verified by disassembly of the compiled candidate). '
        'Directed descriptor family for the entry gates is committed '
        'in bootregion_probe.DIRECTED_CASES (CN\u2019s family was never '
        'committed).')
promote('0x0800c008',
        'Under the Task HU MMIO poll model declared for this record '
        '(bootregion_probe.MMIO_POLL_MODELS, per-record, default-off): '
        'the GPT counter at 0xA2130418 advances by 0x100000 per read '
        'from its stored base, so the calibrated wait (elapsed = '
        'counter - start, exit when elapsed exceeds the f32-computed '
        'target ticks) terminates as on hardware; inputs whose target '
        'saturates to 0xFFFFFFFF do not return on hardware either (no '
        'u32 elapsed exceeds it) and are among the skipped cases '
        '(instruction cap). Candidate is the Task CN SIM render with '
        'the two counter loads volatile-qualified (the unpatched '
        'render compiled the wait loop to a b . spin) and '
        'u32_to_f32/s32_to_f32 marked always_inline (as plain statics '
        'gcc emitted them outside the extracted section and the '
        'candidate called one byte past its own image — invisible '
        'while the original never completed).')

e = L['0x080045e0']
e['c_conversion'] = {
    'by': 'Task HU', 'date': DATE, 'form': 'asm',
    'reason': (
        'Task HU: stays asm — evidence-walled, characterised in full. '
        'A printf-like formatter: walks a format string (stack varargs), '
        'and for a % specifier in [\'c\', \'x\'] dispatches at '
        '0x0800465c via ldr.w pc, [r2, r3, lsl #2] through a 22-entry '
        'table at 0x08004660 whose entries are Thumb addresses in '
        'SYSRAM: 0x0400164d (default, 13 specifiers), 0x040016b9 (d), '
        '0x040016d7 (o), 0x040016f9 (x), 0x04001715 (u), 0x040017c1 (p), '
        '0x040017dd (c), 0x040017eb (f), 0x0400187f (s). The sysram '
        'targets sit at a uniform delta of -0x7C030000 from this '
        'function\u2019s own flash-resident case arms (the \'d\' arm at '
        'flash 0x080046b8, \'c\' at 0x080047dc, \'s\' at 0x0800487e — '
        'spot-verified semantically), i.e. the sysram block is the '
        'same source linked a second time for sysram execution; its '
        'bytes are NOT a verbatim copy (its bl offsets would resolve '
        'to sysram-local helpers, e.g. the printer at 0x0400026c) and '
        'are not present in any capture this track holds. No '
        'instruction in flash phys [0, 0x14000) writes that sysram '
        'range as code (literal scan: the only references to the '
        'target addresses are the dispatch table itself; the build\u2019s '
        'declared extents contain no sysram code extent): the writer '
        'is the pre-boot sysram load (mask-ROM/preloader stage) that '
        'populates sysram before this region\u2019s code runs — that '
        'stage would have to run, or its image be supplied as '
        'evidence, before any dispatch case can be adjudicated. '
        'Under the current runner the wall is structural as well: '
        'the dispatch transfer leaves the span with LR holding the '
        'entry sentinel, which the stub runner\u2019s call-exit '
        'abstraction cannot distinguish from a return. Task CN\u2019s '
        'record (generator refuses load into r15) stands as the '
        'candidate-side statement of the same wall.'),
    'results': RES}
results.append({'address': '0x080045e0', 'symbol': e['name'],
                'size': e['size'], 'leaf': e['leaf'], 'tier': 'asm',
                'semantic': {'verdict': 'NOT RUN — evidence-walled',
                             'detail': e['c_conversion']['reason']}})

ledp.write_text(json.dumps(led, indent=1))
json.dump({'summary': {'C-semantic': 2, 'asm': 1, 'total': 3},
           'results': results},
          open('decomp/cwork/results-bootregion-hu.json', 'w'), indent=1)
from collections import Counter
c = Counter(v['c_conversion']['form'] for v in L.values()
            if isinstance(v.get('c_conversion'), dict))
print(c, 'total', len(L))
