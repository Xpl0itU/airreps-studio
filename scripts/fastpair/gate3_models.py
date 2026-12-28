"""Task KX gate 3 (models): S705/S605 crypto vector proof.

JZ gate 3 vector-verified the stock SHA-256 / uECC P-256 / AES
entries on S865; the S705 and S605 entries were located and
shape-verified only. This gate runs the same vector batteries
against the located entries on their own stock images, so all
three models are vector-verified (RESULTS-KX item 3):

- SHA-256: the real Update/Final entries against hashlib,
  including chunked edges. The compression core's wipe-handler
  cell is seeded with a harness fake-memset (gate 3's FAKE_RNG
  pattern), because each model's stock memset entry was not
  separately located; the cell addresses are 0x14207650 (705)
  and 0x14207654 (605).
- uECC P-256: the curve descriptor is DISCOVERED by scanning the
  image for the standard prime and cross-checked against the
  located getter's return; the descriptor constants are verified
  against the standard curve; shared_secret is checked against
  the pure-Python reference (gate 3's) including the Linux
  kernel SMP debug-pair vector; make_key runs with a harness RNG
  installed through the located set_rng entry (make_key - 0x1C,
  verified by disassembly on all three models).
- AES-128: verified to the hardware-engine boundary, as on 865:
  the mode wrappers' raw halfwords, and descriptor consumption
  into the driver context - whose ROM-RAM window is per-model
  (705: 0x042487B8, 605: 0x042487F8; input at the base, key at
  +0x20, the 865 layout shifted), located from the AES core's
  literal pool.
The SMP convenience wrappers are 865-only knowledge and are not
exercised here.
"""
import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import (UC_ARM_REG_PC, UC_ARM_REG_LR,
                               UC_ARM_REG_R0, UC_ARM_REG_R1,
                               UC_ARM_REG_R2)

import fp_harness_common as fhc
from fp_harness_common import Harness, Results, install_rom_stubs
import gate3_crypto as g3

FAKE_MEMSET = 0x08000101
FAKE_RNG = 0x08000101

MODELS = {
    "705": dict(
        raw="/home/hatch/workspace/airreps/firmware/"
            "unpacked_V310.1.705.59_fota.bin.raw",
        base=0x08122000,
        sha_update=0x0823C544, sha_final=0x0823C5BE,
        wipe_cell=0x14207650,
        uecc_getter=0x081FBFA0, uecc_make_key=0x081FBFA8,
        uecc_shared=0x081FC02C, uecc_set_rng=0x081FBF8C,
        aes_enc=0x081FC59C, aes_dec=0x081FC5A2,
        aes_ctx=0x042487B8),
    "605": dict(
        raw="/home/hatch/workspace/airreps/firmware/"
            "unpacked_V310.1.605.27_fota.bin.raw",
        base=0x0810C000,
        sha_update=0x0823DE70, sha_final=0x0823DEEA,
        wipe_cell=0x14207654,
        uecc_getter=0x081FCAC0, uecc_make_key=0x081FCAC8,
        uecc_shared=0x081FCB4C, uecc_set_rng=0x081FCAAC,
        aes_enc=0x081FD0BC, aes_dec=0x081FD0C2,
        aes_ctx=0x042487F8),
}

# Linux kernel net/bluetooth/smp.c debug key pair (as gate 3).
DEBUG_SK = bytes([
    0xBD, 0x1A, 0x3C, 0xCD, 0xA6, 0xB8, 0x99, 0x58,
    0x99, 0xB7, 0x40, 0xEB, 0x7B, 0x60, 0xFF, 0x4A,
    0x50, 0x3F, 0x10, 0xD2, 0xE3, 0xB3, 0xC9, 0x74,
    0x38, 0x5F, 0xC5, 0xA3, 0xD4, 0xF6, 0x49, 0x3F])
DEBUG_PK = bytes([
    0xE6, 0x9D, 0x35, 0x0E, 0x48, 0x01, 0x03, 0xCC,
    0xDB, 0xFD, 0xF4, 0xAC, 0x11, 0x91, 0xF4, 0xEF,
    0xB9, 0xA5, 0xF9, 0xE9, 0xA7, 0x83, 0x2C, 0x5E,
    0x2C, 0xBE, 0x97, 0xF2, 0xD2, 0x03, 0xB0, 0x20,
    0x8B, 0xD2, 0x89, 0x15, 0xD0, 0x8E, 0x1C, 0x74,
    0x24, 0x30, 0xED, 0x8F, 0xC2, 0x45, 0x63, 0x76,
    0x5C, 0x15, 0x52, 0x5A, 0xBF, 0x9A, 0x32, 0x63,
    0x6D, 0xEB, 0x2A, 0x65, 0x49, 0x9C, 0x80, 0xDC])


def run_model(res, name, m):
    tag = "S%s: " % name
    fhc.RAW_PATH = m["raw"]
    fhc.RAW_BASE = m["base"]
    h = Harness()
    install_rom_stubs(h)
    img = open(m["raw"], "rb").read()

    # -- SHA-256 -----------------------------------------------------
    def _memset(uc, address, size, _ud):
        dst = uc.reg_read(UC_ARM_REG_R0)
        val = uc.reg_read(UC_ARM_REG_R1) & 0xFF
        n = uc.reg_read(UC_ARM_REG_R2)
        if n:
            uc.mem_write(dst, bytes([val]) * n)
        uc.reg_write(UC_ARM_REG_R0, dst)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
    h.uc.hook_add(UC_HOOK_CODE, _memset,
                  begin=FAKE_MEMSET & ~1, end=(FAKE_MEMSET & ~1) + 2)
    h.wr32(m["wipe_cell"], FAKE_MEMSET)
    g3.SHA_UPDATE = m["sha_update"]
    g3.SHA_FINAL = m["sha_final"]
    vectors = [(b"", None), (b"abc", None),
               (b"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq",
                None),
               (bytes(range(256)) * 4, 7), (b"\x00" * 119, None)]
    ok_all = True
    for data, chunk in vectors:
        try:
            got = g3.sha256_stock(h, data, chunk)
            ok = got == hashlib.sha256(data).digest()
        except Exception as e:
            ok, got = False, str(e)
        ok_all = ok_all and ok
        res.check(tag + "sha256 len=%d chunk=%s" % (len(data), chunk), ok)
    res.check(tag + "SHA-256 Update/Final vector-verified", ok_all)

    # -- uECC P-256 ----------------------------------------------------
    i = img.find(g3.P.to_bytes(32, "little"))
    desc = m["base"] + i - 4
    got_desc = h.call(m["uecc_getter"])
    res.check(tag + "curve getter returns the discovered descriptor",
              got_desc == desc, "getter=%#x desc=%#x" % (got_desc, desc))

    def rd_int(addr):
        return int.from_bytes(h.rd(addr, 32), "little")
    fields = h.rd(desc, 4)
    res.check(tag + "curve fields num_words=8 num_bytes=32 n_bits=256",
              fields[0] == 8 and fields[1] == 32
              and struct.unpack("<H", fields[2:4])[0] == 256)
    res.check(tag + "curve p/n/G/b == secp256r1 constants",
              rd_int(desc + 4) == g3.P and rd_int(desc + 0x24) == g3.N
              and (rd_int(desc + 0x44), rd_int(desc + 0x64)) == g3.G
              and rd_int(desc + 0x84) == g3.B)

    priv_buf = h.alloc(32)
    pub_buf = h.alloc(64)
    sec_buf = h.alloc(32)

    def shared(d, peer_pt):
        h.wr(priv_buf, d.to_bytes(32, "big"))
        h.wr(pub_buf, peer_pt[0].to_bytes(32, "big")
             + peer_pt[1].to_bytes(32, "big"))
        h.wr(sec_buf, b"\x00" * 32)
        r = h.call(m["uecc_shared"], r0=pub_buf, r1=priv_buf,
                   r2=sec_buf, r3=desc)
        return r, int.from_bytes(h.rd(sec_buf, 32), "big")

    for label, d, peer in (
            ("d=2, peer=G", 2, g3.G),
            ("d=fixed, peer=7G",
             0x1234567890ABCDEF1234567890ABCDEF1234567890ABCDEF1234567890ABCDEF,
             g3.ec_mul(7))):
        r, got = shared(d, peer)
        res.check(tag + "shared_secret %s" % label,
                  r == 1 and got == g3.ec_mul(d, peer)[0], "ret=%d" % r)
    d_dbg = int.from_bytes(DEBUG_SK, "little")
    pk_dbg = (int.from_bytes(DEBUG_PK[:32], "little"),
              int.from_bytes(DEBUG_PK[32:], "little"))
    r, got = shared(d_dbg, g3.G)
    res.check(tag + "shared_secret(debug_sk, G) == debug_pk.x "
              "(kernel SMP vector)",
              r == 1 and got == pk_dbg[0], "ret=%d" % r)

    fill = {"n": 0}

    def _rng(uc, address, size, _ud):
        dest = uc.reg_read(UC_ARM_REG_R0)
        n = uc.reg_read(UC_ARM_REG_R1)
        data = bytes(((fill["n"] + j) * 37 + 11) & 0xFF
                     for j in range(n))
        fill["n"] += 1
        uc.mem_write(dest, data)
        uc.reg_write(UC_ARM_REG_R0, 1)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
    h.uc.hook_add(UC_HOOK_CODE, _rng,
                  begin=FAKE_RNG & ~1, end=(FAKE_RNG & ~1) + 2)
    h.call(m["uecc_set_rng"], r0=FAKE_RNG)
    pub2 = h.alloc(64)
    priv2 = h.alloc(32)
    r = h.call(m["uecc_make_key"], r0=pub2, r1=priv2, r2=desc)
    d2 = int.from_bytes(h.rd(priv2, 32), "big")
    pt2 = (int.from_bytes(h.rd(pub2, 32), "big"),
           int.from_bytes(h.rd(pub2 + 32, 32), "big"))
    res.check(tag + "make_key(pub, priv, curve) == 1 and pub == priv*G",
              r == 1 and 1 <= d2 < g3.N and g3.ec_mul(d2) == pt2,
              "ret=%d" % r)

    # -- AES-128 to the hardware-engine boundary -----------------------
    def raw16(vma):
        return struct.unpack_from("<H", img, vma - m["base"])[0]
    res.check(tag + "AES mode wrappers: enc 'movs r3,#1', dec "
              "'movs r3,#0'",
              raw16(m["aes_enc"]) == 0x2301
              and raw16(m["aes_dec"]) == 0x2300)
    h.uc.mem_map(0xE0180000, 0x1000)
    h.uc.mem_map(0xE000E000, 0x1000)
    for a in (0x040005B0, 0x040005F4):
        h.stub_log(a, "rom_os_%x" % a)
    ctx = m["aes_ctx"]

    def aes_consume(entry, key, data):
        kb = h.alloc(16)
        h.wr(kb, key)
        ib = h.alloc(16)
        h.wr(ib, data)
        ob = h.alloc(32)
        d_out = h.alloc(8)
        h.wr32(d_out, ob)
        h.wr32(d_out + 4, 32)
        d_in = h.alloc(8)
        h.wr32(d_in, ib)
        h.wr32(d_in + 4, 16)
        d_key = h.alloc(8)
        h.wr32(d_key, kb)
        h.wr32(d_key + 4, 16)
        h.wr(ctx - 0x18, b"\x00" * 0x100)
        try:
            h.call(entry, r0=d_out, r1=d_in, r2=d_key)
        except Exception:
            pass  # engine handoff faults; software stages are the proof
        return h.rd(ctx + 0x20, 16) == key and h.rd(ctx, 16) == data

    fips_key = bytes(range(16))
    fips_pt = bytes.fromhex("00112233445566778899aabbccddeeff")
    res.check(tag + "AES encrypt entry consumes descriptors into "
              "the driver context",
              aes_consume(m["aes_enc"], fips_key, fips_pt))
    res.check(tag + "AES decrypt entry consumes descriptors into "
              "the driver context",
              aes_consume(m["aes_dec"], fips_key, fips_pt))


def main():
    res = Results("KX gate 3 (models): S705/S605 crypto vectors")
    for name in ("705", "605"):
        run_model(res, name, MODELS[name])
    ok = res.summary()
    if ok:
        print("VERDICT: S705 and S605 stock SHA-256 and uECC P-256 "
              "are vector-verified against independent references, "
              "and their AES entries are verified to the "
              "hardware-engine boundary - all three models now "
              "carry vector proof, not shape checks.")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
