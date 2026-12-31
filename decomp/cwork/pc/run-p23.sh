#!/bin/bash
# PC P23 gate driver. $1=tool(oy_fndiff|ram_gate) $2=mode $3=tag $4..=addrs
TOOL=$1; MODE=$2; TAG=$3; shift 3
PC=~/workspace/airreps/pc-wt/decomp/cwork/pc
export AE2RUN_BIN=/home/hatch/workspace/airreps/os-wt/decomp/tools/ae2run-blood/ae2run
export PYTHONDONTWRITEBYTECODE=1
mkdir -p $PC/p23/tmp-$TAG
TMPDIR=$PC/p23/tmp-$TAG ~/workspace/airreps/decomp-tools/venv/bin/python -u ~/workspace/airreps/pc-wt/decomp/cwork/oy/$TOOL ~/workspace/airreps/pc-wt $MODE $PC/p23/$TAG.json "$@" > $PC/p23/$TAG.log 2>&1
echo "done $TAG rc=$?"
