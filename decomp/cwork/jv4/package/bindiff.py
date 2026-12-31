import sys, json, hashlib
sys.path.insert(0, 'decomp/tools')
from pathlib import Path
import fota_pack as fp, nvdm_assemble as nv, rofs_build as rb

cfg = fp.MODELS['865']; bounds = cfg['bounds']; kv = fp.key_iv()
ship = Path('public/firmware/custom/V310.1.865.10_custom_fota.bin').read_bytes()
stock = (Path.home()/'workspace/airreps/firmware'/cfg['stock_pkg']).read_bytes()
assert fp.digest(stock).hex() == cfg['stock_sha']
raw, sraw = fp.unpack(ship, kv, bounds), fp.unpack(stock, kv, bounds)

def ranges(a, b):
    out, s = [], None
    for i in range(min(len(a), len(b))):
        if a[i] != b[i] and s is None: s = i
        elif a[i] == b[i] and s is not None: out.append((s, i)); s = None
    if s is not None: out.append((s, min(len(a), len(b))))
    return out

res = {'ship_sha256': hashlib.sha256(ship).hexdigest(), 'ship_bytes': len(ship)}
# header [0,0x1000) of the packages themselves
hr = ranges(stock[:0x1000], ship[:0x1000])
res['header'] = {'ranges': len(hr), 'bytes': sum(e-s for s, e in hr),
                 'spans': [[hex(s), e-s] for s, e in hr]}
names = ['DSP0', 'CM4', 'NVDM', 'ROFS']
report = json.load(open('decomp/build/segment/865-custom/report.json'))
base = fp.CM4_FLASH_BASE
declared = sorted((int(r['addr'], 16)-base, int(r['addr'], 16)-base+r['span'])
                  for r in report['change_set'])
merged = []
for a, b in declared:
    if merged and a <= merged[-1][1]: merged[-1][1] = max(merged[-1][1], b)
    else: merged.append([a, b])
for i, name in enumerate(names):
    seg, sseg = raw[bounds[i]:bounds[i+1]], sraw[bounds[i]:bounds[i+1]]
    rr = ranges(sseg, seg)
    entry = {'ranges': len(rr), 'bytes': sum(e-s for s, e in rr),
             'sha256': hashlib.sha256(seg).hexdigest(),
             'stock_sha256': hashlib.sha256(sseg).hexdigest()}
    if name == 'CM4':
        entry['ranges_outside_change_set'] = sum(
            1 for s, e in rr if not any(a <= s and e <= b for a, b in merged))
        entry['bytes_outside_change_set'] = sum(
            e-s for s, e in rr if not any(a <= s and e <= b for a, b in merged))
        by_class = {}
        for s, e in rr:
            cls = ('seam-range inside merged change set'
                   if any(a <= s and e <= b for a, b in merged)
                   else 'unattributed')
            for r in report['change_set']:
                a0 = int(r['addr'], 16)-base
                if a0 <= s and e <= a0+r['span']: cls = r['class']; break
            by_class[cls] = by_class.get(cls, 0) + (e-s)
        entry['diff_bytes_by_covering_class'] = by_class
    res[name] = entry
# NVDM records
sr, cr = nv.parse_records(sraw, bounds), nv.parse_records(raw, bounds)
changed = sorted(k.decode('ascii', 'replace') for k in set(sr) | set(cr)
                 if sr.get(k) != cr.get(k))
res['nvdm'] = {'records_stock': len(sr), 'records_custom': len(cr),
               'changed_records': changed,
               'fc06_value': cr[b'AB15\x00FC06\x00'].decode()}
# ROFS three-way: stock / ULTRA v1.7.0 / ours
prov = rb.adopted_provenance()
ub = fp.MODELS['865']['bounds']
uraw = fp.unpack((Path.home()/'workspace/airreps/firmware'/prov['adopted_from']['package']).read_bytes(), kv, ub)
def contents(r):
    return {name.decode(): c for _e, c in rb.rofs_entries(r[bounds[3]:bounds[4]])
            for _rid, name in [rb.entry_key(_e)]}
cc, sc, uc = contents(raw), contents(sraw), contents(uraw)
cls = {'stock_identical': 0, 'ultra_equal': 0, 'ours': 0}
for n, d in cc.items():
    if n in sc and d == sc[n]: cls['stock_identical'] += 1
    elif n in uc and d == uc[n]: cls['ultra_equal'] += 1
    else: cls['ours'] += 1
res['rofs'] = {'files': len(cc), 'classification': cls,
              'segment_sha256': res['ROFS']['sha256']}
print(json.dumps(res, indent=1))
Path('decomp/cwork/jv4/package/bindiff.json').write_text(json.dumps(res, indent=1))
