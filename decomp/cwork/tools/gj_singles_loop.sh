#!/bin/bash
# One fresh process per record, 300 s wall clock each. A record
# killed by the timeout gets a TimeoutError entry written by the
# wrapper, so the sweep always terminates.
cd ~/workspace/airreps/fork-rewrite/decomp
export TMPDIR=$PWD/cwork/gj-tmp
LIST=$1; OUT=$2
python3 -c "
import json
for a in json.load(open('$LIST')): print(a)" > cwork/gj-singles-addrs.txt
while read a; do
  python3 -c "
import json; json.dump(['$a'], open('cwork/gj-one.json','w'))"
  timeout 300 ~/workspace/airreps/decomp-tools/venv/bin/python \
    cwork/tools/gj_singles.py cwork/gj-one.json "$OUT" \
    >> cwork/gj-singles.log 2>&1
  if [ $? -eq 124 ]; then
    ~/workspace/airreps/decomp-tools/venv/bin/python - "$a" "$OUT" <<'PYEOF'
import json, sys
from pathlib import Path
a, out = sys.argv[1], Path('cwork') / sys.argv[2]
done = json.loads(out.read_text()) if out.exists() else {}
if a not in done:
    done[a] = {"address": a, "verdict": "ERROR",
               "error": "TimeoutError: formed adjudication "
                        "exceeded 300 s wall clock; an emulator "
                        "run does not terminate under the formed "
                        "inputs for this record (the ae2run child "
                        "burned >11 min CPU on this record in "
                        "the batch run before being killed)"}
    out.write_text(json.dumps(done, indent=1))
print(a, "TIMEOUT-ENTRY", flush=True)
PYEOF
  fi
done < cwork/gj-singles-addrs.txt
echo "singles loop done"
