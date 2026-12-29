#!/bin/bash
# IV6 pipeline: per chunk, ensure baselines, wait for the
# variant sources, then run the variant leg. Idempotent;
# safe to relaunch after a host reboot.
cd ~/workspace/airreps/fork-rewrite/decomp/cwork || exit 1

# Wait for any already-running iv6 runner to finish.
while pgrep -f "iv6_run.py" > /dev/null; do sleep 20; done

for i in 1 2 3 4; do
  sel=iv6/sel-c$i.json
  tab=iv6/table-c$i.json
  nrec=$(python3 -c "import json; print(len(json.load(open('$sel'))))")
  nb=$(python3 -c "
import json
try:
    t=json.load(open('$tab'))
    print(sum(1 for r in t['rows'] if 'baseline' in r))
except Exception:
    print(0)
")
  if [ "$nb" -lt "$nrec" ]; then
    echo "== chunk $i baselines (have $nb of $nrec)"
    python3 iv6/iv6_run.py "$sel" "$tab" >> iv6/baseline-c$i.log 2>&1
  fi
  # Wait until all variant files for this chunk exist.
  while true; do
    missing=$(python3 -c "
import json, os
sel=json.load(open('$sel'))
print(sum(1 for r in sel if not os.path.exists('iv6/variants/'+r['var_symbol']+'.rs')))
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
  if [ "$nv" -lt "$nrec" ]; then
    echo "== chunk $i variants (have $nv of $nrec)"
    python3 iv6/iv6_run.py "$sel" "$tab" --variant-only >> iv6/variant-c$i.log 2>&1
  fi
  echo "== chunk $i done"
done
echo "PIPELINE DONE"
