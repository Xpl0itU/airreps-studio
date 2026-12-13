#!/usr/bin/env python3
"""VERIFICATION ORACLE — NOT the build. (Moved here 2026-12-13, Task AD.)

This file is the former scripts/magicpairing/build_magicpairing.py,
demoted to an oracle: it reproduces the SHIPPED patch form of the
MagicPairing module (fixed slot carve + branch hooks + trampolines +
pointer writes, applied to a stock image) so the source build of
record — decomp/tools/build_segment.py, which compiles the module
from decomp/src/magicpairing/ and places it and its hook/pointer
sections through the segment link, never writing patch bytes — can
be diffed against the shipped form. Do not build firmware with this
file. The module's C sources live in decomp/src/magicpairing/ (they
are the same sources both builds compile). Its --did-apple-vendor
byte write is likewise oracle-only: in the source build the DID
vendor value is a source data definition
(decomp/src/ultra/did_legacy_vendor.S + targets data), placed by
the link when the profile enables it.

Original header follows.

Reconstructed build for the MagicPairing (iCloud Connect) firmware patch.

Upstream v1.5.0 shipped the patched ULTRA packages and the patch sources
(magicpairing.c / siv_crypto.c / trampoline.S / airoha_targets.h / linker
scripts) but no build script (analysis finding F1). This script reconstructs
that missing step. It was reverse-engineered from the shipped v1.5.0
binaries; see docs/icloud-connect-analysis.md (F1) for the full report.

Toolchain (identified by binary fingerprinting, 2026-12-12):
  Arm GNU Toolchain GCC 15.2.x, flags:
    -mcpu=cortex-m4 -mthumb -Os -fno-builtin -ffreestanding
    -ffunction-sections -fdata-sections
  Other GCC versions (10.3/12.2/13.2/14.2 tested) produce measurably
  different code for several functions. Set MP_GCC to the gcc binary path
  if it is not on PATH.

Build pipeline:
  1. Compile magicpairing.c, siv_crypto.c, trampoline.S (-DTARGET_865/705).
  2. Link at the model module base with an explicit section order
     (the shipped layout: siv_crypto sections first, then magicpairing,
     then the trampolines, then .rodata — see LINK_ORDER below; the stock
     airoha_*.ld scripts only say *(.text*) *(.rodata*) and do not by
     themselves reproduce the shipped order).
  3. objcopy to binary and pad with 0xFF (erased-flash value) to the full
     0x1F80 module slot.
  4. Apply the patch set to a base CM4 image:
       - module image written at the module base,
       - B.W / BL hook branches (encoded from the linked symbol table),
       - the bt_gap_get_link_key literal-pool pointer (u32 = symbol|1),
       - the two ATCI registration-table handler fields whose stock
         handlers lived inside the overwritten region (AT+ENVDM, AT+EVIB)
         redirected to mp_atci_stub (u32 = symbol|1). (Finding F8,
         characterised during this reconstruction.)

Options:
  --diagnostics       build the module with -DMP_DIAGNOSTICS (design
                      P6: provisioning events mirrored to NVKEY 0xFC21;
                      analysis builds only, never for release)
  --did-apple-vendor  additionally apply the DID data patch (design
                      P5): the legacy minimal PnP record's VendorId
                      byte 0x94 (Airoha) -> 0x4C (Apple) at
                      DID_LEGACY_VENDOR_BYTE_ADDR per model (see
                      airoha_targets.h). Opt-in: the full PnP record
                      already presents 0x004C; whether a host ever
                      reads the legacy record is capture-level
                      knowledge, so shipped parity is the default.

Subcommands:
  build   compile+link only, emit module_<model>.bin (+ symbol map)
  patch   build (unless --module given) and apply the patch set to --base
  verify  build+patch and byte-compare against --shipped, printing a
          classified diff report (module region / hook sites / elsewhere)
  repack  splice a patched CM4 segment into a copy of a FOTA package
          (needs FOTA_KEY_HEX / FOTA_IV_HEX in the environment — the same
          env contract as the other builders; values are never printed)

Nothing here flashes anything; outputs are files only.
"""

import argparse
import json
import os
import struct
import subprocess
import sys
import tempfile

MODULE_LEN = 0x1F80
CM4_BASE = 0x081CA000

MODELS = {
    "865": {
        "define": "TARGET_865",
        "module_base": 0x0822F300,
        # branch hooks: flash site -> (symbol, link?)
        "branches": [
            (0x0825AA72, "mp_aacp_hook_trampoline", False),   # B.W
            (0x0825BAE0, "mp_aws_rx_trampoline", False),      # B.W
            (0x0825F67C, "mp_ble_adv_encrypt", False),        # B.W
            (0x0825AE30, "mp_aacp_send_0031_hook", True),     # BL
            (0x0825AFC8, "mp_init_hook", True),               # BL
            (0x0827B5F0, "mp_write_info_rsp_hi", True),       # BL
        ],
        # u32 pointer patches: flash addr -> symbol (stored as symbol|1)
        "pointers": [
            (0x0821E724, "mp_gap_get_link_key"),  # literal-pool entry
            (0x083118D0, "mp_atci_stub"),         # ATCI table: AT+ENVDM handler
            (0x08311950, "mp_atci_stub"),         # ATCI table: AT+EVIB handler
        ],
        # DID legacy-record VendorId byte (design P5, opt-in patch):
        # (flash addr, stock byte, patched byte)
        "did_vendor": (0x0832938D, 0x94, 0x4C),
    },
    "705": {
        "define": "TARGET_705",
        "module_base": 0x0822F2E0,
        "branches": [
            (0x08257526, "mp_aacp_hook_trampoline", False),   # B.W
            (0x0825851C, "mp_aws_rx_trampoline", False),      # B.W
            (0x0825BD64, "mp_ble_adv_encrypt", False),        # B.W
            (0x082578DC, "mp_aacp_send_0031_hook", True),     # BL
            (0x08257A06, "mp_init_hook", True),               # BL
            (0x08277868, "mp_write_info_rsp_hi", True),       # BL
        ],
        "pointers": [
            (0x0821E704, "mp_gap_get_link_key"),  # literal-pool entry
            (0x08309A54, "mp_atci_stub"),         # ATCI table: AT+ENVDM handler
            (0x08309AD4, "mp_atci_stub"),         # ATCI table: AT+EVIB handler
        ],
        "did_vendor": (0x08321289, 0x94, 0x4C),
    },
}

# Shipped section order inside the module (recovered from the binaries).
# siv_crypto.o sections in object order, then magicpairing.o, then the
# trampoline .text, then .rodata. mp_handle_msg1/msg3 have no section of
# their own in the shipped build: they are inlined into mp_l2cap_cid30_cb.
LINK_ORDER = [
    ".text.xor16", ".text.gf128_dbl", ".text.mp_memcpy", ".text.mp_memset",
    ".text.mp_memcmp", ".text.mp_is_all_zero", ".text.mp_aes128_ecb",
    ".text.aes128_cmac", ".text.s2v_no_ad", ".text.s2v_no_ad_large",
    ".text.aes_ctr_siv",
    ".text.mp_aes_siv_encrypt", ".text.mp_aes_siv_decrypt",
    ".text.mp_kdf1_ratchet", ".text.mp_kdf2_siv_key", ".text.mp_kdf3_link_key",
    ".text.mp_derive_ble_rpa",
    ".text.mp_get_state", ".text.mp_save_nv", ".text.mp_send_aacp_keys",
    ".text.mp_gen_nonzero_16", ".text.mp_rotate_ble_rpa",
    ".text.mp_send_cid30*", ".text.mp_send_status",
    ".text.mp_handle_msg1", ".text.mp_handle_msg3", ".text.mp_l2cap_cid30_cb",
    ".text.mp_aacp_handle_ext", ".text.mp_aacp_send_0031_hook",
    ".text.mp_aws_rx_handle", ".text.mp_init_hook",
    ".text.mp_write_info_rsp_hi", ".text.mp_gap_get_link_key",
    ".text.mp_ble_adv_encrypt", ".text.mp_atci_stub",
    ".text",
]

CFLAGS = [
    "-mcpu=cortex-m4", "-mthumb", "-Os", "-fno-builtin", "-ffreestanding",
    "-ffunction-sections", "-fdata-sections", "-Wall",
]

HERE = os.path.dirname(os.path.abspath(__file__))
# The module's C sources live in the decomp source tree (both the
# oracle and the source build of record compile them from there).
MP_SRC = os.path.join(os.path.dirname(HERE), "src", "magicpairing")
REPO_SCRIPTS = os.path.join(os.path.dirname(os.path.dirname(HERE)), "scripts")


def find_tool(name):
    """Resolve an arm-none-eabi tool: MP_GCC dir first, then PATH."""
    env = os.environ.get("MP_GCC")
    candidates = []
    if env:
        candidates.append(os.path.join(os.path.dirname(env), name))
    candidates.append(name)
    for cand in candidates:
        try:
            out = subprocess.run([cand, "--version"], capture_output=True,
                                 text=True, timeout=15)
            if out.returncode == 0:
                return cand, out.stdout.splitlines()[0] if out.stdout else ""
        except (OSError, subprocess.TimeoutExpired):
            continue
    return None, ""


def linker_script(module_base):
    order = "\n        ".join(f"*({s})" for s in LINK_ORDER)
    return f"""MEMORY {{
    MP_FLASH (rx) : ORIGIN = {module_base:#x}, LENGTH = {MODULE_LEN:#x}
}}
SECTIONS {{
    .text {module_base:#x} : {{
        {order}
        *(.rodata*)
        . = ALIGN(4);
    }} > MP_FLASH
    /DISCARD/ : {{ *(.ARM.exidx*) *(.ARM.attributes*) *(.comment*) *(.note*) }}
}}
"""


def build_module(model, workdir, diagnostics=False):
    """Compile + link the patch module. Returns (module_bytes, symbols)."""
    cfg = MODELS[model]
    gcc, ver = find_tool("arm-none-eabi-gcc")
    if not gcc:
        raise SystemExit("arm-none-eabi-gcc not found (set MP_GCC=/path/to/arm-none-eabi-gcc)")
    if "15.2" not in ver:
        print(f"warning: toolchain is '{ver}'; the shipped binaries were "
              f"built with GCC 15.2.x — expect codegen differences",
              file=sys.stderr)
    objcopy = find_tool("arm-none-eabi-objcopy")[0]
    nm = find_tool("arm-none-eabi-nm")[0]
    flags = CFLAGS + [f"-D{cfg['define']}", f"-I{MP_SRC}"]
    if diagnostics:
        flags.append("-DMP_DIAGNOSTICS")
    objs = []
    for src in ("magicpairing.c", "siv_crypto.c", "trampoline.S"):
        obj = os.path.join(workdir, src + ".o")
        run([gcc] + flags + ["-c", os.path.join(MP_SRC, src), "-o", obj])
        objs.append(obj)
    ld = os.path.join(workdir, "module.ld")
    with open(ld, "w") as f:
        f.write(linker_script(cfg["module_base"]))
    elf = os.path.join(workdir, "module.elf")
    # siv_crypto.o first: its sections head the shipped layout (LINK_ORDER
    # pins the exact order regardless; object order is belt-and-braces).
    run([gcc, "-T", ld, objs[1], objs[0], objs[2], "-nostdlib",
         "-Wl,--build-id=none", "-o", elf])
    raw = os.path.join(workdir, "module.raw")
    run([objcopy, "-O", "binary", elf, raw])
    with open(raw, "rb") as f:
        content = f.read()
    if len(content) > MODULE_LEN:
        raise SystemExit(f"module content {len(content):#x} exceeds slot {MODULE_LEN:#x}")
    module = content + b"\xff" * (MODULE_LEN - len(content))
    symbols = {}
    out = subprocess.run([nm, elf], capture_output=True, text=True).stdout
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 3:
            symbols[parts[2]] = int(parts[0], 16)
    return module, symbols


def encode_branch(site, target, link):
    """Encode a Thumb-2 B.W (link=False) or BL (link=True) at `site`."""
    offset = target - (site + 4)
    if offset % 2 or not (-0x1000000 <= offset < 0x1000000):
        raise ValueError(f"branch out of range: {site:#x} -> {target:#x}")
    imm = offset & 0x1FFFFFF
    s = (imm >> 24) & 1
    i1 = (imm >> 23) & 1
    i2 = (imm >> 22) & 1
    imm10 = (imm >> 12) & 0x3FF
    imm11 = (imm >> 1) & 0x7FF
    # J1 = NOT(I1 XOR S), J2 = NOT(I2 XOR S) (ARM ARM, Thumb-2 B.W/BL T1/T4)
    hw1 = 0xF000 | (s << 10) | imm10
    j1 = (~(i1 ^ s)) & 1
    j2 = (~(i2 ^ s)) & 1
    if link:  # BL T1: hw2 = 11 J1 1 J2 imm11
        hw2 = 0xD000 | (j1 << 13) | (j2 << 11) | imm11
    else:     # B.W T4: hw2 = 10 J1 1 J2 imm11
        hw2 = 0x9000 | (j1 << 13) | (j2 << 11) | imm11
    return struct.pack("<HH", hw1, hw2)


def apply_patches(base_cm4, model, module, symbols, did_apple_vendor=False):
    """Return a patched copy of the base CM4 image (bytes)."""
    cfg = MODELS[model]
    img = bytearray(base_cm4)
    moff = cfg["module_base"] - CM4_BASE
    img[moff:moff + MODULE_LEN] = module
    for site, sym, link in cfg["branches"]:
        if sym not in symbols:
            raise SystemExit(f"missing symbol {sym}")
        enc = encode_branch(site, symbols[sym] & ~1, link)
        img[site - CM4_BASE:site - CM4_BASE + 4] = enc
    for addr, sym in cfg["pointers"]:
        if sym not in symbols:
            raise SystemExit(f"missing symbol {sym}")
        struct.pack_into("<I", img, addr - CM4_BASE, symbols[sym] | 1)
    if did_apple_vendor:
        addr, stock, new = cfg["did_vendor"]
        if img[addr - CM4_BASE] != stock:
            raise SystemExit(f"DID vendor byte at {addr:#x} is "
                             f"{img[addr - CM4_BASE]:#04x}, expected stock "
                             f"{stock:#04x} — refusing to patch blind")
        img[addr - CM4_BASE] = new
    return bytes(img)


def diff_ranges(a, b):
    ranges = []
    start = None
    for i, (x, y) in enumerate(zip(a, b)):
        if x != y and start is None:
            start = i
        elif x == y and start is not None:
            ranges.append((start, i))
            start = None
    if start is not None:
        ranges.append((start, min(len(a), len(b))))
    return ranges


def cmd_build(args):
    with tempfile.TemporaryDirectory() as td:
        module, symbols = build_module(args.model, td,
                                       diagnostics=args.diagnostics)
    out = args.out or f"module_{args.model}.bin"
    with open(out, "wb") as f:
        f.write(module)
    print(f"module written: {out} ({len(module)} bytes, "
          f"{sum(1 for b in module if b != 0xFF)} non-fill bytes)")
    for name in sorted(symbols):
        if name.startswith("mp_"):
            print(f"  {name} = {symbols[name]:#010x}")
    return 0


def _build_and_patch(args):
    with tempfile.TemporaryDirectory() as td:
        module, symbols = build_module(args.model, td,
                                       diagnostics=args.diagnostics)
    with open(args.base, "rb") as f:
        base = f.read()
    return apply_patches(base, args.model, module, symbols,
                          did_apple_vendor=args.did_apple_vendor), module, symbols


def cmd_patch(args):
    patched, _, _ = _build_and_patch(args)
    with open(args.out, "wb") as f:
        f.write(patched)
    print(f"patched CM4 written: {args.out} ({len(patched)} bytes)")
    return 0


def cmd_verify(args):
    patched, module, symbols = _build_and_patch(args)
    with open(args.shipped, "rb") as f:
        shipped = f.read()
    if len(patched) != len(shipped):
        print(f"LENGTH MISMATCH: patched {len(patched)} vs shipped {len(shipped)}")
        return 1
    cfg = MODELS[args.model]
    moff = cfg["module_base"] - CM4_BASE
    total_diff = sum(1 for x, y in zip(patched, shipped) if x != y)
    in_module = sum(1 for x, y in zip(patched[moff:moff + MODULE_LEN],
                                      shipped[moff:moff + MODULE_LEN]) if x != y)
    site_addrs = {s for s, _, _ in cfg["branches"]} | {a for a, _ in cfg["pointers"]}
    if args.did_apple_vendor:
        site_addrs.add(cfg["did_vendor"][0])
        did_off = cfg["did_vendor"][0] - CM4_BASE
        print(f"  DID data patch applied: byte at {cfg['did_vendor'][0]:#x} "
              f"is {patched[did_off]:#04x} (stock/shipped: "
              f"{shipped[did_off]:#04x}) — classified as a patch site")
    outside = [(s, e) for s, e in diff_ranges(patched, shipped)
               if not (moff <= s and e <= moff + MODULE_LEN)
               and not any(abs((CM4_BASE + s) - a) <= 4 for a in site_addrs)]
    print(f"total differing bytes: {total_diff} / {len(shipped)} "
          f"({100.0 * (len(shipped) - total_diff) / len(shipped):.2f}% identical)")
    print(f"  inside module region: {in_module} / {MODULE_LEN} differ "
          f"({100.0 * (MODULE_LEN - in_module) / MODULE_LEN:.2f}% identical)")
    print(f"  diff ranges outside module+hook sites: {len(outside)} "
          f"(must be 0 — patches touch nothing else)")
    for s, e in outside[:10]:
        print(f"    UNEXPECTED {CM4_BASE + s:#x}..{CM4_BASE + e:#x}")
    return 0 if not outside else 1


def cmd_repack(args):
    sys.path.insert(0, REPO_SCRIPTS)
    import unpack_tb  # scripts/unpack_tb.py: parser + AES helpers
    import lzma
    import hashlib

    kv = unpack_tb.key_from_env()
    if kv is None:
        raise SystemExit("FOTA_KEY_HEX / FOTA_IV_HEX not set in environment")
    key, iv = kv
    with open(args.package, "rb") as f:
        package = f.read()
    info = unpack_tb.parse_package(package)
    payload = unpack_tb.aes_cbc_decrypt(key, iv, package[0x1000:])
    raw = bytearray(lzma.decompress(payload, format=lzma.FORMAT_ALONE))
    with open(args.patched_cm4, "rb") as f:
        cm4 = f.read()
    # Mover srcOffsets are raw-image offsets + 0x1000 (payload descriptor).
    seg = info["movers"][1]
    start = seg["srcOffset"] - 0x1000
    if len(cm4) != seg["length"]:
        raise SystemExit(f"patched CM4 length {len(cm4)} != segment length {seg['length']}")
    raw[start:start + seg["length"]] = cm4
    raw = bytes(raw)
    hashes = b""
    for m in info["movers"]:
        s = m["srcOffset"] - 0x1000
        hashes += hashlib.sha256(raw[s:s + m["length"]]).digest()
    compressed = lzma.compress(
        raw, format=lzma.FORMAT_RAW,
        filters=[dict(id=lzma.FILTER_LZMA1, lc=3, lp=0, pb=2, dict_size=0x4000)])
    stream = struct.pack("<BIQ", 0x5D, 0x4000, len(raw)) + compressed
    body = unpack_tb.aes_cbc_encrypt(key, iv, stream + b"\xff" * (-len(stream) % 256))
    hdr = bytearray(package[:0x1000])
    struct.pack_into("<II", hdr, 0x106, 0x1000, len(body))
    hdr[0x16E:0x1EE] = hashes
    hdr[:32] = hashlib.sha256(bytes(hdr[0x100:]) + body).digest()
    with open(args.out, "wb") as f:
        f.write(bytes(hdr) + body)
    print(f"repacked package written: {args.out} ({0x1000 + len(body)} bytes)")
    return 0


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"command failed: {' '.join(cmd)}\n{r.stderr}")
    return r


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("build", "patch", "verify"):
        p = sub.add_parser(name)
        p.add_argument("--model", choices=sorted(MODELS), required=True)
        p.add_argument("--out")
        p.add_argument("--diagnostics", action="store_true",
                       help="build with -DMP_DIAGNOSTICS (design P6; "
                            "analysis builds only)")
        if name in ("patch", "verify"):
            p.add_argument("--base", required=True,
                           help="base CM4 image (e.g. previous ULTRA seg1)")
            p.add_argument("--did-apple-vendor", action="store_true",
                           help="also apply the DID legacy-record "
                                "VendorId data patch (design P5, opt-in)")
        if name == "verify":
            p.add_argument("--shipped", required=True,
                           help="shipped v1.5.0 CM4 image to compare against")
    p = sub.add_parser("repack")
    p.add_argument("--package", required=True)
    p.add_argument("--patched-cm4", required=True)
    p.add_argument("--out", required=True)
    args = ap.parse_args()
    return {"build": cmd_build, "patch": cmd_patch, "verify": cmd_verify,
            "repack": cmd_repack}[args.cmd](args)


if __name__ == "__main__":
    sys.exit(main())
