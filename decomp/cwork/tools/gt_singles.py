#!/usr/bin/env python3
"""gt_singles — run formed adjudication one record per process
invocation is the CALLER's job (timeout wrapper); this helper
runs the addresses listed in a JSON file sequentially in THIS
process and writes entries incrementally to the out file, so a
timeout kill loses at most the in-flight record."""
import json, sys, time
sys.path.insert(0, 'cwork/tools')
import gt_formed_run as g
from pathlib import Path
addrs = json.load(open(sys.argv[1]))
out_path = Path('cwork') / sys.argv[2]
done = json.loads(out_path.read_text()) if out_path.exists() else {}
ws = g.work_set(set(addrs))
img = g.ft.IMAGE.read_bytes()
for a in addrs:
    if a in done:
        continue
    rec = ws[a]
    t0 = time.time()
    try:
        res = g.gi_formed.adjudicate_sized(a, rec['prior'], img,
                                           g.MD, rec['size'])
        entry = {"address": a, "size": rec['size'],
                 "census_row": rec['census_row'],
                 "probe_source": rec['prior']['probe_source'],
                 "probe_semantic_build":
                     rec['prior']['probe_semantic_build'],
                 "verdict": g.verdict_of(res),
                 "comparable": res['comparable'],
                 "fail_detail": res['fail_detail'],
                 "blocks_total": res['blocks_total'],
                 "blocks_covered": res['blocks_covered'],
                 "blocks_uncovered": res['blocks_uncovered'],
                 "joint_diag": res['joint_diag'],
                 "joint_tries": res['joint_tries'],
                 "steering_tries": res['steering_tries'],
                 "structure": res.get('structure'),
                 "gt_config": g.CONFIG,
                 "gt_formed_via": "gi_formed.adjudicate_sized",
                 "cases": [{k: c.get(k) for k in
                            ("case", "status", "detail", "joint",
                             "target", "assignments")}
                           for c in res['cases']]}
    except Exception as e:
        entry = {"address": a, "size": rec['size'],
                 "census_row": rec['census_row'],
                 "verdict": "ERROR",
                 "error": f"{type(e).__name__}: {e}"}
    entry['secs'] = round(time.time() - t0, 1)
    done[a] = entry
    out_path.write_text(json.dumps(done, indent=1))
    print(a, entry['verdict'], entry['secs'], flush=True)
