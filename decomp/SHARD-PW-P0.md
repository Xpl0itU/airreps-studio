# SHARD-PW-P0 — Kuna Phase 0: obtain + characterise

Task PW Phase 0 worker shard. Date: 2027-01-01. Scope: bounded decompiler trial
characterisation only. No firmware corpus contact in this phase (none made).

## Verdict (answer first)

- Kuna HAS a first-class raw-image route. Documented, in-tree, exact form for
  our pipeline's input shape (raw ARM Thumb-2 segment, known base, Thumb mode):

```bash
kuna decompile payload.bin 0x4001 --raw-image \
  --target ARM:LE:32:v4t:default --base 0x4000 --isa thumb
```

  (verbatim from `docs/cli.md`, "Headerless raw images"; see §5.)
- Telemetry/network: NONE found in the CLI/decompile path. No network crates in
  the dependency lockfile at all. Decompile path needs no network.
- Build: see §2 (in progress / fallback as recorded there).
- Ghidra-backend route also exists (drop-in `kuna_ghidra` replacing the stock
  decompiler binary in headless Ghidra), documented in README; our Ghidra is
  11.4.2, the current release extension targets Ghidra 12.1.2 — version-match
  risk recorded in §5, not tested in Phase 0 if the CLI route works.

## 1. Source obtain

- Clone (NOT the curl|bash installer):
  `rtk git clone https://github.com/Noelo-Lab/kuna ~/workspace/tools/src/kuna`
  — exit 0, 15,635 files checked out. Clone wall time ~33 min under host load
  average >20 (network + checkout, not a Kuna defect).
- HEAD commit: `3a2995d4ef927ca46228d7d38acb3abbf55561a3`
  (`2027-01-01 16:13:20 +0000 [AUTOMATED] Retype a stack local to a type of anot...`)
- Repo version: `scripts/version.sh` prints `1.1026` (scheme: VERSION file
  `1` + release count, per Makefile `version` target). Latest release tag in
  the clone: `v1.1025` (tags run `v1.995` … `v1.1025`).
- Licence: Apache License 2.0. `LICENSE` head verbatim:

```
                                 Apache License
                           Version 2.0, January 2004
                        http://www.apache.org/licenses/
```

  Workspace manifest: `license = "Apache-2.0"` (`decompiler/Cargo.toml`).
- Toolchain on this box: `cargo 1.100.1 (3acc79c0c 2026-11-05)`,
  `rustc 1.100.1 (20ddd0171 2026-11-25)` (rustup stable, `~/.cargo/bin`).

### README build instructions (verbatim excerpt, "Building from Source")

```
You only need a **Rust toolchain** (`cargo`).

make binaries   # cargo-build the decompiler (decomp_dbg, decomp_test_dbg),
                # the SLEIGH compiler (slacomp), and the `kuna` CLI

make specs      # compile every SLEIGH .slaspec -> .sla with slacomp (the decoder needs these)

make            # = binaries + specs

cd decompiler && cargo build --release -p kuna-cli --features embed-specs
                # after `make specs`: a `kuna` that carries the specs, as releases do
```

### README CLI surface (verbatim excerpt)

```
kuna decompile ./stripped.bin 0x401040 --addr
# decompiles a full binary, returning .c, .h, and .asm files

kuna decompile-project ./a.out

kuna decompile ./a.out main --option compareform canonical

kuna install-skill
```

Makefile (verbatim core):
`binaries: cd $(ENGINE) && cargo build --$(PROFILE) -p kuna-console -p kuna-harness -p kuna-slacomp -p kuna-cli`
with `PROFILE ?= release`, `ENGINE := $(ROOT)/decompiler`.

## 2. Build from source

Build command (repo's own path): `make` (= `make binaries` + `make specs`),
run in `~/workspace/tools/src/kuna` with `PATH=$HOME/.cargo/bin:$PATH`.

Outcome: SOURCE BUILD DID NOT COMPLETE on this box; the pinned release binary
below was used for all runtime evidence, per the Phase-0 fallback rule. The
blocker is this host, not Kuna:

- Attempt 1 (`make`, default jobs): ran ~21.5 min, killed when the agent
  runtime restarted; no binary produced. Cargo incremental cache retained.
- Attempt 2 (`make`, resumed under `fg-run`): `MAKE_EXIT:2` after 705 s.
  Verbatim from `~/workspace/tools/src/kuna-build.log`: the `kuna_decomp`
  rustc process `didn't exit successfully: … (signal: 9, SIGKILL: kill)`;
  the exec harness recorded `failureKind: subprocess.oom_killed`, 2 OOM kills.
- Attempt 3 (`CARGO_BUILD_JOBS=1 make`): `MAKE_EXIT:2` after 827 s, same
  SIGKILL on `kuna_decomp`, 1 further OOM kill recorded.
- Attempt 4 (`CARGO_BUILD_JOBS=1 CARGO_PROFILE_RELEASE_LTO=false make`):
  full-profile rebuild; after ~35 min it was still in early dependency crates
  under PSI THROTTLE (host load average 20–33, ~700 MiB memory available
  host-wide, other programmes' builds protected concurrently). Stopped by
  this worker once the release binary had answered every Phase-0 question.
- Partial source-build proof: `slacomp` (the SLEIGH compiler) DID build from
  source: `~/workspace/tools/src/kuna/decompiler/target/release/slacomp`,
  sha256 `4ff86a6960cea5e9a88963d12dad0f11f0d504ef24bde2ad7093aad3a12259a7`.
  Full build log kept at `~/workspace/tools/src/kuna-build.log`
  (107 `Compiling` lines across attempts). A calm-window retry of `make`
  will resume from the incremental cache; nothing about Kuna itself failed
  to compile — every failure was SIGKILL/memory or external interruption.

### Fallback: pinned release binary (used for §4–§5)

- Release: `v1.1025`, published `2026-12-26T12:45:07Z` (GitHub API). HEAD of
  the clone (v1.1026-in-progress) is one development step past it.
- Asset: `kuna-v1.1025-linux-x86_64.tar.gz` (40,635,126 bytes), downloaded
  from `https://github.com/Noelo-Lab/kuna/releases/download/v1.1025/kuna-v1.1025-linux-x86_64.tar.gz`
- Tarball sha256: `675a08ef7685e11a64b2765858fca5949915c0b686660afc63e8f109e0b3dde0`
- Extracted to `~/workspace/tools/src/kuna-release/kuna-v1.1025-linux-x86_64/`
  (contains only `kuna`, `LICENSE`, `NOTICE`).
- Binary: `kuna`, 94,413,608 bytes,
  sha256 `56fd648de4e9035419a4ce5885e9fe94f554c0e8a1776af7ee7314a50dc0c516`
- `--version` verbatim (exit 0):

```
kuna 1.1025
```

- `--help` first line verbatim:

```
usage: kuna <decompile|decompile-all|decompile-project|decompile-graph|functions|disassemble|raw-pcode|read|xrefs|strings|crypto|blobs|unpack|docs|install-skill|test|catalog|modes|specs|fid|bsim|flirt|rust-signatures> ...
```

- `kuna decompile -h` usage line verbatim:

```
usage: kuna decompile <binary> <name|0xaddr|--rva OFFSET> [--addr] [--json] [--raw] [--regions] \
                      [--no-vars] [--omit aliases,ranges,line_mappings,variables,types] [--tokens] \
                      [--language auto|c|rust|go] [--mode auto|reliable|aggressive|fast] \
                      [--option N V].. [--deobfuscate auto|off|TECHNIQUE,..] \
                      [--kassert ARGS].. \
                      [--define-function S[-E][=N]|@FILE].. \
                      [--assert DIRECTIVE|@FILE].. [--assert-strict] \
                      [--types FILE.h|DIR].. [--types-cpp CC] [--svd FILE] \
                      [--isa auto|arm|thumb] [--slice ARCH] [--target T] \
                      [--sleighpath D] [--decomp-dbg P] [--max-fn-memory MiB]
                      [--max-fn-seconds N] [--raw-image --target T --base VMA]
```

  (Help goes to stderr and exits 0 before anything is loaded, per docs/cli.md.
  The brief's form `kuna decompile <bin> <addr> --addr` is confirmed correct:
  a `0x`-prefixed target implies `--addr`.)

## 3. Telemetry / offline check

Greps run over the cloned source (plain `grep` used where `rtk grep`'s pattern
handling dropped alternations; noted here per token-saver fallback rule):

- `grep -rn "reqwest|ureq|telemetry|analytics|posthog|sentry" --include="*.rs" --include="*.toml" decompiler/crates/kuna-cli decompiler/crates/kuna-analysis decompiler/crates/kuna-decomp decompiler/Cargo.toml`
  → only hit verbatim:
  `decompiler/crates/kuna-analysis/src/loader/mod.rs:131:pub mod kuna_mipsentry;`
  (a MIPS entry-point module name, not the Sentry service).
- `grep -n 'name = "reqwest"|"ureq"|"hyper"|"curl"|"tokio"|"socket2"' decompiler/Cargo.lock`
  → no hits. The whole lockfile has 107 `name = ` package entries; no HTTP
  client, async runtime, or socket crate is among them.
- `grep -rn "TcpStream|UdpSocket" --include="*.rs" decompiler/crates`
  → no hits.
- `grep -rn "std::net|::net::" --include="*.rs" decompiler/`
  → only hit verbatim:
  `decompiler/crates/kuna-console/tests/verify_rustfmtio.rs:237:    use std::os::unix::net::UnixStream;`
  (a test using a Unix-domain socket, not IP networking).
- `grep -rni "telemetry" --include="*.rs" --include="*.toml" decompiler/`
  → no hits.
- `http` URLs in `kuna-cli/src` + `kuna-analysis/src` occur only in source
  comments citing reference code, verbatim examples:
  `kuna_libgcc.rs:6://! https://github.com/llvm/llvm-project/blob/main/compiler-rt/lib/builtins/divdi3.c`
  `pklite/mod.rs:23://! Ported from deark (<https://github.com/jsummers/deark>), `modules/pklite.c``

Finding, plainly: the decompile path needs NO network. There is no telemetry,
analytics, update-check, or HTTP client anywhere in the CLI/analysis/decompiler
crates or their locked dependencies. `docs/agents.md` in-repo also states the
queries "work offline".

## 4. Smoke sample (synthetic, self-made)

Built with the in-workspace ARM GCC
(`~/workspace/airreps/decomp-tools/arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-gcc`):

```c
int helper(int x) { return x * 3 + 7; }
int compute(int a, int b) { int s = a + b; return helper(s) ^ (a - b); }
```

Commands verbatim:

```bash
arm-none-eabi-gcc -mthumb -mcpu=cortex-m4 -Os -nostdlib -Wl,-Ttext=0x08000000 -Wl,-e,compute sample.c -o sample.elf
arm-none-eabi-objcopy -O binary sample.elf sample.bin
```

Files in `~/workspace/tools/src/kuna-smoke/`: `sample.c`, `sample.elf`,
`sample.bin` (22 bytes). Disassembly verbatim (objdump):

```
08000000 <helper>:
 8000000:	eb00 0040 	add.w	r0, r0, r0, lsl #1
 8000004:	3007      	adds	r0, #7
 8000006:	4770      	bx	lr

08000008 <compute>:
 8000008:	1843      	adds	r3, r0, r1
 800000a:	eb03 0343 	add.w	r3, r3, r3, lsl #1
 800000e:	3307      	adds	r3, #7
 8000010:	1a40      	subs	r0, r0, r1
 8000012:	4058      	eors	r0, r3
 8000014:	4770      	bx	lr
```

Raw blob bytes verbatim (`od -A x -t x1z sample.bin`):

```
000000 00 eb 40 00 07 30 70 47 43 18 03 eb 43 03 07 33
000010 40 1a 58 40 70 47
```

### Smoke output (release binary, ELF route)

`kuna decompile ./sample.elf helper` (exit 0), verbatim:

```c
int helper(int a0)
{
  return a0 * 3 + 7;
}
```

`kuna decompile ./sample.elf 0x08000008 --addr` (exit 0), verbatim:

```c
unsigned int compute(int a0,int a1)
{
  return a0 - a1 ^ (a0 + a1) * 3 + 7U;
}
```

Both semantically exact against the C source (helper inlined into compute by
GCC, as the objdump above shows). Output shape for one function, text mode:
the C prototype + body only, on stdout. First-ever run took ~2–4 min wall
(one-time embedded-spec unpack under host contention); later runs are
seconds-scale on this tiny sample.

## 5. THE KEY QUESTION — raw segment input

Our pipeline input: raw ARM Thumb-2 firmware segment, no ELF headers, known
base address, Thumb mode.

### What the in-tree docs say (verbatim, `docs/cli.md`)

Section "Headerless raw images":

> `--raw-image` loads a file that has no object header. It is separate from
> `decompile --raw`, which still means "also print raw p-code." A raw image must
> name its decoder with `--target <SLEIGH-language-id>`, map file offset zero with
> `--base <address>`. Decompilation and inventory also need a numeric entry:
> `decompile` uses its positional address, and the inventory commands accept
> repeatable `--entry` or `--addr` values.

> ```bash
> kuna decompile payload.bin 0x4001 --raw-image \
>   --target ARM:LE:32:v4t:default --base 0x4000 --isa thumb
>
> kuna functions payload.bin --json --raw-image \
>   --target ARM:LE:32:v4t:default --base 0x4000 \
>   --entry 0x4001 --isa thumb
> ```

> ARM32 raw input requires `--isa arm|thumb`; odd ARM function pointers are normalized to their underlying
> even byte address before validation.

Also (`docs/cli.md`, SVD section, a Cortex-M-shaped example):

> ```bash
> kuna decompile firmware.bin 0x08000100 --svd device.svd \
>   --raw-image --target ARM:LE:32:v8:default --base 0x08000000 --isa thumb
> ```

Notes that matter for our use:
- `--target` is a SLEIGH language id. `ARM:LE:32:v4t:default` and
  `ARM:LE:32:v8:default` are the two ARM32 ids the docs themselves use for raw
  Thumb. (The brief's guessed `ARM:LE:32:Cortex` form is Ghidra's processor
  variant naming; Kuna's ids are the SLEIGH ones above — verify at runtime in
  the test below.)
- `--base` maps file offset zero. `--isa thumb` is mandatory for ARM32 raw.
- Additional regions: `--raw-region SPACE:BASE:MODE:FILE` (`r`/`rw`/`rx`) can
  attach RAM snapshots / extra banks to one run.
- `--define-function` / `--boundaries @file` can pin exact function extents
  from our own census, and `--svd` can name MMIO registers.
- A headerless file used WITHOUT `--raw-image` errors with the required
  raw-image command shape (self-describing failure).

### Runtime test on the synthetic raw blob — WORKS

Exact working invocation (release binary; the source-built binary takes the
same flags), run in `~/workspace/tools/src/kuna-smoke/`:

```bash
kuna decompile ./sample.bin 0x08000001 --raw-image \
  --target ARM:LE:32:v8:default --base 0x08000000 --isa thumb
```

Output verbatim (exit 0):

```c
int sub_8000000(int a0)
{
  return a0 * 3 + 7;
}
```

Second function, same form (`0x08000009` = compute | Thumb bit), exit 0:

```c
unsigned int sub_8000008(int a0,int a1)
{
  return a0 - a1 ^ (a0 + a1) * 3 + 7U;
}
```

Both are semantically exact against the source/objdump in §4. The odd Thumb
entry address is normalized to its even byte address, as documented.

Target-id variants, same blob/entry (all exit 0 unless noted):

| `--target` | Result |
|---|---|
| `ARM:LE:32:v8:default` | CORRECT (above) |
| `ARM:LE:32:Cortex` | CORRECT — identical C output. (The brief's guessed id resolves.) |
| `ARM:LE:32:v8-m:default` | CORRECT — identical C output |
| `ARM:LE:32:v4t:default` | WRONG output — see below |

The v4t trap, verbatim output (exit 0, so the failure is silent):

```c
int sub_8000000(void)
{
  unsigned int v1; // lr

  return (*(int (*)(void))((v1 & 0xfffffffc) + 0x600))() * 2 + 7;
}
```

v4t has no Thumb-2 wide instructions (`add.w` here), so it mis-decodes.
For Cortex-M / Thumb-2 segments the target MUST be a Thumb-2-capable id:
`ARM:LE:32:v8:default`, `ARM:LE:32:v8-m:default`, or `ARM:LE:32:Cortex`
(all present in `specs/Ghidra/Processors/ARM/data/languages/ARM.ldefs`,
alongside v5t/v6/v7 ids not tested here).

Inventory form also works on raw. Verbatim:

```bash
$ kuna functions ./sample.bin --json --raw-image \
    --target ARM:LE:32:v8:default --base 0x08000000 --entry 0x08000001 --isa thumb
{
  "binary": "./sample.bin",
  "count": 1,
  "total": 1,
  "error": null,
  "functions": [
    {
      "name": "sub_8000000",
      "address": 134217728,
      "address_hex": "0x8000000",
      "aliases": [],
      "object_location": null,
      "size": 8
    }
  ]
}
```

JSON single-function form (`decompile … --json`) works on raw too: the
record carries `name`, `address` (decimal) + `address_hex`, `size`, `code`
(the same C text), `error: null`, `unstructured_gotos`, `warnings`,
`ranges` (`start_hex`/`end_hex`), `line_mappings`, `variables`.

Negative controls (verbatim stderr, both exit 1):

Headerless file without `--raw-image`:

```
error: could not build an architecture for /home/hatch/workspace/tools/src/kuna-smoke/sample.bin: unrecognized input format; for a headerless image use --raw-image --target <SLEIGH-language-id> --base <address> and at least one --entry/--addr <address>
```

Raw ARM32 without `--isa`:

```
error: could not build an architecture for /home/hatch/workspace/tools/src/kuna-smoke/sample.bin: raw ARM32 input requires --isa arm or --isa thumb
```

Raw-input verdict: POSITIVE. The CLI route takes raw ARM Thumb-2 blobs
directly with `--raw-image --target <id> --base <addr> --isa thumb` and a
positional (odd, Thumb-bit) entry address; no ELF wrapping, no Ghidra
project, and no headless-Ghidra backend swap is needed for the trial.

### Ghidra-backend route (secondary)

README verbatim (headless section):

> To use Kuna as the decompiler backend for headless Ghidra (PyGhidra, REA), swap the native decompiler binary directly.
> 1. Locate the stock Ghidra decompiler binary … `cp decompile decompile.ghidra.orig`
> 2. Replace it with the Kuna backend from the extension zip's `KunaDecompiler/os/linux_x86_64/` directory: `cp /path/to/KunaDecompiler/os/linux_x86_64/kuna_ghidra decompile`
> 3. Verify the swap: decompile a function and check for the `/* Kuna v<version> */` marker in the output.

Caveat: the current release extension asset is named for Ghidra 12.1.2
(`kuna-v1.157-KunaDecompiler-ghidra_12.1.2.zip` in the README's GUI section);
our Ghidra under `~/workspace/airreps/decomp-tools/` is 11.4.2. The headless
swap is a raw binary replacement (the `kuna_ghidra` process speaks Ghidra's
decompiler protocol), so it is not obviously version-locked the way the GUI
extension zip is — but Phase 0 does not need this route if the CLI raw route
works, and does not test it.

## 6. Trial-shape notes for Phase 1 (facts only)

- Single-function CLI form from the brief, `kuna decompile <bin> <addr> --addr`,
  is correct per README/docs for object files; for raw images the positional
  address plus `--raw-image --target … --base … --isa thumb` is the form.
- `kuna decompile --json` emits the `decompile-all` JSON document for the one
  function (docs/cli.md), so a batch driver can consume JSON, not scraped text.
- Exit codes (docs/cli.md, DIV-45 failure contract): 0 = pipeline completed;
  1 = decompile failed / no such function; 2 = usage/selection error.
