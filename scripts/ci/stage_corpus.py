#!/usr/bin/env python3
"""Stage a firmware corpus for the CI witness jobs.

The segment build (decomp/tools/build_segment.py), the native-form
oracle check (decomp/tools/verify_ultra_native.py) and the custom
firmware build (scripts/build_custom_firmware.py) all consume the
decrypted plaintext raws (and, for the custom build, the FOTA
packages themselves) from a corpus directory — locally that is
~/workspace/airreps/firmware, populated by hand. CI has no such
directory, so this helper rebuilds it from what the repo commits:

  stock S865/S705 raws
      Unpacked from the committed stock packages in
      public/firmware/. Each package's SHA-256 must equal the
      stock_sha recorded in decomp/tools/verify_ultra_oracle.py
      (the value the build itself asserts) before it is unpacked.

  ULTRA v1.5.0 S865/S705 raws
      Unpacked from the committed public/firmware/ultra-v150/
      *_ultra_fota.bin packages (those files ARE the shipped
      v1.5.0 builds, preserved under ultra-v150/ when upstream
      v1.9.0 replaced the top-level *_ultra_fota.bin packages
      with ULTRA v1.6.0). Each package's SHA-256 must equal the
      value recorded in docs/ultra-delta-catalogue.md §1 before
      it is unpacked.

  ULTRA v1.4.x S865/S705 raws  (--for verify only)
      The shipped v1.4.x packages are not committed anywhere in
      the repo, and their ROFS generation is not reconstructible
      from committed material either (the v1.4.x chime encodes
      for 14 files exist only inside those packages — catalogue
      §7; the committed assets are the v1.5.0 encodes). What the
      CI gates consume of the v1.4.x image is only its CM4
      segment (build_segment reads that slice alone;
      verify_ultra_native reads CM4 spans alone), so staging
      builds each v1.4.x package with the verification oracle
      (profile ultra14, from the committed stock package + the
      committed v1.5.0 ROFS assets) and verifies the segments
      that matter against the shipped image before unpacking:
      CM4 SHA-256 must equal the shipped segment's, recorded in
      decomp/segment-build.md (and as the Studio catalog's region
      fingerprint); DSP0 must be byte-identical to the staged
      stock segment; the NVDM record set must equal the staged
      v1.5.0 record set except the FC06 version record, which
      must carry the v1.4.x tag. The staged raw's ROFS is the
      v1.5.0 generation and is labelled as such in the staging
      output — no gate reads it, and whole-package identity
      with the shipped v1.4.x package is NOT claimed.

Every unpack goes through verify_ultra_oracle.unpack, which
asserts the package header SHA-256 and the per-segment (mover)
SHA-256s from the package header — the same verification the
local pipeline applies — so a staged raw is verified before any
gate consumes it. Any mismatch aborts staging with a labelled
STAGING FAILED message instead of surfacing later as a confusing
missing-file or byte-diff crash inside a gate.

--for custom stages ONLY the stock packages + stock raws: since
Task AK the custom firmware build is independent of ULTRA — its
only firmware inputs are the stock packages (which
scripts/build_custom_firmware.py unpacks itself) and the stock
raws (which the segment build it drives consumes). No ULTRA
package is staged for the custom path.

FOTA_KEY_HEX / FOTA_IV_HEX come from the environment (CI: Actions
secrets; locally: the gitignored fota-keys.env). Values are never
printed. This helper produces corpus inputs only; it builds no
firmware and writes nothing outside the target corpus directory
(plus a temp dir for the oracle's v1.4.x packages).
"""
import argparse
import hashlib
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(ROOT / "decomp" / "tools"))
sys.path.insert(0, str(ROOT / "scripts"))
import verify_ultra_oracle as bu  # noqa: E402
import nvdm_assemble as nv  # noqa: E402  (for parse_records)

# Expected package SHA-256s. Stock values are asserted against
# bu.MODELS[model]["stock_sha"] at runtime (single source of
# truth); the v1.5.0 values are the ones recorded in
# docs/ultra-delta-catalogue.md §1.
ULTRA150_SHA = {
    "865": "917cc5318fbcba5035d047442cd8dbb3afba0eb2db8b71e2433829f9124627e0",
    "705": "feea187a9c761162a6f242c9ae7ba4d1e6bf945beee47f870e8e9df1189c84a4",
}
# Shipped ULTRA v1.4.x CM4 segment SHA-256s — the segment the CI
# gates consume. Recorded in decomp/segment-build.md and as the
# Studio catalog's region fingerprints; the parent packages'
# whole-file SHA-256s (46beacca… / a43d0cd0…) are recorded in
# docs/ultra-delta-catalogue.md §1.
ULTRA14_CM4_SHA = {
    "865": "a6e196e5dd5581a5ffa2af4c81eb92460ac3eb561bee3eb2a0d96b572fc56855",
    "705": "c6030816800958d4981ac7a381919b93347cca30aa7f2b496a824a26cbda9ee2",
}

MODELS = ("865", "705")
# The custom audience also stages S605: the independent custom
# build covers it (stock package + stock raw only, like the other
# models). The verify audience does not: the segment gates'
# v1.4.x/v1.5.0 baselines have no S605 generation to stage.
CUSTOM_MODELS = ("865", "705", "605")


def fail(message):
    print(f"STAGING FAILED: {message}", file=sys.stderr)
    raise SystemExit(1)


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def stage_raw(corpus, kv, model, pkg_bytes, raw_name, source_desc):
    """Unpack (header + mover SHA-256s asserted inside bu.unpack)
    and write one raw, printing its staged identity."""
    cfg = bu.MODELS[model]
    try:
        raw = bu.unpack(pkg_bytes, kv, cfg["bounds"])
    except Exception as exc:  # oracle require() raises ValueError
        fail(f"{model}: unpack of {source_desc} did not verify: {exc}")
    (corpus / raw_name).write_bytes(raw)
    print(f"staged {raw_name}  (from {source_desc}; "
          f"header + segment SHA-256s verified; raw sha256 "
          f"{sha256(raw)[:16]}…)")
    return raw


def read_verified_pkg(rel_path, expected_sha, what):
    path = ROOT / rel_path
    if not path.exists():
        fail(f"{what}: committed package {rel_path} is missing")
    data = path.read_bytes()
    got = sha256(data)
    if got != expected_sha:
        fail(f"{what}: {rel_path} has SHA-256 {got}, expected "
             f"{expected_sha} — refusing to stage from an "
             f"unverified package")
    return data


def build_ultra14_raw(model, stock_rel, ultra150_rel, workdir,
                      stock_raw, ultra150_raw):
    """Build the v1.4.x ULTRA image with the oracle and verify
    every segment the CI gates consume against the shipped
    image (see the module docstring for why the ROFS is the
    v1.5.0 generation and why that is safe here). Returns the
    verified raw image."""
    cfg = bu.MODELS[model]
    bounds = cfg["bounds"]
    out_pkg = Path(workdir) / f"ultra14_{model}.bin"
    proc = subprocess.run(
        [sys.executable, str(ROOT / "decomp" / "tools" /
                             "verify_ultra_oracle.py"),
         "--model", model, "--stock", str(ROOT / stock_rel),
         "--profile", "ultra14",
         "--rofs-assets-from", str(ROOT / ultra150_rel),
         "--out", str(out_pkg)],
        capture_output=True, text=True)
    if proc.returncode != 0:
        tail = (proc.stdout + proc.stderr).strip().splitlines()
        fail(f"{model}: oracle ultra14 build failed: "
             f"{tail[-1] if tail else 'no output'}")
    try:
        raw = bu.unpack(out_pkg.read_bytes(), bu.key_iv(), bounds)
    except Exception as exc:
        fail(f"{model}: oracle ultra14 build does not unpack "
             f"cleanly: {exc}")
    cm4_sha = sha256(raw[bounds[1]:bounds[2]])
    if cm4_sha != ULTRA14_CM4_SHA[model]:
        fail(f"{model}: oracle ultra14 CM4 segment has SHA-256 "
             f"{cm4_sha}, expected the shipped v1.4.x segment "
             f"{ULTRA14_CM4_SHA[model]} — refusing to stage an "
             f"unverified v1.4.x image")
    if raw[bounds[0]:bounds[1]] != stock_raw[bounds[0]:bounds[1]]:
        fail(f"{model}: oracle ultra14 DSP0 segment differs "
             f"from stock — refusing to stage it")
    try:
        records = nv.parse_records(raw, bounds)
        records150 = nv.parse_records(ultra150_raw, bounds)
    except Exception as exc:
        fail(f"{model}: NVDM record parse failed: {exc}")
    changed = {k for k in set(records) | set(records150)
               if records.get(k) != records150.get(k)}
    if changed != {bu.VERSION_RECORD}:
        fail(f"{model}: ultra14 NVDM record diff vs v1.5.0 is "
             f"{changed}, expected only the FC06 version record")
    expected_tag = cfg["stock_tag"] + b".ULTRA"
    if records[bu.VERSION_RECORD] != expected_tag:
        fail(f"{model}: ultra14 FC06 record is "
             f"{records[bu.VERSION_RECORD]!r}, expected "
             f"{expected_tag!r}")
    print(f"staged v1.4.x image for {model}: CM4 SHA-256 verified "
          f"against the shipped segment; DSP0 == stock; NVDM == "
          f"v1.5.0 records except FC06 (tag "
          f"{expected_tag.decode()}); ROFS is the v1.5.0 chime "
          f"generation (14 encodes differ from shipped v1.4.x, "
          f"catalogue §7) — no CI gate reads the v1.4.x ROFS")
    return raw


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=
                                 argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dir", required=True,
                    help="corpus directory to stage into")
    ap.add_argument("--for", dest="audience",
                    choices=("verify", "custom"), required=True,
                    help="verify: the six raws the segment gates + "
                         "reference checks consume; custom: the "
                         "stock raws + stock packages the "
                         "independent custom build consumes")
    args = ap.parse_args()

    corpus = Path(args.dir)
    corpus.mkdir(parents=True, exist_ok=True)
    try:
        kv = bu.key_iv()
    except Exception as exc:
        fail(f"FOTA key/IV unavailable: {exc}")

    staged = []
    models = CUSTOM_MODELS if args.audience == "custom" else MODELS
    with tempfile.TemporaryDirectory(prefix="stage-corpus-") as td:
        for model in models:
            cfg = bu.MODELS[model]
            tag = cfg["stock_tag"].decode()
            stock_rel = f"public/firmware/{tag}_fota.bin"
            ultra150_rel = f"public/firmware/ultra-v150/{tag}_ultra_fota.bin"

            stock_pkg = read_verified_pkg(
                stock_rel, cfg["stock_sha"], f"{model} stock")
            stock_raw = stage_raw(
                corpus, kv, model, stock_pkg,
                f"unpacked_{tag}_fota.bin.raw", stock_rel)
            staged.append(f"unpacked_{tag}_fota.bin.raw")

            if args.audience == "custom":
                (corpus / f"{tag}_fota.bin").write_bytes(stock_pkg)
                staged.append(f"{tag}_fota.bin")
                print(f"staged {tag}_fota.bin  (stock package, "
                      f"SHA-256 verified above)")
                continue

            ultra150_pkg = read_verified_pkg(
                ultra150_rel, ULTRA150_SHA[model],
                f"{model} ULTRA v1.5.0")
            ultra150_raw = stage_raw(
                corpus, kv, model, ultra150_pkg,
                f"unpacked_{tag}_ultra_v150_fota.bin.raw",
                ultra150_rel)
            staged.append(f"unpacked_{tag}_ultra_v150_fota.bin.raw")

            if args.audience == "verify":
                raw14 = build_ultra14_raw(
                    model, stock_rel, ultra150_rel, td,
                    stock_raw, ultra150_raw)
                name14 = f"unpacked_{tag}_ultra_fota.bin.raw"
                (corpus / name14).write_bytes(raw14)
                print(f"staged {name14}  (oracle ultra14 build, "
                      f"segment-verified as above; raw sha256 "
                      f"{sha256(raw14)[:16]}…)")
                staged.append(name14)

    print(f"Corpus staged into {corpus}: {len(staged)} files "
          f"({', '.join(staged)}).")
    if args.audience == "verify":
        print("All segment-gate baselines (stock / ultra v1.4.x / "
              "ultra150) and the native-form check images are "
              "covered — no gate needs to skip.")
    else:
        print("All custom-build inputs (stock packages + stock "
              "raws only — the independent build has no ULTRA "
              "inputs) are covered.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
