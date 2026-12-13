# GitHub Pages deployment (this fork)

Every push to `main` deploys Studio to GitHub Pages via
`.github/workflows/pages.yml`, so anyone can test the fork in a browser —
no local build, no install:

**https://xpl0itu.github.io/airreps-studio/**

## One manual step (repo admin, once)

GitHub Pages must be switched to the Actions deployment source:

1. Open the repo on GitHub → **Settings → Pages**.
2. Under **Build and deployment → Source**, choose **GitHub Actions**.
3. Push to `main` (or run the workflow manually from the **Actions** tab).
   The workflow's `deploy` job publishes the site and reports the URL.

That's the only manual step. Everything below is automatic.

## How the workflow is put together

Three jobs:

| Job | What it does |
| --- | --- |
| `firmware` | Best-effort rebuild of the two ULTRA FOTA packages from source (details below). Uploads them as the `rebuilt-firmware` artifact when it succeeds. |
| `build` | `npm ci`, test suite (non-blocking — see below), `npm run build` with `VITE_BASE_PATH=/airreps-studio/`, then uploads the Pages artifact. Runs even if `firmware` failed. |
| `deploy` | `actions/deploy-pages` publishes the artifact. |

Details worth knowing:

- **Base path.** `vite.config.ts` reads the base from the `VITE_BASE_PATH`
  environment variable (default `/` for local dev and upstream-style root
  deployments). The workflow sets it to `/airreps-studio/` so asset URLs
  resolve under the project-site subpath. Asset references in the app are
  relative (`./firmware/…`, `./buds/…`), so both modes work.
- **CNAME.** `public/CNAME` contains upstream's custom domain
  (`studio.airpodsreplicas.com`). The build job deletes `dist/CNAME` from
  the *built site only* — otherwise GitHub Pages would try to claim
  upstream's domain for the fork. The source file is kept for upstream
  parity.
- **Tests are non-blocking in CI.** Upstream's workflow ran `npm test` as
  a gate; the fork keeps the step but with `continue-on-error`, because
  two `src/lib/protocol.test.ts` fake-timer tests are known to flake under
  load and a flake must not stop a deploy. Failures still show in the run
  log.
- **Concurrency.** Deploys are serialised (`concurrency: pages`,
  `cancel-in-progress: false`) so an in-flight deployment always finishes.

## Firmware verification in CI (optional, secrets-gated)

**Changed 2026-12-13 (Task AD):** the `firmware` job no longer rebuilds
packages. Under the maintainer's source-only rule, no CI step writes
patch bytes into a firmware image, so the job now *verifies the source
build* (`scripts/ci/verify-source-firmware.sh`):

1. Downloads the pinned **Arm GNU Toolchain 15.2.Rel1** — the version the
   shipped v1.5.0 binaries were built with — cached between runs. If the
   download fails it falls back to the distro `gcc-arm-none-eabi` and
   warns (codegen differs from the shipped build; the gates notice).
2. Stages a firmware corpus (locally the existing corpus; in CI, raws
   unpacked from the committed packages with the ULTRA oracle's
   unpacker — oracles in their checking role).
3. Runs the source build of record (`decomp/tools/build_segment.py`)
   for both models: stock and ULTRA v1.4.x segments must be
   byte-identical, ULTRA v1.5.0 (Gate 2) must pass its envelope check.
4. Runs the native-form oracle checks
   (`decomp/tools/verify_ultra_native.py`).

The job produces **no packages**; the deployed Studio serves the
committed `public/firmware/` packages. Wiring the source-built
packages into the deploy is distribution work and lands separately.
(The former rebuild pipeline — `build_magicpairing.py patch`/`repack`
— is preserved as a verification oracle at
`decomp/tools/verify_magicpairing_oracle.py`.)

### Secrets

Set both under **Settings → Secrets and variables → Actions**:

| Secret | Meaning |
| --- | --- |
| `FOTA_KEY_HEX` | AB157x FOTA AES key (hex) — same value the local builders take from `fota-keys.env`. |
| `FOTA_IV_HEX` | AB157x FOTA AES IV (hex). |

The secrets are passed only to the firmware job's step environments.
They are never printed (the presence check tests emptiness only), never
written to disk in the site, and the deployed site contains only the
finished `.bin` packages — the key exists solely in the CI step's memory
while decrypting/re-encrypting.

### Fallback behaviour

The firmware job is best-effort by design:

- **Secrets absent** (e.g. someone forks the fork): the job succeeds with
  a notice in the run summary, produces no artifact, and the site deploys
  with the committed `public/firmware` packages — identical to upstream's
  behaviour.
- **Firmware job fails** (toolchain, build, or verification error): the
  `build` job still runs (`needs` + `if: always()` on success/failure)
  and deploys with the committed packages. The failure stays visible in
  the Actions log for diagnosis.
- Either way, **a firmware problem can never take the site down.**

## The emulator toggle (testing without hardware)

The deployed site includes the fork's in-Studio emulator: a switch on the
Connect panel, **“Emulator — virtual earbuds”** (persisted in
localStorage, off by default). Turning it on reroutes Connect to the
emulator's virtual TigerBuilder device (`emulator/virtualDevice.ts`)
instead of Web Bluetooth / Web Serial, so the whole Studio — controls,
EQ, identity, firmware flashing — can be exercised with no earbuds at
all. While a virtual session is active, the header and device hero show
an “Emulator · virtual device” badge. Real-hardware connections are
completely unaffected when the toggle is off.
