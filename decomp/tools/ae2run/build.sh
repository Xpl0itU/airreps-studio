#!/bin/bash
# Build the ae2run daemon with the optimised libunicorn
# flags decided in Task GS phase 0 (RESULTS-GR matrix +
# gate battery): -march=native on the C core, optionally
# with C-side PGO on top (the (e) combination).
#
#   ./build.sh          native-flags build -> target/release/ae2run
#   ./build.sh --pgo    two-pass PGO build (instrument,
#                       train on the standard bench sample,
#                       rebuild) -> same output path
#   ./build.sh --v2     portable x86-64-v2 build ->
#                       target-v2/release/ae2run (Task GV:
#                       the migration-surviving variant the
#                       chain dispatches to when the native
#                       binary's host signature mismatches)
#
# Every build writes a host stamp (<binary>.hostsig.json,
# via ../gl/ae2run_host.py) recording the ISA flags the
# binary requires; the chain refuses to execute a binary
# whose stamp the current host does not cover (Task GV).
#
# A plain `cargo build --release` still works and yields
# the baseline-flags daemon (the sys crate's default
# -O3/-march=x86-64); only this script applies the winning
# flags, via the compiler wrappers in build-flags/ (the
# cc/cmake path silently drops bare -O* flags -- see
# RESULTS-GR section 1). The script verifies afterwards
# that the wrapper actually reached the sys build
# (CMakeCache evidence) and prints the binary hash.
#
# Portability note: -march=native ties the binary to this
# machine's CPU class (x86-64-v3+/AVX). Rebuild on the
# machine that will run the daemon.
#
# GV-core correction (2026-12-25): every mode first runs a
# package-scoped cargo clean. Without it, a recovery
# "rebuild" on an unchanged tree is a cargo no-op -- the
# fingerprint cache leaves the old binary (and the sys
# crate's C core) untouched and the script would stamp a
# binary it never built (the trap GT hit from the other
# side). The clean forces the daemon and the C core to
# actually recompile on this host. In --pgo mode it runs
# once, before pass 1: pass 2 must find pass 1's .gcda.
set -e
export PATH="$HOME/.cargo/bin:$PATH"
cd "$(dirname "$0")"
MODE=${1:-native}

if [ "$MODE" = "--v2" ]; then
  BINPATH="$PWD/target-v2/release/ae2run"
  VARIANT=v2
  rm -f "$BINPATH.hostsig.json"
  echo "=== x86-64-v2 portable build ==="
  CARGO_TARGET_DIR="$PWD/target-v2" \
  cargo clean -p ae2run -p unicorn-engine-sys --release
  CC="$PWD/build-flags/cc-v2" CXX="$PWD/build-flags/cxx-v2" \
  CARGO_TARGET_DIR="$PWD/target-v2" \
  CARGO_TARGET_X86_64_UNKNOWN_LINUX_GNU_RUSTFLAGS="-C target-cpu=x86-64-v2" \
  cargo build --release
elif [ "$MODE" = "--pgo" ]; then
  BINPATH="$PWD/target/release/ae2run"
  VARIANT=native
  # A stale stamp must never validate a half-built binary.
  rm -f "$BINPATH.hostsig.json"
  # GR's proven recipe (RESULTS-GR section 1, variant (e)):
  # both passes in the crate's own target dir (gcc keys
  # .gcda by object path -- a different target dir silently
  # finds no data), the -lgcov link flag only on pass 1,
  # via the target-specific RUSTFLAGS env (applies to the
  # host-triple build; keeps the flags out of build
  # scripts).
  echo "=== PGO pass 1: instrumented build ==="
  cargo clean -p ae2run -p unicorn-engine-sys --release
  AE2RUN_PGO_PHASE=gen \
  CC="$PWD/build-flags/cc-pgo" CXX="$PWD/build-flags/cxx-pgo" \
  CARGO_TARGET_X86_64_UNKNOWN_LINUX_GNU_RUSTFLAGS="-C link-args=-lgcov" \
  cargo build --release
  echo "=== PGO training run (standard bench sample) ==="
  GL="$PWD/../gl"
  CRATE="$PWD"
  (cd "$GL" && AE2RUN_HOST_OFF=1 \
    PYTHONPATH=/home/hatch/.local/lib/python3.12/site-packages \
    python3 gr_bench.py "$CRATE/target/release/ae2run" pgo-train)
  echo "gcda files: $(find "$PWD/target/pgo-data" -name '*.gcda' | wc -l)"
  echo "=== PGO pass 2: optimised build (same target dir) ==="
  AE2RUN_PGO_PHASE=use \
  CC="$PWD/build-flags/cc-pgo" CXX="$PWD/build-flags/cxx-pgo" \
  cargo build --release
else
  BINPATH="$PWD/target/release/ae2run"
  VARIANT=native
  rm -f "$BINPATH.hostsig.json"
  cargo clean -p ae2run -p unicorn-engine-sys --release
  CC="$PWD/build-flags/cc-native" CXX="$PWD/build-flags/cxx-native" \
  cargo build --release
fi

CACHE=$(find "$(dirname "$BINPATH")/.." -name CMakeCache.txt -path '*unicorn*' | head -1)
echo "CMakeCache: $CACHE"
grep -m1 "CMAKE_C_COMPILER:" "$CACHE" || true
ls -la "$BINPATH"
md5sum "$BINPATH"
python3 "$PWD/../gl/ae2run_host.py" stamp "$BINPATH" "$VARIANT"
