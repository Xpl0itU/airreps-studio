#!/bin/bash
# MW-SPIKE3 pipeline (see RESULTS-MW.md SPIKE 3 rule). Scratch lives
# on the workspace disk, never /tmp. Ghidra auto-analysis is OFF for
# every import: functions are created at census addresses with
# census-exact bodies by CreateCensusFunctions.java (Polypyus rule).
set -euo pipefail
export JAVA_HOME=$HOME/workspace/airreps/decomp-tools/jdk-21.0.13.1+2
export PATH=$JAVA_HOME/bin:$PATH
GH=$HOME/workspace/airreps/decomp-tools/ghidra_11.4.2_PUBLIC/support
S=$HOME/workspace/airreps/mw3-scratch
MW3=$HOME/workspace/airreps/mw3-wt/decomp/cwork/mw3
VPY=$HOME/workspace/airreps/decomp-tools/venv/bin/python

python3 $MW3/prep_mw3.py $S

import_prog () { # name bin base tsv proj
  $GH/analyzeHeadless $S/proj $5 -import $S/segs/$2 \
    -processor ARM:LE:32:Cortex -loader BinaryLoader \
    -loader-baseAddr $3 -loader-blockName CM4 -noanalysis \
    -scriptPath $MW3 -postScript CreateCensusFunctions.java $S/$4 \
    > $S/import_$1.log 2>&1
  grep -E "MW3STATS|MW3NAMEFAIL" $S/import_$1.log || true
}

# DB-source project: named functions only (the BSim DB is built
# from already-named functions, per the pre-registered rule).
import_prog db_boot cm4_boot.bin 0x08003000 boot_named.tsv mw3db
import_prog db_s865 cm4_s865.bin 0x081ca000 s865_named.tsv mw3db
import_prog db_s705 cm4_s705.bin 0x081ca000 s705_named.tsv mw3db
import_prog db_s605 cm4_s605.bin 0x081ca000 s605_named.tsv mw3db

# Query project: full S865 census (sample functions live here).
import_prog q_s865 cm4_s865.bin 0x081ca000 s865_all.tsv mw3q

# BSim H2 DB from the named-function project, then query the sample.
$GH/bsim createdatabase file:$S/db/mw3bsim medium_32 --name mw3spike3
$GH/bsim generatesigs ghidra:$S/proj/mw3db --bsim file:$S/db/mw3bsim --commit
$GH/bsim listfuncs file:$S/db/mw3bsim --maxfunc 100000 | tail -5

cp $HOME/workspace/airreps/mw3-wt/decomp/cwork/mw-spike3-sample.json $S/sample.txt
# sample file is JSON; QueryBSim wants bare hex lines:
python3 -c "import json;[print(x) for x in json.load(open('$S/sample.txt'))]" > $S/sample_addrs.txt
$GH/analyzeHeadless $S/proj mw3q -process cm4_s865.bin -noanalysis \
  -scriptPath $MW3 -postScript QueryBSim.java \
  $S/db/mw3bsim $S/sample_addrs.txt $S/query_results.jsonl \
  > $S/query.log 2>&1
grep -E "MW3Q" $S/query.log || true

$VPY $MW3/verify_mw3.py $S
