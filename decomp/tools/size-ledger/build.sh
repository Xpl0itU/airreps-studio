#!/bin/sh
# build.sh — build the size-ledger driver (Task IC).
# Pure std Rust with no target-cpu flags: portable by
# construction, so there is no host stamp / variant layer
# (contrast ae2run and xtensa-rs, which wrap native code).
set -eu
cd "$(dirname "$0")"
export PATH="$HOME/.cargo/bin:$PATH"
cargo build --release
echo "built target/release/size-ledger"
