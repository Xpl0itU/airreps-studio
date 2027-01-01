import json, sys, time
sys.path.insert(0,'.')
import measure
from pathlib import Path
binp, label = sys.argv[1], sys.argv[2]
orig = measure.find_daemon
seen = {}
def spy(pid, bp):
    r = orig(pid, bp)
    for d in r: seen[d] = seen.get(d, 0) + 1
    return r
measure.find_daemon = spy
r = measure.run_once(binp, ['--list', str(Path('growth-list.txt').resolve()), '--corpora', 'a'], measure.PYWT / 'decomp')
r['daemon_pids_seen'] = list(seen)
print(label, json.dumps(r))
