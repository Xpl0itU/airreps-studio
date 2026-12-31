#!/bin/bash
# Build-std sysroot for the JV4 json recipe route (NY method):
# cargo -Z build-std=core,compiler_builtins -Z json-target-spec
# under RUSTC_BOOTSTRAP=1, profile opt-level=s/panic=abort/
# codegen-units=1, RUSTFLAGS target-cpu=cortex-m4. One kind per
# arg (jv4-eabi | jv4-eabihf). Output: $SYSROOT/<kind>-deps/.
set -e
KIND=$1
SYSROOT=${2:-$HOME/workspace/airreps/jv4-json-sysroot}
TOOLS_JV4=$HOME/workspace/airreps/jv4-wt/decomp/tools/jv4
export PATH=$HOME/.cargo/bin:$PATH
export RUSTC_BOOTSTRAP=1
mkdir -p "$SYSROOT/proj/src" "$SYSROOT/$KIND-deps"
cp "$TOOLS_JV4/$KIND.json" "$SYSROOT/$KIND.json"
cat > "$SYSROOT/proj/Cargo.toml" <<'TOML'
[package]
name = "nycore"
version = "0.1.0"
edition = "2021"
[lib]
name = "nycore"
path = "src/lib.rs"
[profile.release]
opt-level = "s"
panic = "abort"
codegen-units = 1
debug = false
lto = false
overflow-checks = false
TOML
printf '#![no_std]\npub fn dummy(x: u32) -> u32 { x.wrapping_add(1) }\n' > "$SYSROOT/proj/src/lib.rs"
cd "$SYSROOT/proj"
RUSTFLAGS="-C target-cpu=cortex-m4" cargo build --release \
  -Z build-std=core,compiler_builtins -Z json-target-spec \
  --target "$SYSROOT/$KIND.json" --target-dir "$SYSROOT/proj/target"
cp "$SYSROOT/proj/target/$KIND/release/build/core"/*/out/libcore-*.rlib \
   "$SYSROOT/proj/target/$KIND/release/build/compiler_builtins"/*/out/libcompiler_builtins-*.rlib \
   "$SYSROOT/$KIND-deps/"
ls "$SYSROOT/$KIND-deps/"
