import sys, json, collections
sys.path.insert(0, '/home/hatch/workspace/airreps/oc-p1a-wt/decomp/cwork/tools')
import fn_diff_test as fd

reg = fd.registry(); led = fd.ledger()
out = {}
for a in [int(x, 16) for x in sys.argv[1:]]:
    rec = fd.resolve_record(a, reg, led)
    entry = {}
    res = fd.adjudicate(a, rec['size'], rec['c_src'], rec['build'])
    entry['C'] = {'comparable': res['comparable'],
                  'blocks': f"{res['blocks_covered']}/{res['blocks_total']}",
                  'statuses': dict(collections.Counter(c['status'] for c in res['cases']))}
    if rec.get('rs_src'):
        if fd.RS is None:
            fd.RS = fd._load_rs_driver()
        fd.RS.RS_ENTRY_SYMBOL = rec.get('rs_symbol')
        fd.ft.compile_candidate = fd.RS.rs_compile_candidate
        fd.gi_formed.compile_candidate = fd.RS.rs_compile_candidate
        try:
            res_r = fd.adjudicate(a, rec['size'], rec['rs_src'], rec['build'])
        finally:
            fd.ft.compile_candidate = fd.ORIG_COMPILE
            fd.gi_formed.compile_candidate = fd.ORIG_COMPILE
        entry['R'] = {'comparable': res_r['comparable'],
                      'blocks': f"{res_r['blocks_covered']}/{res_r['blocks_total']}",
                      'statuses': dict(collections.Counter(c['status'] for c in res_r['cases']))}
    out[f"0x{a:08x}"] = entry
    print(f"0x{a:08x}", json.dumps(entry), flush=True)
json.dump(out, open('/home/hatch/workspace/airreps/oc-p1a-wt/decomp/cwork/oc/p1a/blocks.json', 'w'), indent=1)
