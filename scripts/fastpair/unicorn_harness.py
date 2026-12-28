"""Task JZ: Fast Pair Phase 1 Unicorn battery.

Drives the compiled FP module (test identity: the published Linux
kernel SMP debug key pair + test model ID 0x000001) on the stock
S865 image. The module's SHA-256 and uECC calls run the REAL stock
code (gate 3); the AES driver entries are modelled with a software
AES (gate 3 boundary), NVKEY is a dict, random is deterministic.

Groups: toggle/init, discoverable frame, Case 1 happy path
(ECDH -> passkey -> account key), Additional Data, Case 2,
not-discoverable filter frame, the WhisperPair (CVE-2025-36911)
negative group, LRU eviction, GATT enroll, and the no-identity
build. Tallies come from this script's own completion summary.
"""
import hashlib
import hmac as hmac_mod
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fp_harness_common import (Harness, Results, FP_STOCK,
                               install_common_stubs, install_rom_stubs,
                               install_module_stubs, install_gatts_stubs)
import fp_module_build as mb
import gate3_crypto as g3

SCRIPTS = os.path.expanduser("~/workspace/airreps/fork-rewrite/scripts")
sys.path.insert(0, SCRIPTS)
import unpack_tb

# ---- seeker side ---------------------------------------------------
SK_INT = int.from_bytes(mb.DEBUG_SK_LE, "little")
PK_PT = (int.from_bytes(mb.DEBUG_PK_LE[:32], "little"),
         int.from_bytes(mb.DEBUG_PK_LE[32:], "little"))
SEEKER_SK = int.from_bytes(hashlib.sha256(b"jz-seeker-v1").digest(),
                           "big") % (g3.N - 1) + 1
SEEKER_PUB_PT = g3.ec_mul(SEEKER_SK)
SHARED = g3.ec_mul(SEEKER_SK, PK_PT)
K = hashlib.sha256(SHARED[0].to_bytes(32, "big")).digest()[:16]


def pub_bytes(pt):
    return pt[0].to_bytes(32, "big") + pt[1].to_bytes(32, "big")


SEEKER_PUB = pub_bytes(SEEKER_PUB_PT)
BLE_BE = bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66])
PUB_BE = bytes([0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF])
SEEKER_BREDR = bytes([0x01, 0x02, 0x03, 0x04, 0x05, 0x06])


def aes_enc(key, block):
    return unpack_tb.aes_encrypt_block(key, block)


def aes_dec(key, block):
    return unpack_tb.aes_decrypt_block(key, block)


def make_request(key, flags=0x40, addr=None, salt=b"\x12\x34",
                 seeker_bredr=SEEKER_BREDR, with_pub=True):
    plain = bytearray(16)
    plain[0] = 0x00
    plain[1] = flags
    plain[2:8] = addr if addr is not None else BLE_BE
    plain[8:14] = seeker_bredr
    plain[14:16] = salt
    wire = aes_enc(key, bytes(plain))
    return wire + (SEEKER_PUB if with_pub else b"")


def expected_filter(keys, salt, battery_lt=None):
    n = len(keys)
    s = (6 * n + 15) // 5
    f = bytearray(s)
    for k in keys:
        d = hashlib.sha256(k + salt + (battery_lt or b"")).digest()
        for j in range(8):
            x = int.from_bytes(d[4 * j:4 * j + 4], "big")
            bit = x % (s * 8)
            f[bit // 8] |= 1 << (bit % 8)
    return bytes(f), s


def aes_ctr(key, nonce, payload):
    iv = bytearray(16)
    iv[8:] = nonce
    out = bytearray()
    off = 0
    while off < len(payload):
        stream = aes_enc(key, bytes(iv))
        chunk = payload[off:off + 16]
        out += bytes(a ^ b for a, b in zip(chunk, stream))
        off += len(chunk)
        iv[0] = (iv[0] + 1) & 0xFF
    return bytes(out)


# ---- module driver ---------------------------------------------------
NVKEY_FP = 0xFC22
REC_KEY_COUNT_OFF = 6
REC_NAME_LEN_OFF = 222
REC_NAME_OFF = 223
REC_BATTERY_OFF = 287
REC_KEYS_OFF = 12
REC_KEY_STRIDE = 21


class FP:
    def __init__(self, h, syms, nv):
        self.h, self.s, self.nv = h, syms, nv

    def call(self, name, *args):
        return self.h.call(self.s[name], *args)

    def init(self):
        self.call("fp_init")

    def is_enabled(self):
        return self.call("fp_is_enabled")

    def set_enabled(self, v):
        self.call("fp_set_enabled", v)

    def set_pairing(self, v):
        self.call("fp_set_pairing_mode", v)

    def session_reset(self):
        self.call("fp_session_reset")

    def set_addresses(self):
        b1 = self.h.alloc(6)
        b2 = self.h.alloc(6)
        self.h.wr(b1, BLE_BE)
        self.h.wr(b2, PUB_BE)
        self.call("fp_set_own_addresses", b1, b2)

    def service_data(self):
        buf = self.h.alloc(64)
        n = self.call("fp_build_service_data", buf, 64)
        return self.h.rd(buf, n) if n else b""

    def key_pairing(self, req):
        rb = self.h.alloc(96)
        sb = self.h.alloc(32)
        self.h.wr(rb, req)
        n = self.call("fp_handle_key_pairing", rb, len(req), sb)
        return self.h.rd(sb, n) if n else b""

    def passkey(self, block):
        rb = self.h.alloc(16)
        sb = self.h.alloc(32)
        self.h.wr(rb, block)
        n = self.call("fp_handle_passkey", rb, len(block), sb)
        return self.h.rd(sb, n) if n else b""

    def account_key(self, block):
        rb = self.h.alloc(16)
        self.h.wr(rb, block)
        rc = self.call("fp_handle_account_key", rb, len(block))
        return rc - (1 << 32) if rc >= (1 << 31) else rc

    def additional_data(self, wire):
        rb = self.h.alloc(len(wire))
        self.h.wr(rb, wire)
        rc = self.call("fp_handle_additional_data", rb, len(wire))
        return rc - (1 << 32) if rc >= (1 << 31) else rc

    def set_local_passkey(self, v):
        self.call("fp_set_local_passkey", v)

    def passkey_verified(self):
        return self.call("fp_passkey_verified")

    def rotate_salt(self):
        self.call("fp_rotate_filter_salt")

    def record(self):
        return self.nv[NVKEY_FP]

    def key_count(self):
        return self.record()[REC_KEY_COUNT_OFF]

    def stored_keys(self):
        rec = self.record()
        out = []
        for i in range(10):
            base = REC_KEYS_OFF + i * REC_KEY_STRIDE
            if rec[base + 20]:
                out.append(rec[base:base + 16])
        return out


def build_harness(elf, syms):
    h = Harness()
    install_common_stubs(h)
    install_rom_stubs(h)
    nv = install_module_stubs(h, SCRIPTS)
    install_gatts_stubs(h)
    h.wr32(FP_STOCK["gatts_walker_cell"], 0)
    mb.load_module(h, elf)
    return h, nv


def main():
    res = Results("JZ Fast Pair P1 battery")
    res.check("kernel debug pair is consistent (test identity)",
              g3.ec_mul(SK_INT) == PK_PT)

    elf, syms = mb.build_module(True, "battery")
    h, nv = build_harness(elf, syms)
    fp = FP(h, syms, nv)
    fp.init()
    fp.set_addresses()

    # -- toggle / init -------------------------------------------------
    res.check("after init the runtime toggle is OFF",
              fp.is_enabled() == 0)
    res.check("disabled: no service data", fp.service_data() == b"")
    req1 = make_request(K)
    res.check("disabled: key-pairing request is silent",
              fp.key_pairing(req1) == b"")
    rec = fp.record()
    res.check("AFP1 record created (magic, version, enable=0, 0 keys)",
              struct.unpack_from("<I", rec, 0)[0] == 0x31504641
              and rec[4] == 1 and rec[5] == 0 and fp.key_count() == 0)
    fp.set_enabled(1)
    res.check("set_enabled(1) enables", fp.is_enabled() == 1)

    # -- discoverable frame ---------------------------------------------
    fp.set_pairing(1)
    res.check("discoverable frame is exactly the 3-byte model ID (BE)",
              fp.service_data() == b"\x00\x00\x01")
    fp.set_pairing(0)
    res.check("not pairing, no keys: no frame", fp.service_data() == b"")

    # -- Case 1 happy path ------------------------------------------------
    fp.set_pairing(1)
    rsp = fp.key_pairing(req1)
    res.check("Case 1: response is 16 bytes", len(rsp) == 16)
    plain = aes_dec(K, rsp)
    res.check("Case 1: response type 0x01 + provider public address",
              plain[0] == 0x01 and plain[1:7] == PUB_BE,
              plain.hex())
    fp.set_local_passkey(123456)
    sk_block = bytearray(16)
    sk_block[0] = 0x02
    sk_block[1:4] = (123456).to_bytes(3, "big")
    for i in range(4, 16):
        sk_block[i] = 0xA0 + i
    rsp = fp.passkey(aes_enc(K, bytes(sk_block)))
    res.check("passkey: provider block returned", len(rsp) == 16)
    plain = aes_dec(K, rsp)
    res.check("passkey: type 0x03 + provider passkey BE24",
              plain[0] == 0x03
              and int.from_bytes(plain[1:4], "big") == 123456)
    res.check("passkey verified (seeker == local)",
              fp.passkey_verified() == 1)
    KEY_A = bytes([0x04]) + bytes(range(1, 16))
    res.check("account key write accepted after passkey step",
              fp.account_key(aes_enc(K, KEY_A)) == 0)
    res.check("account key stored (count 1, block verbatim)",
              fp.key_count() == 1 and fp.stored_keys() == [KEY_A])
    res.check("second account-key write rejected (session done, K wiped)",
              fp.account_key(aes_enc(K, KEY_A)) != 0)

    # -- Additional Data (state DONE, stored key as integrity key) -------
    name = b"Test Buds"
    nonce = bytes(range(0x30, 0x38))
    ct = aes_ctr(KEY_A, nonce, b"\x01" + name)
    mac = hmac_mod.new(KEY_A, nonce + ct, hashlib.sha256).digest()[:8]
    res.check("additional data: personalized name accepted",
              fp.additional_data(mac + nonce + ct) == 0)
    rec = fp.record()
    res.check("personalized name stored in AFP1",
              rec[REC_NAME_LEN_OFF] == len(name)
              and rec[REC_NAME_OFF:REC_NAME_OFF + len(name)] == name)
    bad = bytearray(mac + nonce + ct)
    bad[0] ^= 1
    res.check("additional data: corrupted HMAC rejected",
              fp.additional_data(bytes(bad)) != 0)

    # -- Case 2 (account key, not in pairing mode) -------------------------
    fp.session_reset()
    fp.set_pairing(0)
    req2 = make_request(KEY_A, flags=0x00, addr=PUB_BE,
                        salt=b"\x98\x76", with_pub=False)
    rsp = fp.key_pairing(req2)
    plain = aes_dec(KEY_A, rsp) if rsp else b""
    res.check("Case 2: stored account key answers while not discoverable",
              len(rsp) == 16 and plain[0] == 0x01)
    fp.session_reset()
    req_bad = make_request(bytes(range(16)), flags=0x00, addr=PUB_BE,
                           salt=b"\x55\x55", with_pub=False)
    res.check("Case 2: unknown key stays silent",
              fp.key_pairing(req_bad) == b"")

    # -- not-discoverable filter frame -------------------------------------
    frame = fp.service_data()
    salt = frame[7:9]
    exp, s = expected_filter([KEY_A], salt)
    res.check("filter frame: flags 0, LT (s<<4)|2, salt LT 0x21",
              len(frame) == 9 and frame[0] == 0
              and frame[1] == ((s << 4) | 2) and frame[6] == 0x21,
              frame.hex())
    res.check("filter bits match the SDK construction",
              frame[2:2 + s] == exp)
    # battery values via the NV record (a P2 platform input)
    rec = bytearray(fp.record())
    rec[REC_BATTERY_OFF:REC_BATTERY_OFF + 3] = bytes([80, 60, 40])
    nv[NVKEY_FP] = bytes(rec)
    fp.init()
    fp.set_addresses()
    fp.set_enabled(1)
    frame = fp.service_data()
    salt = frame[7:9]
    batt_lt = bytes([0x33, 80, 60, 40])
    exp, s = expected_filter([KEY_A], salt, batt_lt)
    res.check("filter frame with battery LT (0x33 + levels), hash includes it",
              len(frame) == 13 and frame[9:13] == batt_lt
              and frame[2:2 + s] == exp, frame.hex())
    fp.rotate_salt()
    frame2 = fp.service_data()
    exp2, _ = expected_filter([KEY_A], frame2[7:9], batt_lt)
    res.check("salt rotation changes the salt and the filter still verifies",
              frame2[7:9] != salt and frame2[2:2 + s] == exp2)

    # -- WhisperPair negative group -----------------------------------------
    fp.init()
    fp.set_addresses()
    fp.set_enabled(1)
    res.check("W1: ECDH request while NOT in pairing mode is silent",
              fp.key_pairing(req1) == b"")
    res.check("W1: no session leaked (passkey write also silent)",
              fp.passkey(aes_enc(K, bytes(sk_block))) == b"")
    fp.set_pairing(1)
    req_wrong_addr = make_request(K, addr=PUB_BE[::-1])
    res.check("W2: wrong provider address field is silent",
              fp.key_pairing(req_wrong_addr) == b"")
    # W3 setup: accept the original request in THIS boot (the ring
    # is per-boot state, cleared by fp_init), then replay it.
    rsp = fp.key_pairing(req1)
    res.check("W3 setup: the original request is accepted",
              len(rsp) == 16)
    fp.session_reset()
    res.check("W3: replay of the accepted Case-1 request is silent",
              fp.key_pairing(req1) == b"")
    req_same_salt = make_request(K, salt=b"\x12\x34",
                                 seeker_bredr=b"\x09" * 6)
    res.check("W4: fresh block reusing the accepted salt is silent",
              fp.key_pairing(req_same_salt) == b"")
    # W5: account key before the passkey step on a bonding flow
    fp.session_reset()
    req5 = make_request(K, salt=b"\x77\x11")
    rsp = fp.key_pairing(req5)
    KEY_B = bytes([0x04]) + bytes(range(0x41, 0x50))
    res.check("W5: bonding flow established", len(rsp) == 16)
    res.check("W5: account-key write BEFORE passkey step rejected",
              fp.account_key(aes_enc(K, KEY_B)) != 0)
    fp.set_local_passkey(222222)
    sk2 = bytearray(sk_block)
    sk2[1:4] = (222222).to_bytes(3, "big")
    fp.passkey(aes_enc(K, bytes(sk2)))
    res.check("W5: after the passkey step the write is accepted",
              fp.account_key(aes_enc(K, KEY_B)) == 0)
    res.check("W6: account-key write with no session rejected",
              fp.account_key(aes_enc(K, KEY_B)) != 0)
    # W7: passkey mismatch is reported, not hidden
    fp.session_reset()
    req7 = make_request(K, salt=b"\x33\x22")
    fp.key_pairing(req7)
    fp.set_local_passkey(111111)
    sk3 = bytearray(sk_block)
    sk3[1:4] = (999999).to_bytes(3, "big")
    fp.passkey(aes_enc(K, bytes(sk3)))
    res.check("W7: mismatched passkey -> fp_passkey_verified() == 0",
              fp.passkey_verified() == 0)
    bad_type = bytearray(sk_block)
    bad_type[0] = 0x05
    fp.session_reset()
    req7b = make_request(K, salt=b"\x44\x33")
    fp.key_pairing(req7b)
    res.check("W7: passkey block with wrong type byte is silent",
              fp.passkey(aes_enc(K, bytes(bad_type))) == b"")
    # W8: failure lockout
    fp.init()
    fp.set_addresses()
    fp.set_enabled(1)
    fp.set_pairing(1)
    for i in range(5):
        fp.key_pairing(make_request(
            K, addr=b"\x00" * 6,
            salt=bytes([0xB0 + i, 0x01])))
    res.check("W8: after 5 failures even a valid request is refused",
              fp.key_pairing(make_request(K, salt=b"\xC0\x01")) == b"")
    fp.set_pairing(0)
    fp.set_pairing(1)
    res.check("W8: pairing-mode re-entry clears the lockout",
              len(fp.key_pairing(make_request(K, salt=b"\xC1\x02"))) == 16)
    # W9: temporary (0xFF) key is RAM-only
    fp.session_reset()
    TEMP = bytes([0xFF]) + bytes(range(0x21, 0x30))
    req9 = make_request(K, flags=0x00, salt=b"\xD0\x03")
    fp.key_pairing(req9)
    before = fp.key_count()
    res.check("W9: temporary key write accepted",
              fp.account_key(aes_enc(K, TEMP)) == 0)
    res.check("W9: temporary key NOT stored (count unchanged)",
              fp.key_count() == before)
    fp.session_reset()
    fp.set_pairing(0)
    req9b = make_request(TEMP, flags=0x00, addr=PUB_BE,
                         salt=b"\xD1\x04", with_pub=False)
    res.check("W9: Case 2 with the temporary key works while held",
              len(fp.key_pairing(req9b)) == 16)
    fp.init()
    fp.set_addresses()
    fp.set_enabled(1)
    res.check("W9: after reboot the temporary key is gone",
              fp.key_pairing(req9b) == b"")

    # -- LRU eviction ---------------------------------------------------------
    fp.set_pairing(1)
    touch = make_request(KEY_B, flags=0x00, addr=PUB_BE,
                         salt=b"\xE0\x05", with_pub=False)
    fp.key_pairing(touch)  # refresh KEY_B so KEY_A is the LRU entry
    fp.session_reset()
    new_keys = []
    for i in range(9):
        kb = bytes([0x04]) + bytes([0x60 + i]) * 15
        new_keys.append(kb)
        rq = make_request(K, flags=0x00,
                          salt=bytes([0xA0 + i, 0x10 + i]))
        fp.key_pairing(rq)
        rc = fp.account_key(aes_enc(K, kb))
        if rc != 0:
            break
        fp.session_reset()
    res.check("LRU: list capped at 10 keys", fp.key_count() == 10,
              "count=%d" % fp.key_count())
    fp.set_pairing(0)
    req_a = make_request(KEY_A, flags=0x00, addr=PUB_BE,
                         salt=b"\xE1\x06", with_pub=False)
    res.check("LRU: the least-recently-used key (KEY_A) was evicted",
              fp.key_pairing(req_a) == b"")
    req_last = make_request(new_keys[-1], flags=0x00, addr=PUB_BE,
                            salt=b"\xE2\x07", with_pub=False)
    res.check("LRU: the newest key still answers Case 2",
              len(fp.key_pairing(req_last)) == 16)

    # -- P2 (KX item 5): passkey seam fail-closed ----------------------------
    fp.init()
    fp.set_addresses()
    fp.set_enabled(1)
    fp.set_pairing(1)
    rsp = fp.key_pairing(make_request(K, salt=b"\x51\x52"))
    res.check("P2 setup: Case 1 session established with the "
              "passkey seam unfed", len(rsp) == 16)
    sk0 = bytearray(sk_block)
    sk0[1:4] = (0).to_bytes(3, "big")
    rsp = fp.passkey(aes_enc(K, bytes(sk0)))
    plain = aes_dec(K, rsp) if rsp else b""
    res.check("P2: with the seam unfed the provider block carries 0",
              len(rsp) == 16
              and int.from_bytes(plain[1:4], "big") == 0)
    res.check("P2: with the seam unfed fp_passkey_verified() == 0 "
              "(fail closed)", fp.passkey_verified() == 0)

    # -- P2 (KX item 1): formed-list node -------------------------------------
    storage = h.alloc(300)
    node = h.call(syms["fp_gatt_form_node"], storage, 300)
    res.check("P2: fp_gatt_form_node returns the node",
              node == storage)
    res.check("P2: node header spans 0xC0..0xC8 with 9 records",
              h.rd16(node) == 0xC0 and h.rd16(node + 2) == 0xC8
              and h.rd32(node + 4) == 9)
    ptrs = h.rd32(node + 8)
    rec0 = h.rd32(ptrs)
    rec1 = h.rd32(ptrs + 4)
    kbp_uuid = bytes([0xEA, 0x0B, 0x10, 0x32, 0xDE, 0x01, 0xB0, 0x8E,
                      0x14, 0x48, 0x66, 0x83, 0x34, 0x12, 0x2C, 0xFE])
    res.check("P2: service declaration record carries the stock "
              "0x2800 descriptor and the 0xFE2C value",
              h.rd32(rec0) == 0x0832C201 and h.rd8(rec0 + 5) == 2
              and h.rd16(rec0 + 8) == 0xFE2C)
    res.check("P2: Key-based Pairing declaration record (stock "
              "0x2803 descriptor, 19-byte value: props 0x28, value "
              "handle 0xC2, 128-bit UUID)",
              h.rd32(rec1) == 0x0832C191 and h.rd8(rec1 + 5) == 0x13
              and h.rd8(rec1 + 8) == 0x28
              and h.rd16(rec1 + 9) == 0xC2
              and h.rd(rec1 + 11, 16) == kbp_uuid)
    res.check("P2: short storage refused",
              h.call(syms["fp_gatt_form_node"], storage, 64) == 0)

    # -- GATT enroll (gate 2 surface, quick pair) ------------------------------
    fp.set_enabled(1)
    h.call(syms["fp_gatt_enroll"])
    slots = [(h.rd16(FP_STOCK["gatts_slot_table"] + i * 12),
              h.rd8(FP_STOCK["gatts_slot_table"] + i * 12 + 2))
             for i in range(8)]
    res.check("enroll: FP descriptor in the GATTS slot table",
              (0x00C0, 9) in slots, str(slots))
    h.call(syms["fp_gatt_unenroll"])
    slots = [(h.rd16(FP_STOCK["gatts_slot_table"] + i * 12),
              h.rd8(FP_STOCK["gatts_slot_table"] + i * 12 + 2))
             for i in range(8)]
    res.check("unenroll: slot cleared",
              all(v == (0, 0) for v in slots))

    # -- no-identity build -------------------------------------------------------
    elf2, syms2 = mb.build_module(False, "battery_noid")
    h2, nv2 = build_harness(elf2, syms2)
    fp2 = FP(h2, syms2, nv2)
    fp2.init()
    fp2.set_addresses()
    fp2.set_enabled(1)
    fp2.set_pairing(1)
    res.check("no-identity build: fp_has_identity() == 0",
              fp2.call("fp_has_identity") == 0)
    res.check("no-identity build: discoverable frame never emitted",
              fp2.service_data() == b"")
    res.check("no-identity build: ECDH request stays silent",
              fp2.key_pairing(req1) == b"")

    ok = res.summary()
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
