#!/bin/bash
# IV5 pipeline: per chunk, ensure baselines, wait for the
# variant sources, then run the variant leg. Idempotent;
# safe to relaunch after a host reboot.
cd ~/workspace/airreps/fork-rewrite/decomp/cwork || exit 1

# Wait for any already-running iv5 runner to finish.
while pgrep -f "iv5_run.py" > /dev/null; do sleep 20; done

for i in 1 2 3 4 5; do
  sel=iv5/sel-c$i.json
  tab=iv5/table-c$i.json
  # Baselines: run if the table is missing or incomplete.
  nb=$(python3 -c "
import json,sys
try:
    t=json.load(open('$tab'))
    print(sum(1 for r in t['rows'] if 'baseline' in r))
except Exception:
    print(0)
")
  if [ "$nb" -lt 10 ]; then
    echo "== chunk $i baselines (have $nb)"
    python3 iv5/iv5_run.py "$sel" "$tab" >> iv5/baseline-c$i.log 2>&1
  fi
  # Wait until all variant files for this chunk exist.
  while true; do
    missing=$(python3 -c "
import json
sel=json.load(open('$sel'))
import os
print(sum(1 for r in sel if not os.path.exists('iv5/variants/'+r['var_symbol']+'.rs')))
")
    [ "$missing" -eq 0 ] && break
    echo "== chunk $i waiting for $missing variants"
    sleep 60
  done
  nv=$(python3 -c "
import json
try:
    t=json.load(open('$tab'))
    print(sum(1 for r in t['rows'] if 'variant' in r or r.get('decision') in ('refused','discard')))
except Exception:
    print(0)
")
  if [ "$nv" -lt 10 ]; then
    echo "== chunk $i variants (have $nv)"
    python3 iv5/iv5_run.py "$sel" "$tab" --variant-only >> iv5/variant-c$i.log 2>&1
  fi
  echo "== chunk $i done"
done
echo "PIPELINE DONE"
