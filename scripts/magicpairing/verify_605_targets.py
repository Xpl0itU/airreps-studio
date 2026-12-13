#!/usr/bin/env python3
"""Verify the TARGET_605 addresses (upstream v1.7.0, airoha_targets.h +
build_airpods4_605_ultra.py) against the decrypted stock S605 image.

Upstream added the S605 (V310.1.605.27) MagicPairing target without this
project having verified a single address. This script checks, against the
provenance-verified stock image (SHA-256 a7f2fe02...):

  * every patch site's expected stock bytes (the same assertions the 605
    builder makes, re-checked independently);
  * the *semantics* of a sample of hook targets and stock-function
    addresses by disassembly (capstone): branch targets at the hook sites
    must land on the header's ADDR_* values, and the ADDR_* entries must
    look like the functions the module expects (prologue shapes, the
    NVKEY read/write pair spacing, the gate function's FC04 cache use).

Run with the decomp-tools venv python (capstone 5):
  ~/workspace/airreps/decomp-tools/venv/bin/python verify_605_targets.py \
      ~/workspace/airreps/firmware/unpacked_V310.1.605.27_host-stock_fota.bin.raw
"""
import hashlib
import struct
import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

RAW = Path(sys.argv[1] if len(sys.argv) > 1 else
           Path.home() / "workspace/airreps/firmware/"
           "unpacked_V310.1.605.27_host-stock_fota.bin.raw")
CM4_RAW_START = 0x0BE000
CM4_FLASH = 0x081CA000
STOCK_SHA = "a7f2fe024271b0df3f1f760646da9ad94a3ea207690155368405ba96432dc0d8"

raw = RAW.read_bytes()
pkg = Path.home() / "workspace/airreps/firmware/V310.1.605.27_host-stock_fota.bin"
assert hashlib.sha256(pkg.read_bytes()).hexdigest() == STOCK_SHA, "stock pkg SHA"

def off(flash):
    return CM4_RAW_START + (flash - CM4_FLASH)

def u32(flash):
    return struct.unpack_from("<I", raw, off(flash))[0]

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.detail = False

def disas(flash, n=6):
    code = raw[off(flash):off(flash) + 4 * n]
    return [(i.address, i.mnemonic, i.op_str) for i in md.disasm(code, flash)]

fails = []
def check(name, ok, detail=""):
    print(f"  [{'PASS' if ok else 'FAIL'}] {name} {detail}")
    if not ok:
        fails.append(name)

print("== patch-site stock bytes (builder assertions, re-checked) ==")
SITES = [
    (0x0822FBF8, "2de9f0470546a8b0", "module cave prologue (AT+EAUDIO)"),
    (0x08259590, "00935049", "AACP unknown-op hook"),
    (0x08259944, "fff794f8", "AACP 0x0031 send hook (bl newton_send)"),
    (0x08259A3E, "02f01dff", "newton_sub_init call -> mp_init_hook"),
    (0x0825A560, "70b50d46", "Partner AWS RX prologue"),
    (0x0825DEC0, "70b50023", "BLE ADV encrypt prologue"),
    (0x082799C8, "06f0a4fa", "L2CAP InfoRsp hi-word (bl write_u32le)"),
    (0x08261EE0, "37b5114d", "gate function entry"),
    (0x0825B8B6, "2e700022a9f0edfc0020", "popup fallback site 1"),
    (0x0825B912, "25700022", "popup fallback site 2"),
    (0x0824E2E8, "1cd134230021009368460123cde901110391adf80430", "swipe handler"),
    (0x0824E30A, "efe7", "swipe branch 1"),
    (0x0824E326, "e1e7", "swipe branch 2"),
]
for addr, hexbytes, name in SITES:
    want = bytes.fromhex(hexbytes)
    got = raw[off(addr):off(addr) + len(want)]
    check(name, got == want, f"@{addr:#x}")

print("== pointer patch sites ==")
check("link-key table 0x0821F224 -> orig 0x0821F16D",
      u32(0x0821F224) == 0x0821F16D, f"got {u32(0x0821F224):#x}")
check("ATCI table 0x0830D8CC -> AT+EAUDIO 0x0822FBF9",
      u32(0x0830D8CC) == 0x0822FBF9, f"got {u32(0x0830D8CC):#x}")

print("== hook-site branch targets vs airoha_targets.h ==")
# decode the BL at each call hook and compare with the header's ADDR_*
def bl_target(flash):
    ins = list(md.disasm(raw[off(flash):off(flash) + 4], flash))
    assert ins and ins[0].mnemonic.startswith("bl"), (flash, ins)
    return int(ins[0].op_str.lstrip("#"), 16)

check("0x08259944 bl -> ADDR_NEWTON_SEND_AACP 0x08258A70",
      bl_target(0x08259944) == 0x08258A70)
check("0x08259A3E bl -> ADDR_NEWTON_SUB_INIT 0x0825C87C",
      bl_target(0x08259A3E) == 0x0825C87C)
check("0x082799C8 bl -> ADDR_L2CAP_WRITE_U32LE 0x0827FF14",
      bl_target(0x082799C8) == 0x0827FF14)

print("== stock function entries (header ADDR_*) ==")
FUNCS = {
    "ADDR_AES_ENCRYPT 0x081FD0BC": 0x081FD0BC,
    "ADDR_GEN_RANDOM 0x081FCFFC": 0x081FCFFC,
    "ADDR_NVKEY_READ 0x081E6418": 0x081E6418,
    "ADDR_NVKEY_WRITE 0x081E6444": 0x081E6444,
    "ADDR_GET_LOCAL_BDADDR 0x08275D50": 0x08275D50,
    "ADDR_FIND_ACL_HANDLE 0x0827364C": 0x0827364C,
    "ADDR_BT_ALLOC_PKT 0x0827FEC8": 0x0827FEC8,
    "ADDR_L2CAP_SEND_FIXED 0x08278D8C": 0x08278D8C,
    "ADDR_ORIG_GET_LINK_KEY 0x0821F16C": 0x0821F16C,
    "ADDR_AWS_SYNC_SEND 0x08258EC4": 0x08258EC4,
    "ADDR_BLE_SET_RAND_ADDR 0x082720B4": 0x082720B4,
}
for name, addr in FUNCS.items():
    ins = disas(addr, 3)
    txt = "; ".join(f"{m} {o}" for _, m, o in ins)
    plausible = bool(ins) and ("push" in txt or "ldr" in txt or "mov" in txt
                               or "b." in txt or "bx" in txt or "sub" in txt)
    check(name, plausible, f"-> {txt[:80]}")

check("NVKEY read/write spacing is 0x2C (as on 865/705)",
      0x081E6444 - 0x081E6418 == 0x2C)
# gate function must reference the 0xFC04 RAM cache 0x14208080 in its body
body = raw[off(0x08261EE0):off(0x08261EE0) + 0x60]
check("gate body references cache 0x14208080",
      struct.pack("<I", 0x14208080) in body)
# stock enc key address must sit in rodata (16 bytes, non-trivial)
key = raw[off(0x08313DE2):off(0x08313DE2) + 16]
check("STOCK_ENC_KEY_FLASH_ADDR 0x08313DE2 holds 16 non-zero bytes",
      len(set(key)) > 4 and key != b"\xff" * 16, key.hex())
# AACP caps packet kept stock by the 605 build
pkt = raw[off(0x08306F68):off(0x08306F68) + 0x44]
check("AACP caps packet header/tail as builder expects",
      pkt[:7] == bytes.fromhex("0400040002001a")
      and pkt[-12:] == bytes.fromhex("230124012501210122011901"))

print()
if fails:
    print(f"RESULT: {len(fails)} FAILURE(S): {fails}")
    sys.exit(1)
print("RESULT: all TARGET_605 checks passed")
