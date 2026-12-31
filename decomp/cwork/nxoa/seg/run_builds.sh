#!/bin/bash
set -x
cd ~/workspace/airreps/nxoa-wt
PY=~/workspace/airreps/decomp-tools/venv/bin/python
SEG=decomp/cwork/nxoa/seg
# flag-off
$PY decomp/tools/build_segment.py --model 865 --baseline custom > $SEG/build-off.log 2>&1
echo "off exit $?"
cp decomp/build/segment/865-custom/segment.bin $SEG/segment-off.bin
cp decomp/build/segment/865-custom/report-865-custom.json $SEG/report-off.json
sha256sum $SEG/segment-off.bin
# tier1
$PY decomp/tools/build_segment.py --model 865 --baseline custom --oa-rescue decomp/cwork/oa/tier1/oa-rescue-tier1.json > $SEG/build-tier1.log 2>&1
echo "tier1 exit $?"
cp decomp/build/segment/865-custom/segment.bin $SEG/segment-tier1.bin
cp decomp/build/segment/865-custom/report-865-custom.json $SEG/report-tier1.json
cp decomp/build/segment/865-custom/segment.ld $SEG/segment-tier1.ld 2>/dev/null
sha256sum $SEG/segment-tier1.bin
# tier2 probe via OA's tier2_build.py method (ext 132)
$PY decomp/cwork/oa/tier2-probe/tier2_build.py 132 --model 865 --baseline custom --oa-rescue decomp/cwork/oa/tier2-probe/oa-rescue-tier2.json > $SEG/build-tier2.log 2>&1
echo "tier2 exit $?"
cp decomp/build/segment/865-custom/segment.bin $SEG/segment-probe.bin
cp decomp/build/segment/865-custom/report-865-custom.json $SEG/report-probe.json
sha256sum $SEG/segment-probe.bin
echo BUILDS-DONE
