import json, sys
sys.path.insert(0, '.')
from measure import run_once
PX = "/home/hatch/workspace/airreps/px-scratch/ae2run-v2-px"
for addr in open('sweep-list.txt').read().split():
    if addr == '0x0834615c': continue
    r = run_once(PX, [addr, '--corpora', 'a'], __import__('pathlib').Path('.').resolve().parents[3] / 'decomp')
    print(json.dumps({'addr': addr, 'wall': round(r['wall'],2), 'daemon_cpu': r['daemon_cpu_total'], 'drv_u': round(r['driver_user'],2), 'drv_s': round(r['driver_sys'],2), 'tail': r['tail']}), flush=True)
