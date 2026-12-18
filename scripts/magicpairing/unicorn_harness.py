#!/usr/bin/env python3
"""Unicorn emulation harness for the MagicPairing patch module.

Upstream's v1.5.0 release notes state the shipped packages were "verified
through full Unicorn ARM Cortex-M4 emulation against macOS libcorecrypto
& bluetoothd vectors" — but neither the build nor that harness is in the
repo (finding F1). This harness reconstructs the verification side: it
loads a MagicPairing module image (shipped, rebuilt, or fixed) at its
link base under Unicorn (ARMv7-M / Cortex-M4, Thumb), stubs the stock
firmware functions the module calls (AES driver, RNG, NVKEY store,
malloc, L2CAP/AACP/AWS send paths, BLE address setter, ...) with Python
mocks that record everything, and then exercises the real module code:

  * crypto vectors — KDF1/KDF2/KDF3, AES-SIV encrypt/decrypt (zero-AD,
    the configuration the patch uses), BLE RPA derivation, checked
    against an independent Python reference (RFC 5297/4493 constructions
    over a pure-Python AES) and published RFC vectors where applicable;
  * the full provisioning + session flow — mp_init_hook first-boot
    identity generation, AACP SendKeys (0x0031) provisioning, AACP
    RequestKeys (0x0030) responses, the CID 0x0030 Msg1 -> Msg2 -> Msg3
    handshake with SIV verification on both sides, ratchet commit, and
    the bt_gap_get_link_key hook serving the derived link key;
  * BLE advertisement encryption against the per-unit EncKey;
  * AACP DeleteKeys (0x0032) semantics — run with
    --expect-deletekeys shipped|fixed to assert the shipped behaviour
    (identity keys survive; finding F3) or the fixed behaviour
    (identity regenerated, fc-cloud material cleared);
  * any-device provisioning (Task T, design P1-P6; only with
    --anydevice) — split accKey/accHint packets, SendKeys ratchet-TLV
    adoption, CID 0x0030 Ping/Ratchet/unknown-opcode answers,
    RequestKeys completeness, scoped DeleteKeys, shipped-format
    record migration, and (with --expect-diagnostics) the P6 event
    mirror in NVKEY 0xFC21. These vectors assert the NEW behaviour;
    they fail against the shipped module by design (that is the gap
    they close), so shipped characterisation runs omit --anydevice;
  * charging case sounds (docs/case-analysis.md D3/B1; only with
    --case-sounds) — the AACP case-tone surface (0x31 config / 0x40
    volume): post-registration state push on the SendKeys send path,
    control writes with echo, the legacy 12 3A bearer kept in sync,
    clamping, non-claiming of other control identifiers, and
    pre-feature record migration to the genuine defaults. Wire bytes
    are asserted against the reference model
    emulator/aacpCaseSounds.ts. Also new behaviour: these vectors fail
    against the shipped module by design;
  * mp_atci_stub + the ATCI table entries (finding F8) when a full CM4
    image is supplied via --cm4.

Usage:
  unicorn_harness.py --model 865 --module module_865.bin \
      [--elf module.elf] [--cm4 cm4_v150.bin] \
      [--expect-deletekeys shipped|fixed]

Without --elf, symbol offsets are the recovered shipped layout (the two
models share it). With --elf, symbols are read from that ELF (nm).
Nothing here touches hardware; it is an analysis/verification tool.
"""

import argparse
import hashlib
import struct
import sys
import os

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
import unpack_tb  # noqa: E402  (pure-Python AES: aes_encrypt_block)

from unicorn import (  # noqa: E402
    Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE,
)
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
    UC_ARM_REG_R4, UC_ARM_REG_R5,
    UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC,
)

CM4_BASE = 0x081CA000

# Stock firmware addresses per model (airoha_targets.h).
STOCK = {
    "865": dict(
        module_base=0x0822F300,
        aes=0x081FC5BC, gen_random=0x081FC4FC, nvkey_read=0x081E63E0,
        nvkey_write=0x081E640C, malloc=0x083096B0, local_bdaddr=0x08277978,
        find_acl=0x08275274, alloc_pkt=0x08281AF0, l2cap_send=0x0827A9B4,
        write_u32le=0x08281B3C, newton_send=0x08259EF4, newton_init=0x0825E02C,
        orig_link_key=0x0821E66C, aws_send=0x0825A348, ble_set_raddr=0x08273CDC,
        swipe_read=0x08218F68, swipe_getter=0x082191A8, vol_gate_dm=0x0821ED08,
        vol_gate_did=0x0821F954, vol_gate_peer=0x08259C64, vol_level_max=0x08225E6C,
        l2cap_list=0x1424150E, adv_buf=0x14208183, stock_enc_key=0x08317FCA,
        atci_fields=[0x083118D0, 0x08311950],
    ),
    "705": dict(
        module_base=0x0822F2E0,
        aes=0x081FC59C, gen_random=0x081FC4DC, nvkey_read=0x081E63D8,
        nvkey_write=0x081E6404, malloc=0x08301528, local_bdaddr=0x08273BF0,
        find_acl=0x082714EC, alloc_pkt=0x0827DD68, l2cap_send=0x08276C2C,
        write_u32le=0x0827DDB4, newton_send=0x08256A08, newton_init=0x0825A720,
        orig_link_key=0x0821E64C, aws_send=0x08256E5C, ble_set_raddr=0x0826FF54,
        swipe_read=0x08218F48, swipe_getter=0x08219188, vol_gate_dm=0x0821ECE8,
        vol_gate_did=0x0821F934, vol_gate_peer=0x08256778, vol_level_max=0x08225E4C,
        l2cap_list=0x1424102A, adv_buf=0x14208513, stock_enc_key=0x0830FEC6,
        atci_fields=[0x08309A54, 0x08309AD4],
    ),
    # S605 (AirPods 4 V3 TB, V310.1.605.27) — TARGET_605 addresses from
    # airoha_targets.h, verified against the decrypted stock image by
    # verify_605_targets.py (patch-site bytes, hook branch targets, and
    # function-entry disassembly all check out). The module cave is the
    # AT+EAUDIO .text at 0x0822FBF8 (0x1B7C bytes, airoha_605.ld) and
    # there is a single ATCI table entry (0x0830D8CC), not two.
    "605": dict(
        module_base=0x0822FBF8,
        aes=0x081FD0BC, gen_random=0x081FCFFC, nvkey_read=0x081E6418,
        nvkey_write=0x081E6444, malloc=0x083055A8, local_bdaddr=0x08275D50,
        find_acl=0x0827364C, alloc_pkt=0x0827FEC8, l2cap_send=0x08278D8C,
        write_u32le=0x0827FF14, newton_send=0x08258A70, newton_init=0x0825C87C,
        orig_link_key=0x0821F16C, aws_send=0x08258EC4, ble_set_raddr=0x082720B4,
        swipe_read=0x08219A68, swipe_getter=0x08219CA8, vol_gate_dm=0x0821F808,
        vol_gate_did=0x08220454, vol_gate_peer=0x082587E0, vol_level_max=0x08226978,
        l2cap_list=0x1424100A, adv_buf=0x14207F13, stock_enc_key=0x08313DE2,
        atci_fields=[0x0830D8CC],
    ),
}

# Recovered shipped symbol offsets from the module base (both models).
SHIPPED_SYMBOLS = {
    "mp_aes128_ecb": 0x09C, "mp_aes_siv_encrypt": 0x306,
    "mp_aes_siv_decrypt": 0x32C, "mp_kdf1_ratchet": 0x37A,
    "mp_kdf2_siv_key": 0x3B0, "mp_kdf3_link_key": 0x3D8,
    "mp_derive_ble_rpa": 0x40E, "mp_aacp_handle_ext": 0x9E8,
    "mp_init_hook": 0xBC8, "mp_write_info_rsp_hi": 0xCA0,
    "mp_gap_get_link_key": 0xCAC, "mp_ble_adv_encrypt": 0xD04,
    "mp_atci_stub": 0xD74, "mp_l2cap_cid30_cb": 0x688,
}

FLASH_BASE, FLASH_SIZE = 0x08000000, 0x800000
SRAM_BASE, SRAM_SIZE = 0x14000000, 0x400000
RAM_BASE, RAM_SIZE = 0x20000000, 0x100000
TRAP = 0x200FF000

LOCAL_BDADDR = bytes([0x66, 0x55, 0x44, 0x33, 0x22, 0x11])   # LSB-first
REMOTE_BDADDR = bytes([0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF])  # LSB-first


# --------------------------------------------------------------------------
# Independent Python reference (RFC 5297 zero-AD SIV, CMAC, patch KDFs, RPA)
# --------------------------------------------------------------------------
def _dbl(b):
    out = bytearray(16)
    carry = 0
    for i in range(15, -1, -1):
        out[i] = ((b[i] << 1) | carry) & 0xFF
        carry = b[i] >> 7
    if b[0] & 0x80:
        out[15] ^= 0x87
    return bytes(out)


def ref_cmac(key, msg):
    aes = unpack_tb.aes_encrypt_block
    L = aes(key, bytes(16))
    K1, K2 = _dbl(L), _dbl(_dbl(L))
    n = max(1, (len(msg) + 15) // 16)
    if msg and len(msg) % 16 == 0:
        last = bytes(a ^ b for a, b in zip(msg[16 * (n - 1):16 * n], K1))
    else:
        rem = len(msg) - 16 * (n - 1)
        tail = msg[16 * (n - 1):] + b"\x80" + bytes(15 - rem)
        last = bytes(a ^ b for a, b in zip(tail, K2))
    X = bytes(16)
    for i in range(n - 1):
        X = aes(key, bytes(a ^ b for a, b in zip(X, msg[16 * i:16 * i + 16])))
    return aes(key, bytes(a ^ b for a, b in zip(X, last)))


def ref_s2v(k1, pt):
    D = ref_cmac(k1, bytes(16))
    if len(pt) >= 16:
        T = pt[:-16] + bytes(a ^ b for a, b in zip(pt[-16:], D))
        return ref_cmac(k1, T)
    pad = pt + b"\x80" + bytes(15 - len(pt))
    return ref_cmac(k1, bytes(a ^ b for a, b in zip(_dbl(D), pad)))


def ref_siv_encrypt(key32, pt):
    v = ref_s2v(key32[:16], pt)
    ctr = bytearray(v)
    ctr[8] &= 0x7F
    ctr[12] &= 0x7F
    out = bytearray()
    low = int.from_bytes(ctr[12:16], "big")
    for off in range(0, len(pt), 16):
        ctr[12:16] = low.to_bytes(4, "big")
        low += 1
        ks = unpack_tb.aes_encrypt_block(key32[16:], bytes(ctr))
        out += bytes(a ^ b for a, b in zip(pt[off:off + 16], ks))
    return v + bytes(out)


def ref_kdf1(key, steps):
    k = bytearray(key)
    for _ in range(steps):
        k = bytearray(unpack_tb.aes_encrypt_block(bytes(k), bytes(16)))
    return bytes(k)


def ref_kdf2(acc_key):
    aes = unpack_tb.aes_encrypt_block
    return aes(acc_key, b"bt_aessivauthent") + aes(acc_key, b"bt_aessivencrypt")


def ref_kdf3(rand2, acc_rand):
    aes = unpack_tb.aes_encrypt_block
    t1 = aes(rand2, acc_rand)
    t2 = aes(acc_rand, bytes(16))
    return bytes(a ^ b for a, b in zip(t1, t2))


def ref_rpa(irk_le, rand3):
    irk_be = irk_le[::-1]
    pt = bytearray(16)
    pt[13] = (rand3[0] & 0x3F) | 0x40
    pt[14] = rand3[1]
    pt[15] = rand3[2]
    e = unpack_tb.aes_encrypt_block(irk_be, bytes(pt))
    return bytes([e[15], e[14], e[13], pt[15], pt[14], pt[13]])


# --------------------------------------------------------------------------
# Emulator with stock-function mocks
# --------------------------------------------------------------------------
class Harness:
    def __init__(self, model, module, symbols, cm4=None):
        self.cfg = STOCK[model]
        self.symbols = symbols
        self.uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        uc = self.uc
        uc.mem_map(FLASH_BASE, FLASH_SIZE)
        uc.mem_map(SRAM_BASE, SRAM_SIZE)
        uc.mem_map(RAM_BASE, RAM_SIZE)
        if cm4:
            uc.mem_write(CM4_BASE, cm4)
        uc.mem_write(self.cfg["module_base"], module)
        if cm4:
            pass  # stock enc key already in place via the CM4 image
        else:
            uc.mem_write(self.cfg["stock_enc_key"], bytes(range(16)))
        # RAM layout
        self.heap = 0x20001000
        self.conn = 0x20002000
        self.buf = 0x20003000        # generic argument buffers
        self.pkt_pool = 0x20010000
        self.pkt_next = self.pkt_pool
        uc.mem_write(self.conn + 0x16, struct.pack("<H", 0x0042))
        uc.mem_write(self.conn + 0x23, REMOTE_BDADDR)
        uc.mem_write(0x20004000, LOCAL_BDADDR)
        self.local_bdaddr_ptr = 0x20004000
        # mock state / capture logs
        self.nv = {}
        self.rng_log = []
        self._rng_state = 0x12345678
        self.sent_l2cap = []   # (cid, bytes)
        self.sent_aacp = []    # (slot, bytes)
        self.sent_aws = []     # (event, bytes)
        self.rpa_log = []      # 6-byte addresses
        self.orig_link_key_calls = 0
        # (S) stem-swipe volume memory mock state (§15.4): stock
        # defaults — the volume-level record read reports "record
        # present" (1), the level-default getter returns a sentinel
        # the hook must not confuse with a level, all three
        # eligibility gates pass, the DID vendor is Apple's and the
        # stock maximum level is at its maximum.
        self.swipe_read_result = 1
        self.swipe_read_calls = []
        self.swipe_getter_result = 0x42
        self.swipe_getter_calls = 0
        self.vol_gate_dm_result = 1
        self.vol_gate_did_result = 0
        self.vol_did_vendor = 0x004C
        self.vol_gate_peer_result = 1
        self.swipe_level_max_value = 0xFF
        self.failures = []
        self._install_hooks()

    # -- deterministic RNG (LCG, same family as the host C test) ----------
    def _rand(self, n):
        out = bytearray()
        for _ in range(n):
            self._rng_state = (self._rng_state * 1664525 + 1013904223) & 0xFFFFFFFF
            out.append(self._rng_state >> 24)
        return bytes(out)

    # -- stock function mocks ---------------------------------------------
    def _install_hooks(self):
        cfg = self.cfg
        table = {
            cfg["aes"]: self._stub_aes,
            cfg["gen_random"]: self._stub_random,
            cfg["nvkey_read"]: self._stub_nv_read,
            cfg["nvkey_write"]: self._stub_nv_write,
            cfg["malloc"]: self._stub_malloc,
            cfg["local_bdaddr"]: self._stub_local_bdaddr,
            cfg["find_acl"]: self._stub_find_acl,
            cfg["alloc_pkt"]: self._stub_alloc_pkt,
            cfg["l2cap_send"]: self._stub_l2cap_send,
            cfg["write_u32le"]: self._stub_write_u32le,
            cfg["newton_send"]: self._stub_newton_send,
            cfg["newton_init"]: self._stub_noop,
            cfg["orig_link_key"]: self._stub_orig_link_key,
            cfg["aws_send"]: self._stub_aws_send,
            cfg["ble_set_raddr"]: self._stub_ble_raddr,
            cfg["swipe_read"]: self._stub_swipe_read,
            cfg["swipe_getter"]: self._stub_swipe_getter,
            cfg["vol_gate_dm"]: self._stub_vol_gate_dm,
            cfg["vol_gate_did"]: self._stub_vol_gate_did,
            cfg["vol_gate_peer"]: self._stub_vol_gate_peer,
            cfg["vol_level_max"]: self._stub_vol_level_max,
        }
        for addr, fn in table.items():
            self.uc.hook_add(UC_HOOK_CODE, self._make_hook(fn),
                             begin=addr, end=addr + 1)

    def _make_hook(self, fn):
        def hook(uc, address, size, _):
            fn(uc)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
        return hook

    def _stub_aes(self, uc):
        def bufptr(reg):
            p = uc.reg_read(reg)
            return struct.unpack("<I", uc.mem_read(p, 4))[0]
        out_b, in_b, key_b = bufptr(UC_ARM_REG_R0), bufptr(UC_ARM_REG_R1), bufptr(UC_ARM_REG_R2)
        ct = unpack_tb.aes_encrypt_block(bytes(uc.mem_read(key_b, 16)),
                                         bytes(uc.mem_read(in_b, 16)))
        uc.mem_write(out_b, ct)

    def _stub_random(self, uc):
        buf, n = uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)
        data = self._rand(n)
        self.rng_log.append((n, data))
        uc.mem_write(buf, data)

    def _stub_nv_read(self, uc):
        key_id, buf, sizep = (uc.reg_read(r) for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2))
        if key_id in self.nv:
            data = self.nv[key_id]
            uc.mem_write(buf, data)
            uc.mem_write(sizep, struct.pack("<I", len(data)))
            uc.reg_write(UC_ARM_REG_R0, 0)
        else:
            uc.reg_write(UC_ARM_REG_R0, 1)

    def _stub_nv_write(self, uc):
        key_id, buf, n = (uc.reg_read(r) for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2))
        self.nv[key_id] = bytes(uc.mem_read(buf, n))
        uc.reg_write(UC_ARM_REG_R0, 0)

    def _stub_malloc(self, uc):
        n = uc.reg_read(UC_ARM_REG_R0)
        p = self.heap
        self.heap += (n + 7) & ~7
        uc.reg_write(UC_ARM_REG_R0, p)

    def _stub_local_bdaddr(self, uc):
        uc.reg_write(UC_ARM_REG_R0, self.local_bdaddr_ptr)

    def _stub_find_acl(self, uc):
        uc.reg_write(UC_ARM_REG_R0, self.conn)

    def _stub_alloc_pkt(self, uc):
        n = uc.reg_read(UC_ARM_REG_R1)
        p = self.pkt_next
        self.pkt_next += (n + 15) & ~15
        uc.reg_write(UC_ARM_REG_R0, p)

    def _stub_l2cap_send(self, uc):
        cid, data, n = (uc.reg_read(r) for r in (UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3))
        self.sent_l2cap.append((cid, bytes(uc.mem_read(data, n))))

    def _stub_write_u32le(self, uc):
        dst, val = uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)
        uc.mem_write(dst, struct.pack("<I", val))

    def _stub_newton_send(self, uc):
        slot, buf, n = (uc.reg_read(r) for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2))
        self.sent_aacp.append((slot, bytes(uc.mem_read(buf, n))))

    def _stub_noop(self, uc):
        pass

    def _stub_orig_link_key(self, uc):
        info = uc.reg_read(UC_ARM_REG_R0)
        self.orig_link_key_calls += 1
        uc.mem_write(info + 22, b"\xff")  # key_type = invalid (not found)

    def _stub_aws_send(self, uc):
        ev, data, n = (uc.reg_read(r) for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2))
        self.sent_aws.append((ev, bytes(uc.mem_read(data, n))))

    def _stub_ble_raddr(self, uc):
        self.rpa_log.append(bytes(uc.mem_read(uc.reg_read(UC_ARM_REG_R0), 6)))

    # -- (S) stem-swipe volume memory mocks (catalogue §15.4) -------------
    def _stub_swipe_read(self, uc):
        self.swipe_read_calls.append(
            (uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R2)))
        uc.reg_write(UC_ARM_REG_R0, self.swipe_read_result)

    def _stub_swipe_getter(self, uc):
        self.swipe_getter_calls += 1
        uc.reg_write(UC_ARM_REG_R0, self.swipe_getter_result)

    def _stub_vol_gate_dm(self, uc):
        uc.reg_write(UC_ARM_REG_R0, self.vol_gate_dm_result)

    def _stub_vol_gate_did(self, uc):
        buf = uc.reg_read(UC_ARM_REG_R1)
        uc.mem_write(buf, b"\x00\x00" + struct.pack("<H", self.vol_did_vendor)
                     + b"\x27\x20")
        uc.reg_write(UC_ARM_REG_R0, self.vol_gate_did_result)

    def _stub_vol_gate_peer(self, uc):
        uc.reg_write(UC_ARM_REG_R0, self.vol_gate_peer_result)

    def _stub_vol_level_max(self, uc):
        uc.reg_write(UC_ARM_REG_R0, self.swipe_level_max_value)

    # -- calling helpers ----------------------------------------------------
    def call(self, sym, *args):
        uc = self.uc
        addr = self.cfg["module_base"] + self.symbols[sym]
        for reg, val in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3), args):
            uc.reg_write(reg, val)
        uc.reg_write(UC_ARM_REG_SP, 0x20080000)
        uc.reg_write(UC_ARM_REG_LR, TRAP | 1)
        uc.emu_start(addr | 1, TRAP, count=4_000_000)
        return uc.reg_read(UC_ARM_REG_R0)

    def call_regs(self, sym, regs):
        """Call a module symbol with an explicit register file (the
        link-key trampolines take caller-saved r4/r5 inputs)."""
        uc = self.uc
        addr = self.cfg["module_base"] + self.symbols[sym]
        for reg, val in regs.items():
            uc.reg_write(reg, val)
        uc.reg_write(UC_ARM_REG_SP, 0x20080000)
        uc.reg_write(UC_ARM_REG_LR, TRAP | 1)
        uc.emu_start(addr | 1, TRAP, count=4_000_000)
        return uc.reg_read(UC_ARM_REG_R0)

    def put(self, data, at=None):
        at = self.buf if at is None else at
        self.uc.mem_write(at, data)
        return at

    def get(self, at, n):
        return bytes(self.uc.mem_read(at, n))

    def check(self, label, cond, detail=""):
        print(f"  [{'PASS' if cond else 'FAIL'}] {label}" + (f" — {detail}" if detail and not cond else ""))
        if not cond:
            self.failures.append(label)
        return cond

    # -- test groups ----------------------------------------------------------
    def test_crypto(self):
        print("== crypto vectors (module code vs independent reference) ==")
        B = self.buf
        # KDF1
        key = bytes(range(16))
        self.put(key, B)
        self.call("mp_kdf1_ratchet", B, 5)
        self.check("KDF1 ratchet x5", self.get(B, 16) == ref_kdf1(key, 5))
        # KDF2
        self.put(key, B)
        self.call("mp_kdf2_siv_key", B, B + 0x100)
        self.check("KDF2 SIV key", self.get(B + 0x100, 32) == ref_kdf2(key))
        # KDF3
        r2, ar = bytes(range(16, 32)), bytes(range(32, 48))
        self.put(r2, B)
        self.put(ar, B + 0x20)
        self.call("mp_kdf3_link_key", B, B + 0x20, B + 0x40)
        self.check("KDF3 link key", self.get(B + 0x40, 16) == ref_kdf3(r2, ar))
        # AES-SIV zero-AD at the real sizes (38 / 64) and edge sizes
        sivkey = bytes(range(32))
        for n in (0, 1, 15, 16, 38, 64, 80):
            pt = bytes((i * 7 + n) & 0xFF for i in range(n))
            self.put(sivkey, B)
            self.put(pt, B + 0x100)
            self.call("mp_aes_siv_encrypt", B, B + 0x100, n, B + 0x200)
            got = self.get(B + 0x200, n + 16)
            self.check(f"AES-SIV encrypt len={n}", got == ref_siv_encrypt(sivkey, pt))
            self.put(got, B + 0x300)
            rc = self.call("mp_aes_siv_decrypt", B, B + 0x300, n + 16, B + 0x400)
            self.check(f"AES-SIV decrypt len={n}",
                       rc == 0 and self.get(B + 0x400, n) == pt)
        # RPA
        irk = bytes(range(16))
        self.put(irk, B)
        self.put(bytes([0xC3, 0x5A, 0x99]), B + 0x20)
        self.call("mp_derive_ble_rpa", B, B + 0x20, B + 0x40)
        self.check("BLE RPA (LE_AH)", self.get(B + 0x40, 6) == ref_rpa(irk, bytes([0xC3, 0x5A, 0x99])))

    def _nv_record(self):
        raw = self.nv.get(0xFC20)
        if raw is None or len(raw) != 100:
            return None
        return dict(
            magic=struct.unpack_from("<I", raw, 0)[0],
            has_cloud=raw[4], has_fc=raw[5], prov=raw[6],
            ratchet=struct.unpack_from("<I", raw, 8)[0],
            irk=raw[12:28], enc=raw[28:44], key=raw[44:60], hint=raw[60:76],
            fc=raw[76:92], master=raw[92:98], raw=raw)

    # -- any-device (Task T) helpers --------------------------------------
    def _sendkeys(self, tlvs):
        pkt = bytearray(7)
        pkt[4] = 0x31
        pkt[6] = len(tlvs)
        for t, v in tlvs:
            pkt += struct.pack("<HH", t, len(v)) + v
        self.put(bytes(pkt), self.buf)
        return self.call("mp_aacp_handle_ext", 0, self.buf, len(pkt))

    def _deletekeys(self, types=None):
        pkt = bytearray(7)
        pkt[4] = 0x32
        if types:
            pkt[6] = len(types)
            for t in types:
                pkt += struct.pack("<HH", t, 0)
        self.put(bytes(pkt), self.buf)
        return self.call("mp_aacp_handle_ext", 0, self.buf, len(pkt))

    def _requestkeys(self, mask):
        self.sent_aacp.clear()
        pkt = bytearray(8)
        pkt[4] = 0x30
        struct.pack_into("<H", pkt, 6, mask)
        self.put(bytes(pkt), self.buf)
        self.call("mp_aacp_handle_ext", 0, self.buf, len(pkt))
        if not self.sent_aacp:
            return None
        resp = self.sent_aacp[-1][1]
        if resp[:6] != b"\x04\x00\x04\x00\x31\x00":
            return None
        off, seen = 7, {}
        for _ in range(resp[6]):
            t, ln = struct.unpack_from("<HH", resp, off)
            seen[t] = resp[off + 4:off + 4 + ln]
            off += 4 + ln
        return seen

    def _cid30_status(self, pdu):
        self.sent_l2cap.clear()
        self._run_cb(pdu)
        frames = [d for cid, d in self.sent_l2cap if cid == 0x0030]
        return frames[-1] if frames else None

    def _handshake(self, stored_key, hint, stored_ratchet, host_ratchet):
        """Full Msg1->Msg2->Msg3 against the currently stored record.
        stored_key is the accKey as stored (i.e. the key at
        stored_ratchet). Returns True iff Msg3 yields status SUCCESS."""
        host_rand1 = bytes(range(0x60, 0x70))
        pdu = bytearray([0x01, 0x01, 3])
        for t, v in ((0x0010, hint), (0x0020, host_rand1),
                     (0x0100, struct.pack("<I", host_ratchet))):
            pdu += struct.pack("<HH", t, len(v)) + v
        self.sent_l2cap.clear()
        self._run_cb(bytes(pdu))
        msg2 = next((d for cid, d in self.sent_l2cap
                     if cid == 0x0030 and d[0] == 0x02), None)
        if msg2 is None:
            return False
        if host_ratchet > stored_ratchet:
            pend = ref_kdf1(stored_key, host_ratchet - stored_ratchet)
        else:
            pend = stored_key
        siv_key = ref_kdf2(pend)
        t, ln = struct.unpack_from("<HH", msg2, 3)
        if t != 0x0080:
            return False
        pt = self._ref_siv_decrypt(siv_key, msg2[7:7 + ln])
        if pt is None or pt[16:32] != host_rand1:
            return False
        acc_rand = pt[:16]
        host_rand2 = bytes(range(0x70, 0x80))
        siv3 = ref_siv_encrypt(siv_key, host_rand1 + host_rand2 + acc_rand + hint)
        pdu = bytearray([0x03, 0x01, 1]) + struct.pack("<HH", 0x0080, 80) + siv3
        return self._cid30_status(bytes(pdu)) == b"\xff\x01\x00"

    def test_handshake(self):
        print("== provisioning + CID 0x0030 handshake ==")
        self.call("mp_init_hook")
        rec = self._nv_record()
        if not self.check("init created NV record", rec is not None):
            return
        self.check("init identity is per-unit random (non-zero)",
                   rec["irk"] != bytes(16) and rec["enc"] != bytes(16))
        self.check("init registered RPA", len(self.rpa_log) >= 1)
        if self.rpa_log:
            # rotate_ble_rpa draws rand4[4]; derive consumes rand4[0..2].
            rand4 = next((d for n, d in self.rng_log if n == 4), None)
            if rand4 is not None:
                self.check("init RPA matches ah(IRK, prand)",
                           self.rpa_log[-1] == ref_rpa(rec["irk"], rand4[0:3]))
        irk0, enc0 = rec["irk"], rec["enc"]

        # --- AACP SendKeys provisioning (host -> buds) ---
        acc_key = bytes(range(0x40, 0x50))
        acc_hint = bytes(range(0x50, 0x60))
        pkt = bytearray(7)
        pkt[4] = 0x31
        pkt[6] = 2
        for t, v in ((0x0008, acc_key), (0x0010, acc_hint)):
            pkt += struct.pack("<HH", t, 16) + v
        self.put(bytes(pkt), self.buf)
        rc = self.call("mp_aacp_handle_ext", 0, self.buf, len(pkt))
        rec = self._nv_record()
        self.check("SendKeys handled", rc == 1)
        self.check("SendKeys stored cloud key+hint, ratchet=1",
                   rec and rec["has_cloud"] == 1 and rec["key"] == acc_key
                   and rec["hint"] == acc_hint and rec["ratchet"] == 1)
        self.check("SendKeys synced record to partner (AWS 0x5A)",
                   any(ev == 0x5A and data == rec["raw"] for ev, data in self.sent_aws))

        # --- AACP RequestKeys (buds -> host) ---
        self.sent_aacp.clear()
        pkt = bytearray(8)
        pkt[4] = 0x30
        struct.pack_into("<H", pkt, 6, 0x0105)
        self.put(bytes(pkt), self.buf)
        self.call("mp_aacp_handle_ext", 0, self.buf, len(pkt))
        ok = False
        if self.sent_aacp:
            resp = self.sent_aacp[-1][1]
            if resp[:6] == b"\x04\x00\x04\x00\x31\x00":
                off, seen = 7, {}
                for _ in range(resp[6]):
                    t, ln = struct.unpack_from("<HH", resp, off)
                    seen[t] = resp[off + 4:off + 4 + ln]
                    off += 4 + ln
                ok = (seen.get(0x0001) == irk0 and seen.get(0x0004) == enc0
                      and seen.get(0x0100) == struct.pack("<I", 1))
        self.check("RequestKeys returns per-unit IRK/EncKey/ratchet", ok)

        # --- Msg1 -> Msg2 ---
        host_rand1 = bytes(range(0x60, 0x70))
        host_ratchet = 3  # stored 1 -> exercises KDF1 x2
        pdu = bytearray([0x01, 0x01, 3])
        for t, v in ((0x0010, acc_hint), (0x0020, host_rand1),
                     (0x0100, struct.pack("<I", host_ratchet))):
            pdu += struct.pack("<HH", t, len(v)) + v
        self._run_cb(bytes(pdu))
        msg2 = next((d for cid, d in self.sent_l2cap if cid == 0x0030), None)
        if not self.check("Msg1 elicited Msg2 on CID 0x0030", msg2 is not None):
            return
        pend_key = ref_kdf1(acc_key, host_ratchet - 1)
        siv_key = ref_kdf2(pend_key)
        ok = msg2[0] == 0x02 and msg2[1] == 0x01
        self.check("Msg2 is the 69-byte TLV-structured form (v1.5.0 format)",
                   len(msg2) == 69)
        siv_ct = None
        if ok:
            t, ln = struct.unpack_from("<HH", msg2, 3)
            ok = t == 0x0080 and ln == 54
            siv_ct = msg2[7:7 + 54]
        acc_rand = None
        if ok:
            pt = self._ref_siv_decrypt(siv_key, siv_ct)
            ok = pt is not None
            if ok:
                acc_rand = pt[:16]
                ok = (pt[16:32] == host_rand1
                      and pt[32:38] == LOCAL_BDADDR[::-1])
        self.check("Msg2 SIV verifies; echoes host rand + own BD_ADDR", ok)
        if acc_rand is None:
            return

        # --- Msg3 -> status + link key ---
        host_rand2 = bytes(range(0x70, 0x80))
        pt_host = host_rand1 + host_rand2 + acc_rand + acc_hint
        siv3 = ref_siv_encrypt(siv_key, pt_host)
        pdu = bytearray([0x03, 0x01, 1]) + struct.pack("<HH", 0x0080, 80) + siv3
        self.sent_l2cap.clear()
        self._run_cb(bytes(pdu))
        status = next((d for cid, d in self.sent_l2cap if cid == 0x0030), None)
        self.check("Msg3 accepted -> status SUCCESS",
                   status == b"\xff\x01\x00")
        rec = self._nv_record()
        self.check("ratchet committed to NV after Msg3",
                   rec and rec["ratchet"] == host_ratchet and rec["key"] == pend_key)
        # --- link-key hook serves the derived key ---
        info = self.buf + 0x500
        self.put(bytes(24), info)  # address at 0; key 6..22; key_type at 22
        self.put(REMOTE_BDADDR, info)
        self.call("mp_gap_get_link_key", info)
        got = self.get(info, 24)
        self.check("gap_get_link_key returns KDF3 key, type 0x05",
                   got[6:22] == ref_kdf3(host_rand2, acc_rand) and got[22] == 0x05
                   and self.orig_link_key_calls == 0)

    def test_swipe_volume_memory(self):
        print("== (S) stem-swipe volume memory (§15.4; §14.4 as corrected) ==")
        rec = self._nv_record()
        if not rec:
            print("  (skipped — no state; run after handshake test)")
            return
        B = self.buf
        addr_at, out_at, val_at = B + 0x800, B + 0x820, B + 0x840
        host = bytes([0x10, 0x22, 0x33, 0x44, 0x55, 0x66])
        self.put(host, addr_at)

        def ref_hash(a):
            h = 0x5A
            for b in a:
                h = (h * 31 + b) & 0xFF
            return h

        def tracked():
            # mp_state_t: swipe_level_stored / swipe_host_tag sit right
            # after the link-key cache (lk_cache) (offsets 310 / 311 in the C struct).
            head = struct.unpack("<I", self.get(self.cfg["l2cap_list"], 4))[0]
            return self.get(head + 310, 2)

        def do_read(selector, value, result):
            self.put(bytes([value]), val_at)
            self.swipe_read_result = result
            return self.call_regs("mp_swipe_read_trampoline", {
                UC_ARM_REG_R0: addr_at, UC_ARM_REG_R1: out_at,
                UC_ARM_REG_R2: 12, UC_ARM_REG_R4: selector,
                UC_ARM_REG_R5: val_at})

        def do_get(a=addr_at):
            return self.call_regs("mp_swipe_getter_trampoline", {
                UC_ARM_REG_R0: 1, UC_ARM_REG_R4: a})

        self.check("getter before any tracked read returns stock value",
                   do_get() == self.swipe_getter_result)
        rc = do_read(0, 7, 0)
        self.check("read hook passes the stock result through", rc == 0)
        self.check("stored level = value + 1 after a qualifying read",
                   tracked() == bytes([8, ref_hash(host)]))
        self.check("getter returns stored level - 1 while the host tag matches",
                   do_get() == 7)
        do_read(0, 9, 0)
        self.check("stored level updates on the next qualifying read",
                   do_get() == 9 and tracked()[0] == 10)
        bad = bytearray(host)
        bad[5] ^= 0xFF
        bad_at = B + 0x860
        self.put(bytes(bad), bad_at)
        self.check("getter for a different address returns stock value "
                   "(host-tag mismatch)", do_get(bad_at) == self.swipe_getter_result)
        self.swipe_level_max_value = 3
        self.check("getter bounded by the stock maximum level",
                   do_get() == self.swipe_getter_result)
        self.swipe_level_max_value = 0xFF
        do_read(1, 20, 0)
        self.check("selector != 0 read does not retrack", do_get() == 9)
        do_read(0, 30, 1)
        self.check("record-present read does not retrack", do_get() == 9)
        self.swipe_level_max_value = 10
        do_read(0, 20, 0)
        self.check("value above the stock count byte does not track",
                   do_get() == 9)
        self.swipe_level_max_value = 0xFF
        self.vol_did_vendor = 0x0094
        do_read(0, 40, 0)
        self.vol_did_vendor = 0x004C
        self.check("non-Apple DID vendor is not tracked", do_get() == 9)
        self._deletekeys()
        self.check("DeleteKeys clears counter + checksum with the cache",
                   tracked() == b"\x00\x00")
        self.check("getter after DeleteKeys returns stock value",
                   do_get() == self.swipe_getter_result)
        # Restore the provisioned state the later groups expect.
        self._sendkeys([(0x0008, bytes(range(0x40, 0x50))),
                        (0x0010, bytes(range(0x50, 0x60)))])
        rec = self._nv_record()
        self.check("re-provisioned for later tests",
                   rec and rec["has_cloud"] == 1)

    def _ref_siv_decrypt(self, key32, siv_ct):
        if len(siv_ct) < 16:
            return None
        v, ct = siv_ct[:16], siv_ct[16:]
        ctr = bytearray(v)
        ctr[8] &= 0x7F
        ctr[12] &= 0x7F
        out = bytearray()
        low = int.from_bytes(ctr[12:16], "big")
        for off in range(0, len(ct), 16):
            ctr[12:16] = low.to_bytes(4, "big")
            low += 1
            ks = unpack_tb.aes_encrypt_block(key32[16:], bytes(ctr))
            out += bytes(a ^ b for a, b in zip(ct[off:off + 16], ks))
        if ref_s2v(key32[:16], bytes(out)) != v:
            return None
        return bytes(out)

    def _run_cb(self, pdu):
        ind = self.buf + 0x600
        payload_at = self.put(pdu, self.buf + 0x700)
        self.put(struct.pack("<HHIH", 0x0042, 0x0030, payload_at, len(pdu)), ind)
        self.call("mp_l2cap_cid30_cb", 3, 0, ind)

    def test_anydevice(self):
        print("== any-device provisioning (Task T: P1/P2/P3 + scoped DeleteKeys) ==")
        rec = self._nv_record()
        if not rec or rec["has_cloud"] != 1:
            print("  (skipped — device not provisioned by the handshake test)")
            return
        K1 = bytes(range(0x40, 0x50))   # handshake-test key/hint
        H1 = bytes(range(0x50, 0x60))
        K2, H2 = bytes(range(0x80, 0x90)), bytes(range(0x90, 0xA0))
        K3, H3 = bytes(range(0xA0, 0xB0)), bytes(range(0xB0, 0xC0))

        # --- P1: split provisioning, macOS pattern (key and hint in
        # separate 0x0031 packets). A changed key must invalidate the
        # previously held hint. ---
        self._sendkeys([(0x0008, K2)])
        rec = self._nv_record()
        self.check("P1 key-only packet: key stored, ratchet reset, NOT provisioned",
                   rec and rec["key"] == K2 and rec["ratchet"] == 1
                   and rec["has_cloud"] == 0 and (rec["prov"] & 3) == 1)
        pdu = bytearray([0x01, 0x01, 3])
        for t, v in ((0x0010, H2), (0x0020, bytes(range(0x60, 0x70))),
                     (0x0100, struct.pack("<I", 1))):
            pdu += struct.pack("<HH", t, len(v)) + v
        self.check("P1 half-provisioned: Msg1 -> KEY_NOT_FOUND",
                   self._cid30_status(bytes(pdu)) == b"\xff\x01\x02")
        self._sendkeys([(0x0010, H2)])
        rec = self._nv_record()
        self.check("P1 hint-only packet completes provisioning",
                   rec and rec["has_cloud"] == 1 and rec["hint"] == H2
                   and (rec["prov"] & 3) == 3)
        self.check("P1 split-provisioned handshake succeeds",
                   self._handshake(K2, H2, 1, 1))

        # --- P2: ratchet TLV adopted alongside a changed key (the
        # paper's re-send-after-ratchet flow) ---
        self._sendkeys([(0x0008, K3), (0x0010, H3),
                        (0x0100, struct.pack("<I", 7))])
        rec = self._nv_record()
        self.check("P2 key+hint+ratchet TLV: ratchet adopted, key as sent",
                   rec and rec["key"] == K3 and rec["hint"] == H3
                   and rec["ratchet"] == 7 and rec["has_cloud"] == 1)
        self.check("P2 handshake at adopted ratchet 7",
                   self._handshake(K3, H3, 7, 7))

        # --- P2b: ratchet-only TLV ratchets the stored key forward ---
        self._sendkeys([(0x0100, struct.pack("<I", 9))])
        rec = self._nv_record()
        K3r = ref_kdf1(K3, 2)
        self.check("P2 ratchet-only TLV: stored key ratcheted, ratchet=9",
                   rec and rec["ratchet"] == 9 and rec["key"] == K3r)
        self._sendkeys([(0x0100, struct.pack("<I", 4))])
        rec = self._nv_record()
        self.check("P2 backwards ratchet-only TLV ignored",
                   rec and rec["ratchet"] == 9 and rec["key"] == K3r)
        self._sendkeys([(0x0100, struct.pack("<I", 9 + 65))])
        rec = self._nv_record()
        self.check("P2 over-cap ratchet-only TLV ignored",
                   rec and rec["ratchet"] == 9 and rec["key"] == K3r)
        self.check("P2 handshake after AACP ratchet to 9",
                   self._handshake(K3r, H3, 9, 9))

        # --- P3: full CID 0x0030 surface ---
        self.check("P3 Ping -> status SUCCESS",
                   self._cid30_status(bytes([0xF0, 0x01])) == b"\xff\x01\x00")
        self.check("P3 unknown opcode -> status INVALID_PARAMETERS (not silence)",
                   self._cid30_status(bytes([0x77, 0x01])) == b"\xff\x01\x03")
        pdu = bytearray([0x04, 0x01, 1]) + struct.pack("<HH", 0x0100, 4) \
            + struct.pack("<I", 12)
        self.check("P3 Ratchet message -> SUCCESS",
                   self._cid30_status(bytes(pdu)) == b"\xff\x01\x00")
        rec = self._nv_record()
        K3rr = ref_kdf1(K3r, 3)
        self.check("P3 Ratchet message ratcheted stored key to 12",
                   rec and rec["ratchet"] == 12 and rec["key"] == K3rr)
        self.check("P3 Ratchet message no-op at current value",
                   self._cid30_status(bytes(pdu)) == b"\xff\x01\x00")
        pdu = bytearray([0x04, 0x01, 1]) + struct.pack("<HH", 0x0100, 4) \
            + struct.pack("<I", 12 + 100)
        self.check("P3 Ratchet message over-cap -> KEY_NOT_FOUND, state kept",
                   self._cid30_status(bytes(pdu)) == b"\xff\x01\x02")
        rec = self._nv_record()
        self.check("P3 state unchanged after over-cap Ratchet",
                   rec and rec["ratchet"] == 12 and rec["key"] == K3rr)
        self.check("P3 handshake after Ratchet message to 12",
                   self._handshake(K3rr, H3, 12, 12))

        # --- RequestKeys completeness (design P3) ---
        seen = self._requestkeys(0x0018)
        self.check("RequestKeys mask 0x0018 returns held accKey+accHint",
                   seen is not None and seen.get(0x0008) == K3rr
                   and seen.get(0x0010) == H3)
        seen = self._requestkeys(0x0200)
        rec = self._nv_record()
        self.check("RequestKeys guest-only mask falls back to identity set",
                   seen is not None and seen.get(0x0001) == rec["irk"]
                   and seen.get(0x0004) == rec["enc"])

        # --- Scoped DeleteKeys (design P4); F3 full-clear is asserted
        # separately by test_deletekeys on a type-less packet ---
        irk0, enc0 = rec["irk"], rec["enc"]
        self._deletekeys([0x0010])
        rec = self._nv_record()
        self.check("Scoped delete (hint): hint gone, key/ratchet/identity kept",
                   rec and rec["hint"] == bytes(16) and rec["has_cloud"] == 0
                   and rec["key"] == K3rr and rec["ratchet"] == 12
                   and rec["irk"] == irk0 and rec["enc"] == enc0)
        self._sendkeys([(0x0010, H3)])
        rec = self._nv_record()
        self.check("Scoped delete: hint re-supply restores provisioning",
                   rec and rec["has_cloud"] == 1)
        self._deletekeys([0x0008])
        rec = self._nv_record()
        self.check("Scoped delete (key): key gone, ratchet reset, hint kept",
                   rec and rec["key"] == bytes(16) and rec["ratchet"] == 1
                   and rec["hint"] == H3 and rec["has_cloud"] == 0
                   and rec["irk"] == irk0)
        # leave a clean iOS-pattern provisioned state for the tests
        # that follow (ble_adv / DeleteKeys full-clear)
        self._sendkeys([(0x0008, K1), (0x0010, H1)])
        rec = self._nv_record()
        self.check("Re-provisioned (combined packet) for later tests",
                   rec and rec["has_cloud"] == 1 and rec["ratchet"] == 1)

    def test_siv_large(self, expect):
        print(f"== AES-SIV beyond the 80-byte staging buffer (F5, expect: {expect}) ==")
        B = self.buf
        sivkey = bytes(range(32))
        for n in (100, 200):
            pt = bytes((i * 7 + n) & 0xFF for i in range(n))
            self.put(sivkey, B)
            self.put(pt, B + 0x100)
            self.call("mp_aes_siv_encrypt", B, B + 0x100, n, B + 0x400)
            got = self.get(B + 0x400, n + 16)
            matches = got == ref_siv_encrypt(sivkey, pt)
            if expect == "fixed":
                self.check(f"AES-SIV encrypt len={n} matches RFC 5297 reference",
                           matches)
            else:
                # Shipped s2v_no_ad leaves its output uninitialised past
                # 80 bytes (finding F5) — undefined behaviour, reported
                # for the record, not asserted.
                print(f"  [INFO] shipped len={n}: output "
                      f"{'happens to match' if matches else 'does NOT match'} "
                      f"the reference (uninitialised-output path)")

    def test_case_sounds(self):
        print("== charging case sounds (case-analysis D3/B1) ==")
        CFG_ON = bytes([0x04, 0x00, 0x04, 0x00, 0x09, 0x00, 0x31, 0x01,
                        0x00, 0x00, 0x00])
        CFG_OFF = bytes([0x04, 0x00, 0x04, 0x00, 0x09, 0x00, 0x31, 0x02,
                         0x00, 0x00, 0x00])

        def vol(v):
            return bytes([0x04, 0x00, 0x04, 0x00, 0x09, 0x00, 0x40, v,
                          0x00, 0x00, 0x00])

        def write(pkt):
            self.sent_aacp.clear()
            self.put(pkt, self.buf)
            rc = self.call("mp_aacp_handle_ext", 0, self.buf, len(pkt))
            return rc, [p for _, p in self.sent_aacp]

        def raw():
            rec = self._nv_record()
            return rec["raw"] if rec else b""

        self.check("defaults at init: INIT+ENABLED flags set, volume 100",
                   len(raw()) == 100 and (raw()[7] & 0x03) == 0x03
                   and raw()[98] == 100)

        # Post-registration push: keys response, then 0x31, then 0x40.
        self.sent_aacp.clear()
        self.call("mp_aacp_send_0031_hook", 0, self.buf, 0)
        sent = [p for _, p in self.sent_aacp]
        self.check("push = keys packet, 0x31 config (on), 0x40 volume (100)",
                   len(sent) == 3 and sent[0][4] == 0x31
                   and sent[1] == CFG_ON and sent[2] == vol(100),
                   f"sent={[p.hex() for p in sent]}")

        # Control writes: apply + persist + echo.
        rc, resp = write(CFG_OFF)
        self.check("0x31 write off: handled, echoed, persisted",
                   rc == 1 and resp == [CFG_OFF] and (raw()[7] & 0x02) == 0)
        rc, resp = write(CFG_ON)
        self.check("0x31 write on: handled, echoed, persisted",
                   rc == 1 and resp == [CFG_ON] and (raw()[7] & 0x02) == 0x02)
        rc, resp = write(vol(150))
        self.check("0x40 write 150: clamped to 100 in echo and record",
                   rc == 1 and resp == [vol(100)] and raw()[98] == 100)
        rc, resp = write(vol(55))
        self.check("0x40 write 55: echoed and persisted",
                   rc == 1 and resp == [vol(55)] and raw()[98] == 55)

        # Other control identifiers stay stock's business.
        rc, resp = write(bytes([0x04, 0x00, 0x04, 0x00, 0x09, 0x00, 0x1F,
                                0x32, 0x00, 0x00, 0x00]))
        self.check("0x09 write for identifier 0x1F: NOT claimed",
                   rc == 0 and resp == [])

        # The legacy 12 3A bearer: applies, and the answer syncs 0x31.
        rc, resp = write(bytes([0x12, 0x3A, 0x00, 0x01, 0x00, 0x08, 0x01]))
        self.check("12 3A off: handled, 0x31 config (off) returned, persisted",
                   rc == 1 and resp == [CFG_OFF] and (raw()[7] & 0x02) == 0)
        rc, resp = write(bytes([0x12, 0x3A, 0x00, 0x01, 0x00, 0x08, 0x00]))
        self.check("12 3A on: handled, 0x31 config (on) returned, persisted",
                   rc == 1 and resp == [CFG_ON] and (raw()[7] & 0x02) == 0x02)

        # The push reflects the CURRENT state, not the defaults.
        write(CFG_OFF)
        self.sent_aacp.clear()
        self.call("mp_aacp_send_0031_hook", 0, self.buf, 0)
        sent = [p for _, p in self.sent_aacp]
        self.check("push after writes: 0x31 (off), 0x40 (55)",
                   len(sent) == 3 and sent[1] == CFG_OFF
                   and sent[2] == vol(55))

        # Restore defaults for the groups that run after this one.
        write(CFG_ON)
        write(vol(100))

    def test_ble_adv(self):
        print("== BLE advertisement encryption ==")
        rec = self._nv_record()
        if not rec:
            print("  (skipped — no state; run after handshake test)")
            return
        adv = self.cfg["adv_buf"]
        probe = bytes([0x11, 0x22, 0x33])
        self.put(probe, adv + 0x10)
        self.call("mp_ble_adv_encrypt")
        pt = bytearray(16)
        pt[1], pt[2], pt[3] = probe
        want = unpack_tb.aes_encrypt_block(rec["enc"], bytes(pt))
        self.check("adv payload tail = AES-ECB(EncKey, probe)",
                   self.get(adv + 0x0F, 16) == want)

    def test_deletekeys(self, expect):
        print(f"== DeleteKeys semantics (expect: {expect}) ==")
        before = self._nv_record()
        if not before or before["has_cloud"] != 1:
            print("  (skipped — device not provisioned)")
            return
        pkt = bytearray(7)
        pkt[4] = 0x32
        self.put(bytes(pkt), self.buf)
        self.call("mp_aacp_handle_ext", 0, self.buf, len(pkt))
        after = self._nv_record()
        self.check("DeleteKeys clears cloud keys + ratchet",
                   after and after["has_cloud"] == 0 and after["key"] == bytes(16)
                   and after["hint"] == bytes(16) and after["ratchet"] == 1)
        if expect == "shipped":
            self.check("F3 (shipped): IRK/EncKey survive DeleteKeys",
                       after["irk"] == before["irk"] and after["enc"] == before["enc"])
            self.check("F3 (shipped): fc IRK + master addr survive DeleteKeys",
                       after["fc"] == before["fc"] and after["master"] == before["master"])
        else:
            self.check("F3 (fixed): IRK/EncKey regenerated, non-zero",
                       after["irk"] != before["irk"] and after["enc"] != before["enc"]
                       and after["irk"] != bytes(16) and after["enc"] != bytes(16))
            self.check("F3 (fixed): fc IRK + master addr cleared",
                       after["fc"] == bytes(16) and after["master"] == bytes(6))

    def test_atci(self, cm4):
        print("== ATCI stub + F8 table entries ==")
        rc = self.call("mp_atci_stub", self.buf)
        self.check("mp_atci_stub returns 1 (success)", rc == 1)
        if cm4 is None:
            print("  (no table image supplied: table-entry check skipped —")
            print("   the entries are a property of a patched CM4; for rebuilt")
            print("   modules pass the CM4 the build script produced from the")
            print("   same link via --atci-cm4)")
            return
        stub = (self.cfg["module_base"] + self.symbols["mp_atci_stub"]) | 1
        names = []
        for field in self.cfg["atci_fields"]:
            val = struct.unpack_from("<I", cm4, field - CM4_BASE)[0]
            name_ptr = struct.unpack_from("<I", cm4, field - 4 - CM4_BASE)[0]
            end = cm4.index(b"\x00", name_ptr - CM4_BASE)
            names.append(cm4[name_ptr - CM4_BASE:end].decode("ascii", "replace"))
            self.check(f"ATCI handler @{field:#x} -> mp_atci_stub", val == stub)
        print(f"  (entries are for: {', '.join(names)})")


def test_migration(model, module, symbols, cm4):
    """A record written by the SHIPPED build (has_cloud_keys=1,
    provisioning bits never written) must be upgraded in place (P1):
    both bits set on load, keys/ratchet preserved, and a later
    same-key-only packet must not drop the held hint."""
    print("== shipped-format record migration (P1) ==")
    h = Harness(model, module, symbols, cm4)
    irk, enc = bytes(range(0x20, 0x30)), bytes(range(0x30, 0x40))
    key, hint = bytes(range(0xC0, 0xD0)), bytes(range(0xD0, 0xE0))
    rec = bytearray(100)
    struct.pack_into("<I", rec, 0, 0x31504D41)  # 'AMP1'
    rec[4] = 1                                  # has_cloud_keys
    struct.pack_into("<I", rec, 8, 5)           # ratchet
    rec[12:28], rec[28:44] = irk, enc
    rec[44:60], rec[60:76] = key, hint
    h.nv[0xFC20] = bytes(rec)
    h.call("mp_init_hook")
    r = h._nv_record()
    h.check("migration set both provisioning bits",
            r is not None and (r["prov"] & 3) == 3)
    h.check("migration kept key/hint/ratchet/identity",
            r is not None and r["key"] == key and r["hint"] == hint
            and r["ratchet"] == 5 and r["irk"] == irk)
    h._sendkeys([(0x0008, key)])
    r = h._nv_record()
    h.check("same-key-only packet keeps provisioned state",
            r is not None and r["has_cloud"] == 1)
    h.check("handshake on migrated record @ ratchet 5",
            h._handshake(key, hint, 5, 5))
    return h.failures


def test_case_migration(model, module, symbols, cm4):
    """A record written before the case-tone fields existed
    (reserved[1]/pad zero) must gain the genuine defaults at init —
    case tone enabled, volume 100 — without disturbing the rest of
    the record (D3/B1)."""
    print("== pre-case-sounds record migration (D3/B1) ==")
    h = Harness(model, module, symbols, cm4)
    irk, enc = bytes(range(0x20, 0x30)), bytes(range(0x30, 0x40))
    rec = bytearray(100)
    struct.pack_into("<I", rec, 0, 0x31504D41)  # 'AMP1'
    rec[12:28], rec[28:44] = irk, enc
    h.nv[0xFC20] = bytes(rec)
    h.call("mp_init_hook")
    r = h._nv_record()
    raw = r["raw"] if r else b""
    h.check("migration set INIT+ENABLED and volume 100",
            len(raw) == 100 and (raw[7] & 0x03) == 0x03 and raw[98] == 100)
    h.check("migration kept identity material",
            r is not None and r["irk"] == irk and r["enc"] == enc)
    return h.failures


def test_diagnostics(h):
    """Diagnostics build (P6): the provisioning flow above must have
    been mirrored into the scratch NVKEY 0xFC21 ring record."""
    print("== diagnostics build event mirror (P6) ==")
    raw = h.nv.get(0xFC21)
    if not h.check("diag record written to NVKEY 0xFC21",
                   raw is not None and len(raw) == 64):
        return
    magic, head, count = struct.unpack_from("<IBB", raw, 0)
    events = raw[6:6 + 58]
    h.check("diag record magic/head/count sane",
            magic == 0x3144504D and count > 0 and head < 58)
    h.check("diag ring captured Ping (0x0B) and scoped DeleteKeys (0x08)",
            0x0B in events[:count] and 0x08 in events[:count])
    h.check("diag ring captured provisioning (0x05) and Msg1 (0x09)",
            0x05 in events[:count] and 0x09 in events[:count])


def load_symbols(elf, base_addr=None):
    import shutil
    import subprocess
    nm = os.environ.get("MP_NM") or shutil.which("arm-none-eabi-nm")
    if not nm:
        raise SystemExit("arm-none-eabi-nm not found (set MP_NM)")
    out = subprocess.run([nm, "--print-size", elf],
                         capture_output=True, text=True, check=True)
    syms = {}
    base = base_addr
    for line in out.stdout.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in "tT":
            syms[p[3]] = int(p[0], 16)
            if base is None and p[3] == "xor16":
                base = int(p[0], 16)
        elif len(p) == 3 and p[1] in "tT":
            # Size-less text symbols (the assembly trampolines carry
            # no .size directive): address, type, name.
            syms[p[2]] = int(p[0], 16)
    if base is None:
        raise SystemExit(f"xor16 not found in {elf} and no base given")
    return {k: v - base for k, v in syms.items()}


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--model", choices=sorted(STOCK), required=True)
    ap.add_argument("--module", required=True, help="module image (0x1F80 bytes)")
    ap.add_argument("--elf", help="ELF the module was linked from (symbols via nm)")
    ap.add_argument("--cm4", help="full CM4 image (stock data; F8 table "
                                  "checks when the module is the shipped one)")
    ap.add_argument("--atci-cm4", help="patched CM4 produced from the same "
                                       "link as --module (F8 table checks "
                                       "for rebuilt modules)")
    ap.add_argument("--expect-deletekeys", choices=("shipped", "fixed"),
                    default="shipped")
    ap.add_argument("--expect-f5", choices=("shipped", "fixed"), default=None,
                    help="defaults to --expect-deletekeys")
    ap.add_argument("--expect-diagnostics", action="store_true",
                    help="module was built with -DMP_DIAGNOSTICS: assert "
                         "the P6 event mirror in NVKEY 0xFC21")
    ap.add_argument("--anydevice", action="store_true",
                    help="also run the Task T any-device vectors "
                         "(design P1-P6) and the record-migration test; "
                         "these assert the NEW behaviour and fail "
                         "against the shipped module by design — omit "
                         "for shipped-behaviour characterisation runs")
    ap.add_argument("--swipe-volume-memory", action="store_true",
                    help="also run the (S) stem-swipe volume memory "
                         "vectors (catalogue §15.4); "
                         "new behaviour, fails against the shipped "
                         "module by design")
    ap.add_argument("--case-sounds", action="store_true",
                    help="also run the charging-case-sounds vectors "
                         "(case-analysis D3/B1) and the pre-feature "
                         "record-migration test; new behaviour, fails "
                         "against the shipped module by design")
    args = ap.parse_args()

    with open(args.module, "rb") as f:
        module = f.read()
    cm4 = None
    if args.cm4:
        with open(args.cm4, "rb") as f:
            cm4 = f.read()
    atci_cm4 = None
    if args.atci_cm4:
        with open(args.atci_cm4, "rb") as f:
            atci_cm4 = f.read()
    elif not args.elf:
        atci_cm4 = cm4  # shipped module: its own CM4 carries its entries
    # Anchor ELF symbols at the model's module base: the 865/705 link
    # (pinned LINK_ORDER) happens to place xor16 there, but the S605
    # link orders functions by source file, so xor16 sits mid-module
    # and only the link base itself is a sound anchor.
    symbols = (load_symbols(args.elf, STOCK[args.model]["module_base"])
               if args.elf else dict(SHIPPED_SYMBOLS))

    h = Harness(args.model, module, symbols, cm4)
    h.test_crypto()
    h.test_siv_large(args.expect_f5 or args.expect_deletekeys)
    h.test_handshake()
    if args.swipe_volume_memory:
        h.test_swipe_volume_memory()
    if args.anydevice:
        h.test_anydevice()
    if args.case_sounds:
        h.test_case_sounds()
    h.test_ble_adv()
    h.test_deletekeys(args.expect_deletekeys)
    h.test_atci(atci_cm4)
    failures = list(h.failures)
    if args.anydevice:
        if args.expect_diagnostics:
            test_diagnostics(h)
            failures = list(h.failures)
        failures += test_migration(args.model, module, symbols, cm4)
    if args.case_sounds:
        failures += test_case_migration(args.model, module, symbols, cm4)
    print()
    if failures:
        print(f"RESULT: {len(failures)} FAILURE(S): {failures}")
        return 1
    print("RESULT: all checks passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
