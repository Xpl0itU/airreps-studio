#!/bin/sh
# build.sh — build the xtensa-rs binary and stamp it for the
# host resolver (Task IA; conventions mirror decomp/tools/
# ae2run/build.sh + Task GV's host-proofing).
#
#   ./build.sh          native variant (target-cpu=native)
#   ./build.sh --v2     x86-64-v2 variant into target-v2/
#
# Every build writes a host stamp (<binary>.hostsig.json, via
# xtensa_rs_host.py) recording the ISA flags the binary
# requires; the resolver refuses any binary whose stamp the
# current host does not cover or whose md5 drifted.
#
# The package-scoped cargo clean is load-bearing: a no-op
# "rebuild" must never stamp a binary it did not build (the
# Task GT trap). The stamp is removed before building and
# written only after a successful build.
set -eu
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"

VARIANT=native
TARGET_DIR=target
if [ "${1:-}" = "--v2" ]; then
  VARIANT=v2
  TARGET_DIR=target-v2
fi
BINPATH="$TARGET_DIR/release/xtensa-rs"

rm -f "$BINPATH.hostsig.json"
cargo clean --release -p xtensa-rs --target-dir "$TARGET_DIR"
if [ "$VARIANT" = native ]; then
  RUSTFLAGS="-C target-cpu=native" \
    cargo build --release --target-dir "$TARGET_DIR"
else
  RUSTFLAGS="-C target-cpu=x86-64-v2" \
    cargo build --release --target-dir "$TARGET_DIR"
fi
python3 xtensa_rs_host.py stamp "$BINPATH" "$VARIANT"
echo "built $BINPATH ($VARIANT)"
