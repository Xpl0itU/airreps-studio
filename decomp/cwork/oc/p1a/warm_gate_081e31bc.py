import sys, json, collections
sys.path.insert(0, '/home/hatch/workspace/airreps/oc-p1a-wt/decomp/cwork/tools')
import fn_diff_test as fd

reg = fd.registry(); led = fd.ledger()
addr = 0x081e31bc
rec = fd.resolve_record(addr, reg, led)
# Warm-up: the first adjudication of this record in a fresh
# daemon process absorbs spurious stock-leg faults on the
# ROM-veneer tail-exec (see diag-081e31bc-c2.log: trial 1
# 7 skips, trial 2 all pass). Run it and discard it.
warm = fd.adjudicate(addr, rec['size'], rec['c_src'], rec['build'])
print('warm-up C statuses:', dict(collections.Counter(c['status'] for c in warm['cases'])), flush=True)
out = fd.test_record(addr, reg, led, None, {'a', 'b'}, 160)
print(json.dumps(out, indent=1))
json.dump(out, open('/home/hatch/workspace/airreps/oc-p1a-wt/decomp/cwork/oc/p1a/gate-081e31bc-warmed.json', 'w'), indent=1)
