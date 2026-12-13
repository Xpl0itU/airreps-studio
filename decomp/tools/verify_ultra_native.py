#!/usr/bin/env python3
"""Byte-level verifier for the ULTRA native-form landing (Task R).

For every patch-site function of the ULTRA delta catalogue
(docs/ultra-delta-catalogue.md §3.1–§3.3), two source forms live in
the decomp source tree (decomp/src/ultra/, folded in from the former
decomp/ultra-native/ tree):

  src/ultra/<model>/stock/func_<addr>.S     the STOCK form — the promotion candidate.
                                Assembled and linked at the function's
                                real flash VMA, it must reproduce the
                                stock image span (code + literal pool)
                                byte-for-byte. This is the asm-exact
                                promotion gate for these functions; the
                                batch pipeline (decomp/tools/pipeline.py)
                                cannot express it because these are
                                non-leaf functions with external BL calls
                                and literal pools (its object-only path
                                has no VMA and no relocation resolution).
  src/ultra/<model>/native/<name>__<addr>.S
                                the NATIVE ULTRA form — the same function
                                as it is written in our own source system
                                with the ULTRA behaviour in it. Assembled
                                the same way, it must reproduce the
                                shipped ULTRA image bytes over the whole
                                function span (popup / swipe), or, for the
                                gate stub, exactly the patch layer's
                                replacement bytes at the site.

Cross-checks (--full):
  * the same spans in packages built by the verification oracle
    (decomp/tools/verify_ultra_oracle.py, profile ultra14, both
    models) must equal the native forms;
  * the same spans in the established from-source ultra150 packages in
    the firmware corpus must equal the native forms.

Images are the verified unpacked plaintexts in the firmware corpus
(~/workspace/airreps/firmware/unpacked_*.raw). Nothing here touches
hardware; outputs are comparisons only.

Usage:
  verify_ultra_native.py [--full] [--keep-build]
"""
import argparse
import os
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
NATIVE_ROOT = DECOMP / "src" / "ultra"
WORK = DECOMP.parent
CORPUS = Path(os.environ.get(
    "AIRREPS_FIRMWARE_DIR",
    str(Path.home() / "workspace/airreps/firmware")))


def _resolve_tc_bin():
    """Same resolution as pipeline.py: AIRREPS_TC13_BIN (CI) -> the
    local decomp-tools layout -> PATH. See pipeline._resolve_tc_bin."""
    env = os.environ.get("AIRREPS_TC13_BIN")
    if env:
        return Path(env)
    local = (Path.home() / "workspace/airreps/decomp-tools"
             / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin")
    if local.exists():
        return local
    import shutil
    found = shutil.which("arm-none-eabi-objdump")
    return Path(found).parent if found else local


TC = _resolve_tc_bin()
AS = str(TC / "arm-none-eabi-as")
LD = str(TC / "arm-none-eabi-ld")
OBJCOPY = str(TC / "arm-none-eabi-objcopy")

RAW0 = 0x08122000  # raw-image offset 0 == flash 0x08122000

# External symbols referenced by the .S sources, per model:
# name -> flash address. (Thumb code addresses are stored odd in
# pointers, but BL/B.W targets are the even execution addresses.)
EXTERN = {
    "865": {
        "nvkey_read__081e63e0": 0x081E63E0,
        "log_print__08309260": 0x08309260,
        "apple_mode_gate__08263b0c": 0x08263B0C,
        "popup_conditional_query__08259d58": 0x08259D58,
        "fn_0820e47c": 0x0820E47C,
        "fn_0820e268": 0x0820E268,
        "fn_08225e6c": 0x08225E6C,
        "vp_request__08256ac0": 0x08256AC0,
    },
    "705": {
        "nvkey_read__081e63d8": 0x081E63D8,
        "log_print__08302348": 0x08302348,
        "apple_mode_gate__0825fd84": 0x0825FD84,
        "popup_conditional_query__0825686c": 0x0825686C,
        "fn_0820e45c": 0x0820E45C,
        "fn_0820e248": 0x0820E248,
        "fn_08225e4c": 0x08225E4C,
        "vp_request__082535e0": 0x082535E0,
    },
    "605": {
        "nvkey_read__081e6418": 0x081E6418,
        "log_print__08305298": 0x08305298,
        "apple_mode_gate__08261ee0": 0x08261EE0,
        "popup_conditional_query__082588d4": 0x082588D4,
        "fn_0820ef7c": 0x0820EF7C,
        "fn_0820ed68": 0x0820ED68,
        "fn_08226978": 0x08226978,
        "vp_request__08254fd4": 0x08254FD4,
    },
}

# Function spans: (model, stock source, native source, flash addr,
# span length in bytes, mode). mode "span": native assembly must equal
# the ULTRA image over the whole span. mode "stub": the native form is
# the 4-byte ULTRA entry stub; it must equal the ULTRA bytes at the
# site (the remaining stock span stays as residue until the
# whole-segment build — see README.md).
FUNCTIONS = [
    ("865", "func_08263b0c.S", "apple_mode_gate__08263b0c.S", 0x08263B0C, 88, "stub"),
    ("865", "func_0825cdb4.S", "popup_is_enabled__0825cdb4.S", 0x0825CDB4, 116, "span"),
    ("865", "func_0825ce28.S", "popup_mode_is_conditional__0825ce28.S", 0x0825CE28, 88, "span"),
    ("865", "func_0824fe24.S", "volume_swipe_prompts__0824fe24.S", 0x0824FE24, 92, "span"),
    ("705", "func_0825fd84.S", "apple_mode_gate__0825fd84.S", 0x0825FD84, 88, "stub"),
    ("705", "func_082597c8.S", "popup_is_enabled__082597c8.S", 0x082597C8, 124, "span"),
    ("705", "func_08259844.S", "popup_mode_is_conditional__08259844.S", 0x08259844, 88, "span"),
    ("705", "func_0824c944.S", "volume_swipe_prompts__0824c944.S", 0x0824C944, 92, "span"),
    ("605", "func_08261ee0.S", "apple_mode_gate__08261ee0.S", 0x08261EE0, 88, "stub"),
    ("605", "func_0825b864.S", "popup_is_enabled__0825b864.S", 0x0825B864, 116, "span"),
    ("605", "func_0825b8d8.S", "popup_mode_is_conditional__0825b8d8.S", 0x0825B8D8, 88, "span"),
    ("605", "func_0824e2cc.S", "volume_swipe_prompts__0824e2cc.S", 0x0824E2CC, 92, "span"),
]

# NOTE on generations: the corpus files named unpacked_*_ultra_fota.bin.raw
# are the v1.4.x-era ULTRA (NVDM tag "...ULTRA"), NOT v1.5.0. The baseline
# "ultra" images below are therefore unpacked here from the shipped
# v1.5.0 packages preserved in public/firmware/ultra-v150/ (upstream
# v1.9.0 replaced the top-level *_ultra_fota.bin packages with ULTRA
# v1.6.0); the v1.4.x corpus raws are kept as a second reference
# because the §3 code patches are byte-identical across generations
# (catalogue §7), so the native forms must match both.
IMAGES = {
    ("865", "stock"): CORPUS / "unpacked_V310.1.865.10_fota.bin.raw",
    ("865", "ultra14"): CORPUS / "unpacked_V310.1.865.10_ultra_fota.bin.raw",
    ("705", "stock"): CORPUS / "unpacked_V310.1.705.59_fota.bin.raw",
    ("705", "ultra14"): CORPUS / "unpacked_V310.1.705.59_ultra_fota.bin.raw",
    # S605 has no v1.4.x generation (ULTRA supports it only from
    # v1.5.0 — catalogue §12), so there is no ultra14 image for it;
    # the checks below skip that cross-check when it is absent.
    ("605", "stock"): CORPUS / "unpacked_V310.1.605.27_fota.bin.raw",
}
ULTRA150_PKG = {
    "865": WORK / "public/firmware/ultra-v150/V310.1.865.10_ultra_fota.bin",
    "705": WORK / "public/firmware/ultra-v150/V310.1.705.59_ultra_fota.bin",
    "605": WORK / "public/firmware/ultra-v150/V310.1.605.27_ultra_fota.bin",
}

# Raw-image base per model: the flash address raw offset 0 maps to
# inside the CM4 region. 865/705 share the layout (RAW0); the 605
# image's longer DSP0 (0xBE000) shifts its base.
RAW0_BY_MODEL = {"865": RAW0, "705": RAW0, "605": 0x0810C000}


def assemble_at_vma(src: Path, vma: int, model: str, workdir: Path) -> bytes:
    """Assemble one .S and link it at its real flash address so that
    external BL targets and pc-relative pool offsets encode exactly as
    in the firmware image. Returns the .text bytes."""
    obj = workdir / (src.stem + ".o")
    elf = workdir / (src.stem + ".elf")
    out = workdir / (src.stem + ".bin")
    r = subprocess.run([AS, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
                        "-o", str(obj), str(src)], capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"as failed for {src.name}: {r.stderr.strip()}")
    assigns = "\n".join(f"{name} = {addr:#x};" for name, addr in EXTERN[model].items())
    script = workdir / (src.stem + ".ld")
    script.write_text(
        f"{assigns}\nSECTIONS {{\n"
        f"  .text {vma:#x} : {{ *(.text) *(.text.*) }}\n"
        f"  /DISCARD/ : {{ *(.ARM.attributes) *(.comment) *(.note*) }}\n}}\n")
    r = subprocess.run([LD, "-T", str(script), "-o", str(elf), str(obj)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"ld failed for {src.name}: {r.stderr.strip()}")
    r = subprocess.run([OBJCOPY, "-O", "binary", str(elf), str(out)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"objcopy failed for {src.name}: {r.stderr.strip()}")
    return out.read_bytes()


def span(image: bytes, addr: int, n: int, model: str = "865") -> bytes:
    base = RAW0_BY_MODEL[model]
    return image[addr - base: addr - base + n]


def diff_summary(a: bytes, b: bytes) -> str:
    if a == b:
        return "identical"
    n = min(len(a), len(b))
    diffs = [i for i in range(n) if a[i] != b[i]]
    first = f"+0x{diffs[0]:X}" if diffs else "none (length only)"
    return f"len {len(a)} vs {len(b)}; {len(diffs)}/{n} bytes differ; first at {first}"


def check(label: str, got: bytes, want: bytes) -> bool:
    ok = got == want
    print(f"  [{'PASS' if ok else 'FAIL'}] {label}: {diff_summary(got, want)}")
    return ok


def load_keys_env() -> dict:
    env = dict(os.environ)
    keys = WORK / "fota-keys.env"
    if keys.exists():
        for line in keys.read_text().splitlines():
            line = line.strip()
            if line.startswith("export "):
                line = line[7:]
            if "=" in line and not line.startswith("#"):
                k, v = line.split("=", 1)
                env[k.strip()] = v.strip().strip('"').strip("'")
    return env


def unpack_package(pkg: Path, model: str) -> bytes:
    """Unpack a FOTA package with the project's proven tooling
    (decomp/tools/verify_ultra_oracle.py's unpack, keys from env only)."""
    sys.path.insert(0, str(HERE))
    os.environ.update({k: v for k, v in load_keys_env().items()
                       if k.startswith("FOTA_")})
    import verify_ultra_oracle as bu  # noqa: E402
    cfg = bu.MODELS[model]
    return bu.unpack(pkg.read_bytes(), bu.key_iv(), cfg["bounds"])


def build_ultra_unpacked(model: str, workdir: Path) -> bytes:
    """Run the verification oracle (decomp/tools/verify_ultra_oracle.py,
    ultra14 profile: every port except MagicPairing, whose module
    build needs the GCC 15.2 fingerprint toolchain) and return its
    unpacked raw image. The three code patches verified here are
    identical in ultra14 and ultra150 (catalogue §7)."""
    env = load_keys_env()
    stock_pkg = {
        "865": WORK / "public/firmware/V310.1.865.10_fota.bin",
        "705": WORK / "public/firmware/V310.1.705.59_fota.bin",
    }[model]
    ultra_pkg = {
        "865": WORK / "public/firmware/ultra-v150/V310.1.865.10_ultra_fota.bin",
        "705": WORK / "public/firmware/ultra-v150/V310.1.705.59_ultra_fota.bin",
    }[model]
    out_pkg = workdir / f"ultra14_{model}.bin"
    out_raw = workdir / f"ultra14_{model}.raw"
    r = subprocess.run(
        [sys.executable, str(HERE / "verify_ultra_oracle.py"),
         "--model", model, "--stock", str(stock_pkg), "--profile", "ultra14",
         "--rofs-assets-from", str(ultra_pkg),
         "--out", str(out_pkg), "--unpacked-out", str(out_raw)],
        capture_output=True, text=True, env=env)
    if r.returncode != 0:
        raise RuntimeError(f"verify_ultra_oracle.py failed for {model}: {r.stdout} {r.stderr}")
    return out_raw.read_bytes()


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--full", action="store_true",
                    help="also cross-check the native forms against "
                         "build_ultra.py ultra14 builds and the corpus "
                         "from-source ultra150 packages")
    ap.add_argument("--keep-build", action="store_true")
    args = ap.parse_args()

    images = {k: p.read_bytes() for k, p in IMAGES.items()}
    for model in ("865", "705", "605"):
        images[(model, "ultra")] = unpack_package(ULTRA150_PKG[model], model)
    results = []
    (DECOMP / "build").mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=DECOMP / "build") as td:
        wd = Path(td)
        built = {}
        fromsrc = {}
        if args.full:
            for model in ("865", "705"):
                built[model] = build_ultra_unpacked(model, wd)
                tag = "V310.1.865.10" if model == "865" else "V310.1.705.59"
                fromsrc[model] = unpack_package(
                    CORPUS / f"{tag}_ultra150_fromsrc_fota.bin", model)
        for model, stock_name, native_name, addr, span_len, mode in FUNCTIONS:
            print(f"{model} function at 0x{addr:08X} (span {span_len} B, {mode}):")
            stock_src = NATIVE_ROOT / model / "stock" / stock_name
            native_src = NATIVE_ROOT / model / "native" / native_name
            stock_bytes = assemble_at_vma(stock_src, addr, model, wd)
            results.append(check(
                f"stock form  == stock image span",
                stock_bytes, span(images[(model, "stock")], addr, span_len, model)))
            native_bytes = assemble_at_vma(native_src, addr, model, wd)
            if mode == "stub":
                results.append(check(
                    f"native stub == ULTRA v1.5.0 bytes at site",
                    native_bytes, span(images[(model, "ultra")], addr, len(native_bytes), model)))
                if (model, "ultra14") in images:
                    results.append(check(
                        f"native stub == ULTRA v1.4.x bytes at site",
                        native_bytes, span(images[(model, "ultra14")], addr, len(native_bytes), model)))
                results.append(check(
                    f"native stub == patch-layer replacement bytes",
                    native_bytes, bytes.fromhex("01207047")))
            else:
                results.append(check(
                    f"native form == ULTRA v1.5.0 image span",
                    native_bytes, span(images[(model, "ultra")], addr, span_len, model)))
                if (model, "ultra14") in images:
                    results.append(check(
                        f"native form == ULTRA v1.4.x image span",
                        native_bytes, span(images[(model, "ultra14")], addr, span_len, model)))
                if args.full and model in built:
                    results.append(check(
                        f"native form == oracle (ultra14) span",
                        native_bytes, span(built[model], addr, span_len, model)))
                    if fromsrc[model] is not None:
                        results.append(check(
                            f"native form == from-source ultra150 span",
                            native_bytes, span(fromsrc[model], addr, span_len, model)))
    print(f"\n{sum(results)}/{len(results)} checks PASS")
    return 0 if all(results) else 1


if __name__ == "__main__":
    sys.exit(main())
