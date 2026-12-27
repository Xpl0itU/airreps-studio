import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
r = ho.probe_unit([0x080061d0, 0x080063ac, 0x08006424, 0x08006592],
                  0x08005e64, 0x080065f4, lo=0x08005e64)
for e in r['entries']:
    cov = e.get('coverage') or {}
    print(e['entry'], e['verdict'], (e.get('detail') or '')[:200],
          'cov', cov.get('covered'), '/', cov.get('blocks'), flush=True)
json.dump(r, open('decomp/cwork/boot-hp/repro-fpcluster2.json','w'), indent=1)
