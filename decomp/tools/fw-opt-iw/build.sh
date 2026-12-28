#!/bin/sh
# build.sh — build the fw-opt-iw opt-in variant (Task IW).
#   ./build.sh           standard flags -> target/release/fw-opt-iw
#   ./build.sh --native  target-cpu=native -> target-native/release/fw-opt-iw
# Same profile as fw-opt (opt-level 3, LTO, codegen-units 1,
# from Cargo.toml). The --native build exists to measure the
# flag lever; RESULTS-IW.md carries the numbers.
set -eu
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
if [ "${1:-}" = "--native" ]; then
  RUSTFLAGS="-C target-cpu=native" \
    cargo build --release --target-dir target-native
  echo "built target-native/release/fw-opt-iw"
else
  cargo build --release
  echo "built target/release/fw-opt-iw"
fi
