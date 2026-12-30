#!/usr/bin/env python3
"""Task NT gate (i): C-vs-Rust differential for the MagicPairing
module, over the module's exercisable surface.

Drives two instances of the stock Unicorn harness
(scripts/magicpairing/unicorn_harness.py) — one loaded with the
C module build, one with the Rust port build, same model — through
one identical scripted battery: first-boot init, the crypto entry
points (SIV encrypt/decrypt across lengths 0..200 including the
>80-byte F5 path, KDF1/2/3, RPA, ECB, the memory primitives),
SendKeys provisioning in all its P1 forms, RequestKeys,
the 0x0031 send hook, the full Msg1->Msg2->Msg3 handshake,
the CID 0x0030 Ratchet/Ping/unknown/bad-version surface, AWS
partner sync receive, the D3 case-tone bearers, scoped + full
DeleteKeys (F3), the §15.4 swipe hooks through their
trampolines, the link-key hook, the InfoRsp hook, the ATCI stub
and BLE advertisement encryption — plus a second, stateless pair
of instances for the no-state paths.

After EVERY step the full observable state is compared:
return value (where the ABI defines one), the NV store, every
mock interaction log (RNG draws, L2CAP/AACP/AWS sends, RPA
sets, link-key fall-throughs, swipe gate calls), the allocator
cursors, and the state/heap/connection/buffer/packet-pool/
list-head/advertisement memory regions. Any divergence aborts
with the step name and the first differing observable.

The same run produces the MZ-format instruction counts: a
UC_HOOK_CODE counter over the module's address range counts
executed instructions per battery section per build (the mock
stock functions are Python and are not counted; the count is
the module's own executed instructions over this battery, the
counting route named in RESULTS-NT). Seconds are the standing
lower-bound estimate: instructions / 208 MHz at CPI 1.0.

Usage:
  mp_diff_test.py --model 865 \
      --c-module base/module.bin --c-elf base/module.elf \
      --rust-module rust/module.bin --rust-elf rust/module.elf
Exit 0 iff every step is identical.
"""

import argparse
import importlib.util
import struct
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[3]
HARNESS_PATH = DECOMP.parent / "scripts" / "magicpairing" / "unicorn_harness.py"

spec = importlib.util.spec_from_file_location("mp_harness", HARNESS_PATH)
mp = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mp)

from unicorn import UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import (  # noqa: E402
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R4, UC_ARM_REG_R5,
)

CLOCK_HZ = 208_000_000


class CountedHarness(mp.Harness):
    """The stock harness + an executed-instruction counter
    over the module's own address range."""

    def __init__(self, model, module, symbols):
        super().__init__(model, module, symbols)
        self.insns = 0
        base = self.cfg["module_base"]
        self.uc.hook_add(UC_HOOK_CODE, self._count,
                         begin=base, end=base + 0x2000)

    def _count(self, uc, address, size, _):
        self.insns += 1


def snapshot(h):
    """Every observable the battery can distinguish."""
    regions = {}
    for name, (at, n) in {
        "heap": (0x20001000, 0x1000),
        "conn": (0x20002000, 0x100),
        "buf": (0x20003000, 0x1000),
        "local": (0x20004000, 0x100),
        "pktpool": (0x20010000, 0x1000),
        "listhead": (h.cfg["l2cap_list"], 16),
        "adv": (h.cfg["adv_buf"], 0x40),
    }.items():
        regions[name] = h.get(at, n)
    return {
        "nv": dict(h.nv),
        "rng_log": list(h.rng_log),
        "sent_l2cap": list(h.sent_l2cap),
        "sent_aacp": list(h.sent_aacp),
        "sent_aws": list(h.sent_aws),
        "rpa_log": list(h.rpa_log),
        "orig_link_key_calls": h.orig_link_key_calls,
        "swipe_read_calls": list(h.swipe_read_calls),
        "swipe_getter_calls": h.swipe_getter_calls,
        "heap": h.heap,
        "pkt_next": h.pkt_next,
        "mem": regions,
    }


def first_diff(a, b, path=""):
    if type(a) is not type(b):
        return f"{path}: type {type(a).__name__} vs {type(b).__name__}"
    if isinstance(a, dict):
        for k in sorted(set(a) | set(b), key=str):
            if k not in a:
                return f"{path}.{k}: only in Rust"
            if k not in b:
                return f"{path}.{k}: only in C"
            d = first_diff(a[k], b[k], f"{path}.{k}")
            if d:
                return d
        return None
    if isinstance(a, (list, tuple)):
        if len(a) != len(b):
            return f"{path}: length {len(a)} vs {len(b)}"
        for i, (x, y) in enumerate(zip(a, b)):
            d = first_diff(x, y, f"{path}[{i}]")
            if d:
                return d
        return None
    if isinstance(a, bytes):
        if a != b:
            for i, (x, y) in enumerate(zip(a, b)):
                if x != y:
                    return (f"{path}: first diff at byte {i}: "
                            f"{x:#04x} vs {y:#04x}")
            return f"{path}: length {len(a)} vs {len(b)}"
        return None
    if a != b:
        return f"{path}: {a!r} vs {b!r}"
    return None


class Battery:
    def __init__(self, hc, hr):
        self.hc, self.hr = hc, hr
        self.counts = {}   # section -> [c_insns, r_insns]
        self.section = "setup"
        self.steps = 0

    def run(self, name, fn, compare_ret=True):
        """Run fn(h) on both builds under the current section;
        compare return values and full snapshots."""
        c0, r0 = self.hc.insns, self.hr.insns
        rc = fn(self.hc)
        rr = fn(self.hr)
        dc, dr = self.hc.insns - c0, self.hr.insns - r0
        agg = self.counts.setdefault(self.section, [0, 0])
        agg[0] += dc
        agg[1] += dr
        self.steps += 1
        if compare_ret and rc != rr:
            raise SystemExit(f"DIVERGENCE at step {name!r}: "
                             f"return {rc!r} (C) vs {rr!r} (Rust)")
        sc, sr = snapshot(self.hc), snapshot(self.hr)
        # The one layout-dependent observable: the state's
        # node.cb field holds this build's own
        # mp_l2cap_cid30_cb address (the modules' internal
        # layouts legitimately differ). Verify each build's
        # cb points at its own callback, then mask the field
        # out of the compared snapshot.
        for h, snap in ((self.hc, sc), (self.hr, sr)):
            heap = snap["mem"]["heap"]
            magic = struct.unpack_from("<I", heap, 12)[0]
            if magic == 0x31504D41:
                cb = struct.unpack_from("<I", heap, 6)[0]
                want = (h.cfg["module_base"] + h.symbols["mp_l2cap_cid30_cb"]) | 1
                if cb != want:
                    raise SystemExit(
                        f"DIVERGENCE at step {name!r}: state node.cb "
                        f"{cb:#010x}, expected this build's callback {want:#010x}")
                snap["mem"]["heap"] = heap[:6] + b"\x00" * 4 + heap[10:]
        d = first_diff(sc, sr)
        if d:
            raise SystemExit(f"DIVERGENCE at step {name!r}: {d}")

    def set_section(self, name):
        self.section = name


# ---------------------------------------------------------------------------
# Battery sections. Each step is a function of one harness; the
# driver runs it on both and compares everything observable.
# ---------------------------------------------------------------------------

def sec_crypto(b):
    b.set_section("crypto")
    key = bytes(range(16))
    key32 = bytes(range(32))
    pt_for = lambda n: bytes((i * 7 + n) & 0xFF for i in range(n))  # noqa: E731

    def ecb(h):
        h.put(key); h.put(bytes(range(16)), h.buf + 0x100)
        h.call("mp_aes128_ecb", h.buf, h.buf + 0x100, h.buf + 0x200)
        return h.get(h.buf + 0x200, 16)
    b.run("ecb", ecb)

    for n in (0, 1, 15, 16, 17, 31, 32, 38, 48, 64, 65, 80, 81, 96, 128, 200):
        def siv_enc(h, n=n):
            h.put(key32); h.put(pt_for(n), h.buf + 0x100)
            h.call("mp_aes_siv_encrypt", h.buf, h.buf + 0x100, n, h.buf + 0x400)
            return h.get(h.buf + 0x400, n + 16)
        b.run(f"siv_encrypt_len{n}", siv_enc)

        def siv_dec(h, n=n):
            # decrypt the ciphertext this same build just made is
            # not a cross-build observable; decrypt a fixed
            # reference ciphertext instead (built once, below).
            h.put(key32); h.put(REF_CT[n], h.buf + 0x100)
            rc = h.call("mp_aes_siv_decrypt", h.buf, h.buf + 0x100,
                        n + 16, h.buf + 0x400)
            return (rc, h.get(h.buf + 0x400, n))
        b.run(f"siv_decrypt_len{n}", siv_dec)

        def siv_dec_bad(h, n=n):
            bad = bytearray(REF_CT[n]); bad[3] ^= 0x01
            h.put(key32); h.put(bytes(bad), h.buf + 0x100)
            rc = h.call("mp_aes_siv_decrypt", h.buf, h.buf + 0x100,
                        n + 16, h.buf + 0x400)
            return (rc, h.get(h.buf + 0x400, n))
        b.run(f"siv_decrypt_tampered_len{n}", siv_dec_bad)

    for steps in (0, 1, 3, 64, 65):
        def kdf1(h, steps=steps):
            h.put(key)
            h.call("mp_kdf1_ratchet", h.buf, steps)
            return h.get(h.buf, 16)
        b.run(f"kdf1_steps{steps}", kdf1)

    def kdf2(h):
        h.put(key)
        h.call("mp_kdf2_siv_key", h.buf, h.buf + 0x100)
        return h.get(h.buf + 0x100, 32)
    b.run("kdf2", kdf2)

    for a, bb in ((bytes(range(16)), bytes(range(16, 32))),
                  (b"\xff" * 16, bytes(16)),
                  (bytes(16), b"\xa5" * 16)):
        def kdf3(h, a=a, bb=bb):
            h.put(a); h.put(bb, h.buf + 0x100)
            h.call("mp_kdf3_link_key", h.buf, h.buf + 0x100, h.buf + 0x200)
            return h.get(h.buf + 0x200, 16)
        b.run("kdf3", kdf3)

    for rand3 in (b"\x00\x00\x00", b"\xff\xff\xff", b"\x12\x34\x56"):
        def rpa(h, rand3=rand3):
            h.put(key); h.put(rand3, h.buf + 0x100)
            h.call("mp_derive_ble_rpa", h.buf, h.buf + 0x100, h.buf + 0x200)
            return h.get(h.buf + 0x200, 6)
        b.run("rpa", rpa)

    def mem_prims(h):
        h.put(bytes(range(32))); h.put(bytes(range(32)), h.buf + 0x100)
        h.put(b"\x00" * 16 + b"\x01" + b"\x00" * 15, h.buf + 0x200)
        r = []
        r.append(h.call("mp_memcmp", h.buf, h.buf + 0x100, 32))
        r.append(h.call("mp_memcmp", h.buf, h.buf + 0x200, 32))
        r.append(h.call("mp_is_all_zero", h.buf + 0x300, 0))
        h.put(bytes(16), h.buf + 0x300)
        r.append(h.call("mp_is_all_zero", h.buf + 0x300, 16))
        h.call("mp_memset", h.buf + 0x300, 0x5A, 24)
        r.append(h.get(h.buf + 0x300, 24))
        h.call("mp_memcpy", h.buf + 0x380, h.buf, 32)
        r.append(h.get(h.buf + 0x380, 32))
        return tuple(r)
    b.run("memory_primitives", mem_prims)


def sec_stateful(b):
    h0 = b.hc  # values are read off the C side; snapshots enforce equality
    b.set_section("init")
    b.run("init_first", lambda h: h.call("mp_init_hook"), compare_ret=False)
    b.run("init_second", lambda h: h.call("mp_init_hook"), compare_ret=False)

    b.set_section("sendkeys")
    K = bytes(range(0x40, 0x50))
    H = bytes(range(0x50, 0x60))
    FC = bytes(range(0x60, 0x70))
    MA = bytes([1, 2, 3, 4, 5, 6])
    b.run("sendkeys_full", lambda h: h._sendkeys(
        [(0x0008, K), (0x0010, H), (0x0100, struct.pack("<I", 7)),
         (0x1000, FC), (0x2000, MA)]))
    b.run("sendkeys_same_key_ratchet9", lambda h: h._sendkeys(
        [(0x0008, K), (0x0100, struct.pack("<I", 9))]))
    b.run("sendkeys_ratchet_only_11", lambda h: h._sendkeys(
        [(0x0100, struct.pack("<I", 11))]))
    b.run("sendkeys_ratchet_too_far", lambda h: h._sendkeys(
        [(0x0100, struct.pack("<I", 200))]))
    b.run("sendkeys_changed_key_no_ratchet", lambda h: h._sendkeys(
        [(0x0008, bytes(range(0x70, 0x80)))]))
    b.run("sendkeys_hint_only", lambda h: h._sendkeys([(0x0010, H)]))
    b.run("sendkeys_unknown_tlv", lambda h: h._sendkeys(
        [(0x0777, b"\x01\x02\x03")]))
    b.run("sendkeys_truncated", lambda h: h._sendkeys(
        [(0x0008, K[:8])]))

    b.set_section("requestkeys")
    for mask in (0, 0x0005, 0x011D, 0x0200, 0xFFFF):
        b.run(f"requestkeys_mask{mask:#06x}",
              lambda h, mask=mask: h._requestkeys(mask))
    b.run("send_0031_hook", lambda h: h.call(
        "mp_aacp_send_0031_hook", 1, h.buf, 8), compare_ret=False)

    b.set_section("handshake")
    rec = h0._nv_record()
    b.run("handshake_same_ratchet", lambda h: h._handshake(
        rec["key"], rec["hint"], rec["ratchet"], rec["ratchet"]))
    rec = h0._nv_record()
    b.run("handshake_host_ahead3", lambda h: h._handshake(
        rec["key"], rec["hint"], rec["ratchet"], rec["ratchet"] + 3))
    b.run("msg1_wrong_hint", lambda h: h._cid30_status(
        bytes([0x01, 0x01, 3])
        + struct.pack("<HH", 0x0010, 16) + b"\x99" * 16
        + struct.pack("<HH", 0x0020, 16) + bytes(range(16))
        + struct.pack("<HH", 0x0100, 4) + struct.pack("<I", 1)))
    b.run("msg3_no_session", lambda h: h._cid30_status(
        bytes([0x03, 0x01, 1]) + struct.pack("<HH", 0x0080, 80)
        + bytes(80)))

    b.set_section("cid30_misc")
    b.run("ratchet_msg_ok", lambda h: h._cid30_status(
        bytes([0x04, 0x01, 1]) + struct.pack("<HH", 0x0100, 4)
        + struct.pack("<I", 6)))
    b.run("ratchet_msg_too_far", lambda h: h._cid30_status(
        bytes([0x04, 0x01, 1]) + struct.pack("<HH", 0x0100, 4)
        + struct.pack("<I", 500)))
    b.run("ping", lambda h: h._cid30_status(bytes([0xF0, 0x01, 0])))
    b.run("unknown_op", lambda h: h._cid30_status(bytes([0x77, 0x01, 0])))
    b.run("bad_version", lambda h: h._cid30_status(bytes([0xF0, 0x02, 0])))

    b.set_section("aws_rx")
    rec = h0._nv_record()
    incoming = bytearray(rec["raw"])
    incoming[12:28] = bytes(range(0x90, 0xA0))   # new IRK
    incoming[7] = 0x03                            # case INIT+ENABLED
    incoming[98] = 42                             # case volume
    b.run("aws_rx_new_irk", lambda h: h.call(
        "mp_aws_rx_handle", h.put(b"\x5a" + bytes(incoming)), 101))
    b.run("aws_rx_same_record", lambda h: h.call(
        "mp_aws_rx_handle", h.put(b"\x5a" + bytes(incoming)), 101))
    bad = bytearray(incoming); bad[0] = 0x00
    b.run("aws_rx_bad_magic", lambda h: h.call(
        "mp_aws_rx_handle", h.put(b"\x5a" + bytes(bad)), 101))
    b.run("aws_rx_short", lambda h: h.call(
        "mp_aws_rx_handle", h.put(b"\x5a" + bytes(incoming)), 100))
    b.run("aws_rx_wrong_event", lambda h: h.call(
        "mp_aws_rx_handle", h.put(b"\x5b" + bytes(incoming)), 101))

    b.set_section("case_tones")
    def legacy(h, val):
        pkt = bytes([0x12, 0x3A, 0x00, 0x01, 0x00, 0x08, val])
        return h.call("mp_aacp_handle_ext", 0, h.put(pkt), len(pkt))
    b.run("case_legacy_on", lambda h: legacy(h, 0x00))
    b.run("case_legacy_off", lambda h: legacy(h, 0x01))

    def ctrl(h, cid, val):
        pkt = bytes([0x04, 0x00, 0x04, 0x00, 0x09, 0x00, cid, val, 0, 0, 0])
        return h.call("mp_aacp_handle_ext", 2, h.put(pkt), len(pkt))
    b.run("case_ctrl_config_off", lambda h: ctrl(h, 0x31, 0x02))
    b.run("case_ctrl_config_on", lambda h: ctrl(h, 0x31, 0x01))
    b.run("case_ctrl_volume_200", lambda h: ctrl(h, 0x40, 200))
    b.run("case_ctrl_volume_30", lambda h: ctrl(h, 0x40, 30))
    b.run("case_ctrl_other_id", lambda h: ctrl(h, 0x1F, 0x01))
    b.run("case_ctrl_short", lambda h: h.call(
        "mp_aacp_handle_ext", 2, h.put(bytes([4, 0, 4, 0, 9, 0, 0x31])), 7))

    b.set_section("deletekeys")
    b.run("delete_scoped_fc", lambda h: h._deletekeys([0x1000]))
    b.run("delete_scoped_key", lambda h: h._deletekeys([0x0008]))
    b.run("reprovision", lambda h: h._sendkeys([(0x0008, K), (0x0010, H)]))
    b.run("delete_scoped_hint_master", lambda h: h._deletekeys([0x0010, 0x2000]))
    b.run("reprovision2", lambda h: h._sendkeys([(0x0008, K), (0x0010, H)]))
    b.run("delete_full", lambda h: h._deletekeys())

    b.set_section("swipe")
    host = bytes([0x10, 0x22, 0x33, 0x44, 0x55, 0x66])
    addr_at = lambda h: h.buf + 0x800   # noqa: E731
    out_at = lambda h: h.buf + 0x820    # noqa: E731
    val_at = lambda h: h.buf + 0x840    # noqa: E731

    def prep(h):
        h.put(host, addr_at(h))
        return None
    b.run("swipe_prep", prep, compare_ret=False)

    def do_get(h, a=None):
        return h.call_regs("mp_swipe_getter_trampoline", {
            UC_ARM_REG_R0: 1, UC_ARM_REG_R4: a if a is not None else addr_at(h)})

    def do_read(h, selector, value, result, maxv=None):
        h.put(bytes([value]), val_at(h))
        h.swipe_read_result = result
        if maxv is not None:
            h.swipe_level_max_value = maxv
        return h.call_regs("mp_swipe_read_trampoline", {
            UC_ARM_REG_R0: addr_at(h), UC_ARM_REG_R1: out_at(h),
            UC_ARM_REG_R2: 12, UC_ARM_REG_R4: selector,
            UC_ARM_REG_R5: val_at(h)})

    b.run("swipe_getter_before", lambda h: do_get(h))
    b.run("swipe_read_learn7", lambda h: do_read(h, 0, 7, 0))
    b.run("swipe_getter_tracked", lambda h: do_get(h))
    b.run("swipe_read_learn9", lambda h: do_read(h, 0, 9, 0))
    bad = bytearray(host); bad[5] ^= 0xFF
    b.run("swipe_prep_bad", lambda h: h.put(bytes(bad), h.buf + 0x860),
          compare_ret=False)
    b.run("swipe_getter_bad_addr", lambda h: do_get(h, h.buf + 0x860))
    b.run("swipe_getter_max3", lambda h: (setattr(h, "swipe_level_max_value", 3),
                                          do_get(h))[1])
    b.run("swipe_reset_max", lambda h: setattr(h, "swipe_level_max_value", 0xFF),
          compare_ret=False)
    b.run("swipe_read_selector1", lambda h: do_read(h, 1, 20, 0))
    b.run("swipe_read_present", lambda h: do_read(h, 0, 30, 1))
    b.run("swipe_read_above_max", lambda h: do_read(h, 0, 20, 0, maxv=10))
    b.run("swipe_reset_max2", lambda h: setattr(h, "swipe_level_max_value", 0xFF),
          compare_ret=False)
    b.run("swipe_gate_dm_fail", lambda h: (setattr(h, "vol_gate_dm_result", 0),
                                           do_get(h))[1])
    b.run("swipe_gate_restore", lambda h: setattr(h, "vol_gate_dm_result", 1),
          compare_ret=False)
    b.run("swipe_vendor_nonapple", lambda h: (
        setattr(h, "vol_did_vendor", 0x0094), do_read(h, 0, 40, 0),
        setattr(h, "vol_did_vendor", 0x004C))[1])

    b.set_section("linkkey_inforsp_atci")
    def gap_hit(h):
        info = h.buf + 0x500
        h.put(mp.REMOTE_BDADDR + bytes(16) + b"\x00\x00", info)
        h.call("mp_gap_get_link_key", info)
        return h.get(info, 24)
    b.run("gap_link_key_cached", gap_hit)

    def gap_miss(h):
        info = h.buf + 0x500
        h.put(b"\x01\x02\x03\x04\x05\x06" + bytes(16) + b"\x00\x00", info)
        h.call("mp_gap_get_link_key", info)
        return h.get(info, 24)
    b.run("gap_link_key_miss", gap_miss)

    def inforsp(h):
        h.call("mp_write_info_rsp_hi", h.buf + 0x600, 0xDEADBEEF)
        return h.get(h.buf + 0x600, 4)
    b.run("write_info_rsp_hi", inforsp)
    b.run("atci_stub", lambda h: h.call("mp_atci_stub", h.buf))

    b.set_section("ble_adv")
    def adv(h, probe):
        h.put(probe, h.cfg["adv_buf"] + 0x10)
        h.call("mp_ble_adv_encrypt")
        return h.get(h.cfg["adv_buf"], 0x40)
    b.run("ble_adv_1", lambda h: adv(h, bytes([0x11, 0x22, 0x33])))
    b.run("ble_adv_2", lambda h: adv(h, bytes([0xAA, 0xBB, 0xCC])))


def sec_stateless(b):
    """Second pair of instances: no mp_init_hook, so no state."""
    b.set_section("no_state")
    b.run("ns_ble_adv", lambda h: (
        h.put(bytes([0x11, 0x22, 0x33]), h.cfg["adv_buf"] + 0x10),
        h.call("mp_ble_adv_encrypt"),
        h.get(h.cfg["adv_buf"], 0x40))[2])
    rec = bytearray(100)
    struct.pack_into("<I", rec, 0, 0x31504D41)
    rec[12:28] = bytes(range(16))
    b.run("ns_aws_rx", lambda h: h.call(
        "mp_aws_rx_handle", h.put(b"\x5a" + bytes(rec)), 101))
    b.run("ns_sendkeys", lambda h: h._sendkeys(
        [(0x0008, bytes(range(16))), (0x0010, bytes(range(16, 32)))]))
    b.run("ns_case_legacy", lambda h: h.call(
        "mp_aacp_handle_ext", 0,
        h.put(bytes([0x12, 0x3A, 0, 1, 0, 8, 0])), 7))
    b.run("ns_gap_link_key", lambda h: (
        h.put(mp.REMOTE_BDADDR + bytes(16) + b"\x00\x00", h.buf + 0x500),
        h.call("mp_gap_get_link_key", h.buf + 0x500),
        h.get(h.buf + 0x500, 24))[2])
    b.run("ns_atci", lambda h: h.call("mp_atci_stub", h.buf))


# Reference ciphertexts for the decrypt battery: produced by the
# harness's independent Python reference (RFC 5297 zero-AD), so
# the decrypt steps do not depend on either build's encrypt.
REF_CT = {}


def build_ref_ct():
    key32 = bytes(range(32))
    for n in (0, 1, 15, 16, 17, 31, 32, 38, 48, 64, 65, 80, 81, 96, 128, 200):
        pt = bytes((i * 7 + n) & 0xFF for i in range(n))
        REF_CT[n] = mp.ref_siv_encrypt(key32, pt)


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--model", default="865")
    ap.add_argument("--c-module", required=True)
    ap.add_argument("--c-elf", required=True)
    ap.add_argument("--rust-module", required=True)
    ap.add_argument("--rust-elf", required=True)
    args = ap.parse_args()

    build_ref_ct()
    base = mp.STOCK[args.model]["module_base"]
    c_mod = Path(args.c_module).read_bytes()
    r_mod = Path(args.rust_module).read_bytes()
    c_syms = mp.load_symbols(args.c_elf, base)
    r_syms = mp.load_symbols(args.rust_elf, base)

    hc = CountedHarness(args.model, c_mod, c_syms)
    hr = CountedHarness(args.model, r_mod, r_syms)
    b = Battery(hc, hr)
    sec_crypto(b)
    sec_stateful(b)

    hc2 = CountedHarness(args.model, c_mod, c_syms)
    hr2 = CountedHarness(args.model, r_mod, r_syms)
    b2 = Battery(hc2, hr2)
    sec_stateless(b2)
    for k, v in b2.counts.items():
        agg = b.counts.setdefault(k, [0, 0])
        agg[0] += v[0]
        agg[1] += v[1]
    total_steps = b.steps + b2.steps

    print(f"IDENTICAL: {total_steps} steps, all observables equal")
    print()
    print(f"{'section':<22} {'C insns':>12} {'Rust insns':>12} "
          f"{'ratio':>7} {'C est.':>10} {'Rust est.':>10}")
    tc = tr = 0
    for name, (ci, ri) in b.counts.items():
        tc += ci
        tr += ri
        print(f"{name:<22} {ci:>12,} {ri:>12,} {ri / ci:>7.4f} "
              f"{ci / CLOCK_HZ:>9.5f}s {ri / CLOCK_HZ:>9.5f}s")
    print(f"{'TOTAL':<22} {tc:>12,} {tr:>12,} {tr / tc:>7.4f} "
          f"{tc / CLOCK_HZ:>9.5f}s {tr / CLOCK_HZ:>9.5f}s")
    print(f"delta: {tr - tc:+,} insns ({(tr - tc) / CLOCK_HZ * 1000:+.3f} ms est., "
          f"{(tr / tc - 1) * 100:+.2f}%)")
    return 0


# ---------------------------------------------------------------------------
# Task NX-M1 extension: randomized stateful sequences over the
# same battery alphabet, full observable state compared after
# EVERY step, C module vs Rust module. A step is a JSON-able
# [kind, params] pair; the executor below maps each kind to
# the same harness calls the scripted battery uses. Any state
# mismatch stops the sequence; the prefix is then minimized
# (ddmin-style chunk removal, then greedy single-step removal)
# to the shortest diverging sequence.
# ---------------------------------------------------------------------------

import json as _json
import random as _random
import time as _time


class RBattery(Battery):
    """Battery.run variant that returns the divergence
    description instead of exiting, and treats a per-side
    exception as a step outcome."""

    def run2(self, name, fn, compare_ret=True):
        def attempt(h):
            try:
                return fn(h), None
            except Exception as e:  # Unicorn fault etc.
                return None, f"{type(e).__name__}: {e}"[:160]
        rc, ec = attempt(self.hc)
        rr, er = attempt(self.hr)
        self.steps += 1
        if (ec is None) != (er is None):
            return (f"exception asymmetry at {name!r}: "
                    f"C {ec!r} vs Rust {er!r}")
        if ec is not None:
            if ec != er:
                return (f"exception mismatch at {name!r}: "
                        f"C {ec!r} vs Rust {er!r}")
            return "STOP: identical exception both sides"
        if compare_ret and rc != rr:
            return (f"return divergence at {name!r}: "
                    f"{rc!r} (C) vs {rr!r} (Rust)")
        sc, sr = snapshot(self.hc), snapshot(self.hr)
        for h, snap in ((self.hc, sc), (self.hr, sr)):
            heap = snap["mem"]["heap"]
            magic = struct.unpack_from("<I", heap, 12)[0]
            if magic == 0x31504D41:
                cb = struct.unpack_from("<I", heap, 6)[0]
                want = (h.cfg["module_base"] + h.symbols["mp_l2cap_cid30_cb"]) | 1
                if cb != want:
                    return (f"state node.cb divergence at {name!r}: "
                            f"{cb:#010x}, expected {want:#010x}")
                snap["mem"]["heap"] = heap[:6] + b"\x00" * 4 + heap[10:]
        d = first_diff(sc, sr)
        if d:
            return f"state divergence at {name!r}: {d}"
        return None


def _hx(b):
    return bytes(b).hex()


def _un(hx):
    return bytes.fromhex(hx)


# --- step executors: (rbattery, params) -> divergence|None --
def _x_init(b, p):
    return b.run2("init", lambda h: h.call("mp_init_hook"),
                  compare_ret=False)


def _x_ecb(b, p):
    key, pt = _un(p["key"]), _un(p["pt"])

    def f(h):
        h.put(key); h.put(pt, h.buf + 0x100)
        h.call("mp_aes128_ecb", h.buf, h.buf + 0x100, h.buf + 0x200)
        return h.get(h.buf + 0x200, 16)
    return b.run2("ecb", f)


def _x_siv_enc(b, p):
    n = p["n"]
    key32, pt = _un(p["key"]), _un(p["pt"])

    def f(h):
        h.put(key32); h.put(pt, h.buf + 0x100)
        h.call("mp_aes_siv_encrypt", h.buf, h.buf + 0x100, n, h.buf + 0x400)
        return h.get(h.buf + 0x400, n + 16)
    return b.run2(f"siv_encrypt_len{n}", f)


def _x_siv_dec(b, p):
    n = p["n"]
    key32 = _un(p["key"])
    ct = bytearray(REF_CT[n])
    if p.get("tamper"):
        ct[3] ^= 0x01

    def f(h):
        h.put(key32); h.put(bytes(ct), h.buf + 0x100)
        rc = h.call("mp_aes_siv_decrypt", h.buf, h.buf + 0x100,
                    n + 16, h.buf + 0x400)
        return (rc, h.get(h.buf + 0x400, n))
    return b.run2(f"siv_decrypt_len{n}", f)


def _x_kdf1(b, p):
    key, steps = _un(p["key"]), p["steps"]

    def f(h):
        h.put(key)
        h.call("mp_kdf1_ratchet", h.buf, steps)
        return h.get(h.buf, 16)
    return b.run2(f"kdf1_steps{steps}", f)


def _x_kdf2(b, p):
    key = _un(p["key"])

    def f(h):
        h.put(key)
        h.call("mp_kdf2_siv_key", h.buf, h.buf + 0x100)
        return h.get(h.buf + 0x100, 32)
    return b.run2("kdf2", f)


def _x_kdf3(b, p):
    a, bb = _un(p["a"]), _un(p["b"])

    def f(h):
        h.put(a); h.put(bb, h.buf + 0x100)
        h.call("mp_kdf3_link_key", h.buf, h.buf + 0x100, h.buf + 0x200)
        return h.get(h.buf + 0x200, 16)
    return b.run2("kdf3", f)


def _x_rpa(b, p):
    key, rand3 = _un(p["key"]), _un(p["rand3"])

    def f(h):
        h.put(key); h.put(rand3, h.buf + 0x100)
        h.call("mp_derive_ble_rpa", h.buf, h.buf + 0x100, h.buf + 0x200)
        return h.get(h.buf + 0x200, 6)
    return b.run2("rpa", f)


def _x_mem_prims(b, p):
    a, bb, c = _un(p["a"]), _un(p["b"]), _un(p["c"])

    def f(h):
        h.put(a); h.put(bb, h.buf + 0x100); h.put(c, h.buf + 0x200)
        r = []
        r.append(h.call("mp_memcmp", h.buf, h.buf + 0x100, 32))
        r.append(h.call("mp_memcmp", h.buf, h.buf + 0x200, 32))
        r.append(h.call("mp_is_all_zero", h.buf + 0x300, 0))
        h.put(bytes(16), h.buf + 0x300)
        r.append(h.call("mp_is_all_zero", h.buf + 0x300, 16))
        h.call("mp_memset", h.buf + 0x300, 0x5A, 24)
        r.append(h.get(h.buf + 0x300, 24))
        h.call("mp_memcpy", h.buf + 0x380, h.buf, 32)
        r.append(h.get(h.buf + 0x380, 32))
        return tuple(r)
    return b.run2("memory_primitives", f)


def _x_sendkeys(b, p):
    tlvs = [(t, _un(v)) for t, v in p["tlvs"]]
    return b.run2("sendkeys", lambda h: h._sendkeys(tlvs))


def _x_requestkeys(b, p):
    return b.run2(f"requestkeys_mask{p['mask']:#06x}",
                  lambda h: h._requestkeys(p["mask"]))


def _x_send0031(b, p):
    return b.run2("send_0031_hook", lambda h: h.call(
        "mp_aacp_send_0031_hook", p["a0"], h.buf, p["n"]),
        compare_ret=False)


def _x_handshake(b, p):
    rec = b.hc._nv_record()
    if rec is None:
        return _x_cid30(b, {"pdu": _hx(bytes([0x01, 0x01, 3])
                                        + struct.pack("<HH", 0x0010, 16)
                                        + b"\x99" * 16)})
    ahead = p["ahead"]
    return b.run2(f"handshake_ahead{ahead}", lambda h: h._handshake(
        rec["key"], rec["hint"], rec["ratchet"], rec["ratchet"] + ahead))


def _x_cid30(b, p):
    pdu = _un(p["pdu"])
    return b.run2("cid30_pdu", lambda h: h._cid30_status(pdu))


def _x_aws_rx(b, p):
    rec = b.hc._nv_record()
    if rec is None:
        raw = bytearray(100)
        struct.pack_into("<I", raw, 0, 0x31504D41)
        raw[12:28] = bytes(range(16))
    else:
        raw = bytearray(rec["raw"])
    for off, val in p["mut"]:
        raw[off] = val
    ev, ln = p["event"], p["len"]
    return b.run2("aws_rx", lambda h: h.call(
        "mp_aws_rx_handle", h.put(bytes([ev]) + bytes(raw)), ln))


def _x_case_legacy(b, p):
    pkt = bytes([0x12, 0x3A, 0x00, 0x01, 0x00, 0x08, p["val"]])
    return b.run2("case_legacy", lambda h: h.call(
        "mp_aacp_handle_ext", 0, h.put(pkt), len(pkt)))


def _x_case_ctrl(b, p):
    pkt = bytes([0x04, 0x00, 0x04, 0x00, 0x09, 0x00,
                 p["cid"], p["val"], 0, 0, 0])
    return b.run2("case_ctrl", lambda h: h.call(
        "mp_aacp_handle_ext", 2, h.put(pkt), len(pkt)))


def _x_case_short(b, p):
    pkt = _un(p["pkt"])
    return b.run2("case_short", lambda h: h.call(
        "mp_aacp_handle_ext", p["a0"], h.put(pkt), len(pkt)))


def _x_deletekeys(b, p):
    types = p["types"]
    return b.run2("deletekeys", lambda h: h._deletekeys(types))


def _x_swipe_get(b, p):
    host = _un(p["host"])
    bad = p.get("bad_addr", False)
    maxv = p.get("maxv")
    dm = p.get("dm")

    def f(h):
        if maxv is not None:
            h.swipe_level_max_value = maxv
        if dm is not None:
            h.vol_gate_dm_result = dm
        h.put(host, h.buf + 0x800)
        a = h.buf + 0x860 if bad else h.buf + 0x800
        if bad:
            h.put(_un(p["bad_host"]), h.buf + 0x860)
        return h.call_regs("mp_swipe_getter_trampoline", {
            UC_ARM_REG_R0: 1, UC_ARM_REG_R4: a})
    return b.run2("swipe_getter", f)


def _x_swipe_read(b, p):
    host = _un(p["host"])

    def f(h):
        h.put(host, h.buf + 0x800)
        h.put(bytes([p["value"]]), h.buf + 0x840)
        h.swipe_read_result = p["result"]
        if p.get("maxv") is not None:
            h.swipe_level_max_value = p["maxv"]
        if p.get("vendor") is not None:
            h.vol_did_vendor = p["vendor"]
        return h.call_regs("mp_swipe_read_trampoline", {
            UC_ARM_REG_R0: h.buf + 0x800, UC_ARM_REG_R1: h.buf + 0x820,
            UC_ARM_REG_R2: 12, UC_ARM_REG_R4: p["selector"],
            UC_ARM_REG_R5: h.buf + 0x840})
    return b.run2("swipe_read", f)


def _x_gap(b, p):
    addr = _un(p["addr"])

    def f(h):
        info = h.buf + 0x500
        h.put(addr + bytes(16) + b"\x00\x00", info)
        h.call("mp_gap_get_link_key", info)
        return h.get(info, 24)
    return b.run2("gap_link_key", f)


def _x_inforsp(b, p):
    def f(h):
        h.call("mp_write_info_rsp_hi", h.buf + 0x600, p["val"])
        return h.get(h.buf + 0x600, 4)
    return b.run2("write_info_rsp_hi", f)


def _x_atci(b, p):
    return b.run2("atci_stub", lambda h: h.call("mp_atci_stub", h.buf))


def _x_ble_adv(b, p):
    probe = _un(p["probe"])

    def f(h):
        h.put(probe, h.cfg["adv_buf"] + 0x10)
        h.call("mp_ble_adv_encrypt")
        return h.get(h.cfg["adv_buf"], 0x40)
    return b.run2("ble_adv", f)


EXEC = {
    "init": _x_init, "ecb": _x_ecb, "siv_enc": _x_siv_enc,
    "siv_dec": _x_siv_dec, "kdf1": _x_kdf1, "kdf2": _x_kdf2,
    "kdf3": _x_kdf3, "rpa": _x_rpa, "mem_prims": _x_mem_prims,
    "sendkeys": _x_sendkeys, "requestkeys": _x_requestkeys,
    "send0031": _x_send0031, "handshake": _x_handshake,
    "cid30": _x_cid30, "aws_rx": _x_aws_rx,
    "case_legacy": _x_case_legacy, "case_ctrl": _x_case_ctrl,
    "case_short": _x_case_short, "deletekeys": _x_deletekeys,
    "swipe_get": _x_swipe_get, "swipe_read": _x_swipe_read,
    "gap": _x_gap, "inforsp": _x_inforsp, "atci": _x_atci,
    "ble_adv": _x_ble_adv,
}


# --- generator -------------------------------------------------
SIV_LENS = [0, 1, 15, 16, 17, 31, 32, 38, 48, 64, 65, 80, 81,
            96, 128, 200]
KEY_TYPES = [0x0008, 0x0010, 0x1000, 0x2000]
RATCHETS = [0, 1, 2, 5, 9, 11, 32, 63, 64, 65, 100, 200, 255,
            0xFFFFFFFF]


def _rb(rng, n):
    return _hx(rng.randbytes(n))


def gen_step(rng, mode="uniform"):
    kinds = ["init", "ecb", "siv_enc", "siv_dec", "kdf1", "kdf2",
             "kdf3", "rpa", "mem_prims", "sendkeys", "requestkeys",
             "send0031", "handshake", "cid30", "aws_rx",
             "case_legacy", "case_ctrl", "case_short", "deletekeys",
             "swipe_get", "swipe_read", "gap", "inforsp", "atci",
             "ble_adv"]
    w = [1.0] * len(kinds)
    if mode == "delete-heavy":
        w[kinds.index("deletekeys")] = 6.0
        w[kinds.index("sendkeys")] = 4.0
        w[kinds.index("requestkeys")] = 3.0
        w[kinds.index("init")] = 3.0
    elif mode == "init-heavy":
        w[kinds.index("init")] = 8.0
    elif mode == "crypto-heavy":
        for k in ("siv_enc", "siv_dec", "kdf1", "ecb"):
            w[kinds.index(k)] = 4.0
    kind = rng.choices(kinds, weights=w)[0]
    if kind == "init":
        return ["init", {}]
    if kind == "ecb":
        return ["ecb", {"key": _rb(rng, 16), "pt": _rb(rng, 16)}]
    if kind == "siv_enc":
        n = rng.choice(SIV_LENS + [rng.randrange(0, 201)])
        return ["siv_enc", {"n": n, "key": _rb(rng, 32),
                            "pt": _rb(rng, n)}]
    if kind == "siv_dec":
        n = rng.choice(SIV_LENS)
        return ["siv_dec", {"n": n, "key": _rb(rng, 32),
                            "tamper": rng.random() < 0.3}]
    if kind == "kdf1":
        return ["kdf1", {"key": _rb(rng, 16),
                         "steps": rng.choice([0, 1, 2, 3, 17, 64, 65,
                                              rng.randrange(0, 80)])}]
    if kind == "kdf2":
        return ["kdf2", {"key": _rb(rng, 16)}]
    if kind == "kdf3":
        return ["kdf3", {"a": _rb(rng, 16), "b": _rb(rng, 16)}]
    if kind == "rpa":
        return ["rpa", {"key": _rb(rng, 16), "rand3": _rb(rng, 3)}]
    if kind == "mem_prims":
        a = rng.randbytes(32)
        bb = a if rng.random() < 0.5 else rng.randbytes(32)
        c = bytearray(rng.randbytes(32))
        return ["mem_prims", {"a": _hx(a), "b": _hx(bb), "c": _hx(c)}]
    if kind == "sendkeys":
        tlvs = []
        for _ in range(rng.randrange(1, 6)):
            t = rng.choice(KEY_TYPES + [0x0100, 0x0777, 0x0020])
            if t == 0x0100:
                v = struct.pack("<I", rng.choice(RATCHETS))
            elif t == 0x2000:
                v = rng.randbytes(6)
            elif t == 0x0777:
                v = rng.randbytes(rng.randrange(0, 8))
            else:
                ln = rng.choice([16, 16, 16, 8, 0, 15, 17, 32])
                v = rng.randbytes(ln)
            tlvs.append([t, _hx(v)])
        return ["sendkeys", {"tlvs": tlvs}]
    if kind == "requestkeys":
        return ["requestkeys",
                {"mask": rng.choice([0, 0x0005, 0x011D, 0x0200, 0xFFFF,
                                     rng.randrange(0, 0x10000)])}]
    if kind == "send0031":
        return ["send0031", {"a0": rng.randrange(0, 4),
                             "n": rng.choice([0, 1, 8, 40])}]
    if kind == "handshake":
        return ["handshake",
                {"ahead": rng.choice([0, 0, 1, 3, 17, 200])}]
    if kind == "cid30":
        which = rng.randrange(0, 8)
        if which == 0:
            pdu = (bytes([0x01, 0x01, 3])
                   + struct.pack("<HH", 0x0010, 16) + rng.randbytes(16)
                   + struct.pack("<HH", 0x0020, 16) + rng.randbytes(16)
                   + struct.pack("<HH", 0x0100, 4)
                   + struct.pack("<I", rng.choice(RATCHETS)))
        elif which == 1:
            pdu = (bytes([0x03, 0x01, 1])
                   + struct.pack("<HH", 0x0080, 80) + rng.randbytes(80))
        elif which == 2:
            pdu = (bytes([0x04, 0x01, 1])
                   + struct.pack("<HH", 0x0100, 4)
                   + struct.pack("<I", rng.choice(RATCHETS)))
        elif which == 3:
            pdu = bytes([0xF0, 0x01, 0])
        elif which == 4:
            pdu = bytes([rng.randrange(0, 256), 0x01, 0])
        elif which == 5:
            pdu = bytes([0xF0, rng.choice([0, 2, 0xFF]), 0])
        elif which == 6:
            pdu = rng.randbytes(rng.randrange(0, 25))
        else:
            pdu = (bytes([0x02, 0x01, rng.randrange(0, 4)])
                   + rng.randbytes(rng.randrange(0, 40)))
        return ["cid30", {"pdu": _hx(pdu)}]
    if kind == "aws_rx":
        mut = []
        for _ in range(rng.randrange(0, 5)):
            off = rng.choice([0, 4, 5, 6, 7, 12, 13, 27, 28, 44,
                              60, 76, 92, 98, 99])
            mut.append([off, rng.randrange(0, 256)])
        return ["aws_rx", {"mut": mut,
                           "event": rng.choice([0x5A, 0x5A, 0x5B, 0x00]),
                           "len": rng.choice([101, 101, 100, 50, 1])}]
    if kind == "case_legacy":
        return ["case_legacy", {"val": rng.choice([0, 1, 2, 0xFF])}]
    if kind == "case_ctrl":
        return ["case_ctrl",
                {"cid": rng.choice([0x31, 0x40, 0x1F, 0x00]),
                 "val": rng.choice([0, 1, 2, 30, 200, 255])}]
    if kind == "case_short":
        return ["case_short",
                {"a0": rng.choice([0, 2]),
                 "pkt": _rb(rng, rng.randrange(0, 12))}]
    if kind == "deletekeys":
        if rng.random() < 0.3:
            types = None
        else:
            types = rng.sample(KEY_TYPES + [0x0777],
                               rng.randrange(1, 5))
        return ["deletekeys", {"types": types}]
    if kind == "swipe_get":
        host = bytearray(rng.randbytes(6))
        p = {"host": _hx(host)}
        if rng.random() < 0.3:
            bad = bytearray(host); bad[5] ^= 0xFF
            p["host"] = _hx(host)
            p["bad_addr"] = True
            # bad address holds a *different* host addr:
            p["bad_host"] = _hx(bad)
        if rng.random() < 0.3:
            p["maxv"] = rng.choice([0, 3, 10, 0xFF])
        if rng.random() < 0.2:
            p["dm"] = rng.choice([0, 1])
        return ["swipe_get", p]
    if kind == "swipe_read":
        p = {"host": _rb(rng, 6), "selector": rng.choice([0, 1, 2]),
             "value": rng.randrange(0, 64),
             "result": rng.choice([0, 1])}
        if rng.random() < 0.3:
            p["maxv"] = rng.choice([0, 10, 0xFF])
        if rng.random() < 0.2:
            p["vendor"] = rng.choice([0x004C, 0x0094, 0x0000])
        return ["swipe_read", p]
    if kind == "gap":
        addr = (mp.REMOTE_BDADDR if rng.random() < 0.5
                else rng.randbytes(6))
        return ["gap", {"addr": _hx(addr)}]
    if kind == "inforsp":
        return ["inforsp", {"val": rng.randrange(0, 2**32)}]
    if kind == "atci":
        return ["atci", {}]
    if kind == "ble_adv":
        return ["ble_adv", {"probe": _rb(rng, 3)}]
    raise AssertionError(kind)


def gen_sequence(rng, n, mode="uniform", preinit=0):
    seq = []
    for i in range(n):
        m = mode
        if i < preinit:
            # steps before any init: exclude init itself
            s = gen_step(rng, m)
            while s[0] == "init":
                s = gen_step(rng, m)
            seq.append(s)
        else:
            seq.append(gen_step(rng, m))
    return seq


def adversarial_sequences(rng):
    """Hand-shaped adversarial phases, as step lists."""
    seqs = {}
    K = _hx(bytes(range(0x40, 0x50)))
    H = _hx(bytes(range(0x50, 0x60)))
    # A1: 60 steps before init, then init, then mixed.
    seqs["adv_preinit"] = (
        gen_sequence(rng, 60, "uniform", preinit=60)
        + [["init", {}]] + gen_sequence(rng, 240))
    # A2: DeleteKeys -> re-init -> RequestKeys cycles.
    cyc = []
    for i in range(30):
        cyc += [["sendkeys", {"tlvs": [[0x0008, K], [0x0010, H],
                                       [0x0100, _hx(struct.pack(
                                           "<I", i % 70))]]}],
                ["deletekeys", {"types": None}],
                ["init", {}],
                ["requestkeys", {"mask": 0xFFFF}],
                ["deletekeys", {"types": [0x0008]}],
                ["init", {}],
                ["requestkeys", {"mask": 0x011D}]]
    seqs["adv_del_reinit_req"] = [["init", {}]] + cyc
    # A3: double-init bursts interleaved with state ops.
    s = []
    for _ in range(40):
        s += [["init", {}], ["init", {}],
              gen_step(rng), gen_step(rng)]
    seqs["adv_double_init"] = s
    # A4: interleaved scoped deletes + reprovision.
    s = [["init", {}],
         ["sendkeys", {"tlvs": [[0x0008, K], [0x0010, H],
                                [0x1000, _rb(rng, 16)],
                                [0x2000, _rb(rng, 6)]]}]]
    for _ in range(40):
        s += [["deletekeys", {"types": rng.sample(
            KEY_TYPES, rng.randrange(1, 4))}],
            ["sendkeys", {"tlvs": [[0x0008, K], [0x0010, H]]}],
            ["requestkeys", {"mask": rng.randrange(0, 0x10000)}],
            gen_step(rng)]
    seqs["adv_scoped_deletes"] = s
    return seqs


# --- runner + minimizer ---------------------------------------
class Ctx:
    def __init__(self, model, c_module, c_elf, r_module, r_elf):
        base = mp.STOCK[model]["module_base"]
        self.model = model
        self.c_mod = Path(c_module).read_bytes()
        self.r_mod = Path(r_module).read_bytes()
        self.c_syms = mp.load_symbols(c_elf, base)
        self.r_syms = mp.load_symbols(r_elf, base)

    def fresh(self):
        hc = CountedHarness(self.model, self.c_mod, self.c_syms)
        hr = CountedHarness(self.model, self.r_mod, self.r_syms)
        return RBattery(hc, hr)


def run_sequence(ctx, seq):
    """-> (steps_executed, divergence_index|None, detail)."""
    b = ctx.fresh()
    for i, (kind, params) in enumerate(seq):
        d = EXEC[kind](b, params)
        if d is not None:
            if d.startswith("STOP:"):
                return i + 1, None, d
            return i + 1, i, d
    return len(seq), None, None


def minimize(ctx, seq, div_idx):
    """Shortest diverging prefix subsequence (ddmin-lite):
    chunk removal at decreasing granularity, then greedy
    single-step removal. The final step is always kept."""
    seq = list(seq[:div_idx + 1])
    _, di, det = run_sequence(ctx, seq)
    assert di is not None, "prefix does not reproduce"
    # chunk removal
    chunk = max(1, len(seq) // 2)
    while chunk >= 1:
        i = 0
        while i + chunk < len(seq):
            cand = seq[:i] + seq[i + chunk:]
            _, di2, det2 = run_sequence(ctx, cand)
            if di2 is not None:
                seq, det = cand, det2
            else:
                i += chunk
        chunk //= 2
    # greedy single-step
    changed = True
    while changed:
        changed = False
        for i in range(len(seq) - 1):
            cand = seq[:i] + seq[i + 1:]
            _, di2, det2 = run_sequence(ctx, cand)
            if di2 is not None:
                seq, det = cand, det2
                changed = True
                break
    return seq, det


def random_main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", default="865")
    ap.add_argument("--c-module", required=True)
    ap.add_argument("--c-elf", required=True)
    ap.add_argument("--rust-module", required=True)
    ap.add_argument("--rust-elf", required=True)
    ap.add_argument("--seqs", type=int, default=10)
    ap.add_argument("--steps", type=int, default=1000)
    ap.add_argument("--seed", type=int, default=20261230)
    ap.add_argument("--adversarial", action="store_true")
    ap.add_argument("--out", required=True)
    args = ap.parse_args()

    build_ref_ct()
    ctx = Ctx(args.model, args.c_module, args.c_elf,
              args.rust_module, args.rust_elf)
    rng = _random.Random(args.seed)
    plan = []
    modes = ["uniform", "delete-heavy", "init-heavy", "crypto-heavy"]
    for i in range(args.seqs):
        mode = modes[i % len(modes)]
        pre = 50 if i % 3 == 0 else 0
        plan.append((f"rand{i}_{mode}",
                     gen_sequence(rng, args.steps, mode, preinit=pre)))
    if args.adversarial:
        for name, s in adversarial_sequences(rng).items():
            plan.append((name, s))

    results = []
    total_steps = 0
    findings = []
    t0 = _time.time()
    for name, seq in plan:
        executed, di, det = run_sequence(ctx, seq)
        total_steps += executed
        row = {"sequence": name, "planned_steps": len(seq),
               "steps_executed": executed, "divergence": None}
        if di is not None:
            mini, mdet = minimize(ctx, seq, di)
            row["divergence"] = {
                "step_index": di, "detail": det,
                "minimized_len": len(mini),
                "minimized_detail": mdet}
            findings.append({"sequence": name, "model": args.model,
                             "minimized_sequence": mini,
                             "detail": mdet, "original_detail": det})
            print(f"{name}: DIVERGENCE at step {di}: {det}; "
                  f"minimized to {len(mini)} steps", flush=True)
        else:
            print(f"{name}: {executed} steps identical"
                  + (f" ({det})" if det else ""), flush=True)
        results.append(row)
    out = {"model": args.model, "seed": args.seed,
           "total_steps_executed": total_steps,
           "sequences": results, "findings": findings,
           "wall_s": round(_time.time() - t0, 1)}
    Path(args.out).write_text(_json.dumps(out, indent=1))
    print(f"model {args.model}: {total_steps} steps, "
          f"{len(findings)} findings, {out['wall_s']}s")
    return 1 if findings else 0


if __name__ == "__main__":
    if "--random" in sys.argv:
        sys.argv.remove("--random")
        sys.exit(random_main())
    sys.exit(main())
