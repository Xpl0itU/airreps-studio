#!/bin/bash
# Build the Blood port of the ae2run daemon (Task OH: the
# production daemon since the maintainer's switch decision,
# 2026-12-31) and install it where the resolver serves it:
#   ../ae2run/target-blood/release/ae2run
# stamped "v2" via ../gl/ae2run_host.py.
#
# Fail-closed, like the chain it serves:
# - the Blood compiler is pinned (0.0.28, durable install
#   under ~/workspace/tools); any other version stops here.
# - the vendored Unicorn set is the chain's own x86-64-v2
#   build output (../ae2run/build.sh --v2). If the three
#   archives are absent or off-hash, they are re-harvested
#   from that build (running it first if needed) and the
#   hashes re-checked; a mismatch stops here.
# - Blood's --release build of this package is deterministic
#   (proven Task OH: a rebuild from these sources in a
#   different directory on a different day is byte-identical
#   to OD's canonical binary). The built binary must hash to
#   EXPECTED_MD5; anything else is input drift and is NOT
#   installed or stamped.
set -e
cd "$(dirname "$0")"
BLOOD="${BLOOD:-$HOME/workspace/tools/blood-0.0.28/blood}"
EXPECTED_MD5=49a1eb8e8a109655f680bd8d696bbef8
A_STATIC=a331cde7246345a2ccd9b43e035a60c4   # libunicorn_static.a
A_ARM=0e029d5cf12396585de0f244b287fcf1       # libarm-softmmu.a
A_COMMON=96824a90db4968dfe1416363e547ed20    # libunicorn-common.a

[ -x "$BLOOD" ] || { echo "blood compiler missing: $BLOOD" >&2; exit 1; }
"$BLOOD" --version | grep -q "0\.0\.28" \
  || { echo "blood version drift: $("$BLOOD" --version)" >&2; exit 1; }

md5of() { md5sum "$1" 2>/dev/null | cut -d' ' -f1; }
vendor_ok() {
  [ "$(md5of vendor/lib/libunicorn_static.a)" = "$A_STATIC" ] \
    && [ "$(md5of vendor/lib/libarm-softmmu.a)" = "$A_ARM" ] \
    && [ "$(md5of vendor/lib/libunicorn-common.a)" = "$A_COMMON" ]
}
if ! vendor_ok; then
  echo "=== harvesting vendored Unicorn (x86-64-v2 set) ==="
  OUT=$(find ../ae2run/target-v2 -type d -path '*unicorn-engine-sys-*/out/build' 2>/dev/null | head -1)
  if [ -z "$OUT" ] || [ ! -f "$OUT/libunicorn_static.a" ]; then
    (cd ../ae2run && ./build.sh --v2)
    OUT=$(find ../ae2run/target-v2 -type d -path '*unicorn-engine-sys-*/out/build' | head -1)
  fi
  mkdir -p vendor/lib
  # Blood refuses symlinked libs: copy as regular files.
  cp -L "$OUT/libunicorn_static.a" "$OUT/libarm-softmmu.a" \
        "$OUT/libunicorn-common.a" vendor/lib/
  vendor_ok || { echo "vendored Unicorn hash mismatch after harvest" >&2; exit 1; }
fi

echo "=== blood build --release ==="
rm -f ./ae2run
"$BLOOD" build --release
GOT=$(md5of ./ae2run)
[ "$GOT" = "$EXPECTED_MD5" ] \
  || { echo "binary hash drift: got $GOT, expected $EXPECTED_MD5 — not installed" >&2; exit 1; }

BINPATH="$PWD/../ae2run/target-blood/release/ae2run"
mkdir -p "$(dirname "$BINPATH")"
rm -f "$BINPATH.hostsig.json"
cp ./ae2run "$BINPATH"
ls -la "$BINPATH"
md5sum "$BINPATH"
python3 "$PWD/../gl/ae2run_host.py" stamp "$BINPATH" v2
