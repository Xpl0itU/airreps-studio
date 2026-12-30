#!/bin/bash
# usage: gate.sh <bin> <tag> <addr...>
BIN=$1; TAG=$2; shift 2
cd ~/workspace/airreps/oc-p1a-wt/decomp/cwork/tools
AE2RUN_BIN=$BIN ~/workspace/airreps/decomp-tools/venv/bin/python fn_diff_test.py "$@" --corpora a,b --out ~/workspace/airreps/oc-p1a-wt/decomp/cwork/oc/p1a/gate-$TAG.json > ~/workspace/airreps/oc-p1a-wt/decomp/cwork/oc/p1a/gate-$TAG.log 2>&1
echo "$TAG done rc=$?"
