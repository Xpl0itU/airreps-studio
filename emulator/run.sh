#!/bin/sh
# Run the local AB1571AM firmware emulator CLI.
# The repo uses extensionless TS imports (vitest resolution), which Node's
# ESM loader will not resolve directly, so the CLI is bundled with the
# repo's own esbuild into a temp file first. Usage: emulator/run.sh [args]
# (same arguments as emulator/cli.ts: --bench ..., --pkg/--raw, --cycles ...)
set -e
cd "$(dirname "$0")/.."
OUT="$(mktemp -t airreps-emu-cli-XXXXXX.mjs)"
trap 'rm -f "$OUT"' EXIT
./node_modules/.bin/esbuild emulator/cli.ts --bundle --platform=node --format=esm --outfile="$OUT" --log-level=error
exec node "$OUT" "$@"
